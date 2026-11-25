# flyweb_os_crypt

Proveedor `fw1` de `os_crypt_async` para Mac (FS.25, FM.51): AES-256-GCM con una clave aleatoria de 256 bits en el
llavero clásico («FlyWeb Safe Storage» / «FlyWeb fw1», en Base64), sin KDF, sin T2 ni Secure Enclave. Diseño y receta
en softmac: `FlyWeb/docs/cifrado.md` y `FlyWeb/docs/fw1-receta.md`; migración y pruebas, `FlyWeb/docs/fw1-migracion.md`;
porte a Chromium 156, `FlyWeb/docs/brave-propio.md` §11.8.2 y §12.

- Chromium 156: lee el ítem con `crypto::apple::KeychainV2` (mismo ítem y formato que la 2.x, que usaba
  `crypto::AppleKeychain`). Cualquier fallo (llavero denegado o bloqueado, ítem corrupto, alta fallida, llavero de
  prueba) es `kTemporarilyUnavailable`, nunca permanente: el llamante podría borrar datos. Entonces cifra `v10`.
- Registro: `chromium_src/chrome/browser/browser_process_impl.cc` (precedencia 20, por encima del `v10` de
  `KeychainKeyProvider`, 10): con su clave, `fw1` cifra; los `v10` se leen y salen con `should_reencrypt`.
- Clave `v10`: `KeychainKeyProvider` de Chromium con el nombre «FlyWeb Safe Storage» / «FlyWeb» de
  `chromium_src/components/os_crypt/common/keychain_password_mac.mm`.
- `chromium_src/components/os_crypt/async/common/encryptor.cc` (+ parche de una línea), solo Mac (Linux, abajo): un dato sin
  prefijo (lo que OSCrypt de la 2.x devolvía tal cual) se devuelve en claro con `should_reencrypt`; uno con prefijo de
  proveedor (`vNN`, `fwN`) nunca sale en claro. Pruebas en `encryptor_legacy_unittest.cc`.
- Contraseñas: `patches/...login_database.cc.patch`: una fila `fw1` o `v10` que no se descifra nunca se borra
  (`IsEncryptionAvailable()` solo mira el proveedor de cifrado; el otro puede faltar).
- Cookies: `patches/net-extras-sqlite-sqlite_persistent_cookie_store.cc.patch`:
  - **Clave solo ausente en ese arranque** (llavero o Secret Service bloqueado o denegado, cualquier formato): la fila no se
    carga ni se borra, y no tira su eTLD+1. Se vuelve a leer en un arranque con clave. Si en la sesión hay una escritura
    para su `host_key`, antes se borran las filas guardadas de ese `host_key`: así no choca con el índice único y no reaparece
    un valor viejo. Sin escritura para ese `host_key`, un cierre de sesión que solo caduque esa cookie puede no verse
    hasta el siguiente arranque con clave. **Sin ninguna clave** (en Linux, con el fichero ilegible) no se escribe nada, y
    esas filas tampoco se borran: borrarlas solo perdería la cookie. Vuelven con su valor anterior al arrancar con la
    clave (`DoCommit` lo comprueba con un cifrado de prueba de un byte). El delegado lo sabe por
    `CookieCryptoDelegate::DecryptStringWithTemporaryFailure` (`patches/net-extras-sqlite-cookie_crypto_delegate.h.patch`,
    `patches/services-network-network_context.cc.patch`, con `Encryptor::DecryptFlags::temporarily_unavailable`).
  - **Valor `fw1` ilegible con la clave presente** (valor corrupto, o proveedor no registrado): se pierde esa cookie sola
    (se borra su fila con el mecanismo de las no canónicas de la 156), no todo su eTLD+1.
  - Pruebas de los dos casos en `sqlite_cookie_store_flyweb_unittest.cc` (`brave_unit_tests`,
    `FlyWebSQLiteCookieStoreTest.*`): `net_unittests` no compila en un árbol de brave.

## Linux (U3: clave en fichero, Titín 25-11)

`fw1` en Linux es `Fw1FileKeyProvider` (`fw1_file_key_provider_linux.*`): la misma clave y el mismo formato que en Mac,
pero en un fichero y no en un llavero.

- **Dónde:** `<carpeta de datos>/FlyWeb Safe Storage` (normalmente `~/.config/LaMosquita/FlyWeb/FlyWeb Safe Storage`),
  permisos 0600. Contiene la Base64 de 32 bytes aleatorios, que es la clave AES-256-GCM, sin KDF, sal ni `info`; etiqueta
  `fw1`. Se acepta un salto de línea final, por si se restaura a mano.
- **El llavero no se usa nunca.** El `FreedesktopSecretKeyProvider` no se registra
  (`patches/chrome-browser-browser_process_impl.cc.patch`), así que FlyWeb no abre el diálogo «Unlock Login Keyring» ni
  espera a D-Bus al arrancar. Una sola clave en un solo sitio: una clave en el llavero y otra en el fichero llevarían las
  dos la etiqueta `fw1`, y cada una dejaría ilegible lo de la otra.
- **Creación:** solo si el fichero no existe. Se escribe en un temporal 0600 y se enlaza con `link()`, que falla si ya
  existe: nunca se sustituye un fichero y un corte a medias no deja una clave a medias.
- **Lectura:** sin seguir enlaces simbólicos (`O_NOFOLLOW`), solo un fichero normal del mismo usuario. Si alguien abrió
  los permisos, se vuelven a 0600 y se sigue.
- **Todo fallo es `kTemporarilyUnavailable`** (fichero dañado, ajeno, enlace simbólico, carpeta sin permiso de
  escritura): no se cifra nada, no se borra nada, y el fichero se queda como estaba.
- **Registro:** `fw1` con precedencia 20 (`chromium_src/chrome/browser/browser_process_impl.cc`). Sin portal de secretos.
  `PosixKeyProvider` (`v10`, clave fija y pública) solo con `--password-store=basic`, y solo para leer lo que haya escrito
  una compilación de prueba: `fw1` cifra todo lo nuevo, también con `basic`.
- **Cookies:** lo de arriba vale igual. Con la clave en el fichero, «clave ausente» ya solo pasa con el fichero dañado, y
  entonces no se escribe ni se borra ninguna cookie.
- **Barra:** con el fichero ilegible sale la barra de upstream con el texto de FlyWeb (B.1). Como el fichero se lee antes de
  la primera pestaña, la comprobación espera un segundo (`patches/chrome-browser-ui-startup-infobar_utils.cc.patch`); si
  no, la barra no salía.
- La regla del texto claro heredado de `encryptor.cc` es solo de Mac: en Linux no hay 2.x que migrar.
- **Perfil:** `~/.config/LaMosquita/FlyWeb` (`chromium_src/chrome/common/chrome_paths_linux.cc`).
- **Límite (aceptado por Titín):** la clave protege los datos copiados sin el perfil (un `Cookies` o `Login Data` en una
  copia de seguridad o una carpeta sincronizada). No protege frente a un ordenador robado sin cifrado de disco, ni frente a
  otro proceso del mismo usuario, que tampoco para Secret Service. Para el robo, el cifrado de disco del sistema.
- **Cifrado de disco del sistema: recomendado.** Es lo que protege frente al robo del ordenador (en Ubuntu, el cifrado de
  disco de la instalación, LUKS). La clave en el fichero no protege frente a eso.
- **Copias y restauraciones:** el fichero va con el perfil. Quien copie el perfil sin él pierde contraseñas y cookies.
- Los parches `components-os_crypt-async-browser-freedesktop_secret_key_provider.*` siguen aplicados, pero sin uso. Se
  pueden quitar al limpiar.

Para cambiar de algoritmo (agilidad): proveedor nuevo con etiqueta nueva (`fw2`) y precedencia mayor; `fw1` se queda
registrado para leer lo antiguo, igual que `v10`.
