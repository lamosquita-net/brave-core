# FlyWeb · capa Android de brave-core 1.98.63: qué se quita y por qué

A1 (COORDINACIÓN-67, 18-12-2026). La capa Android de brave-core v1.98.63 (Chromium 156) sustituye a la nuestra, que
se había quedado en la época de la 136. FlyWeb de escritorio ya no tiene monedero, anuncios, recompensas, noticias, VPN,
chat de IA, lista de reproducción, SKUs, P3A, Web Discovery ni webcompat reporter. Aquí se quita o desactiva lo mismo del
lado Android. Cada entrada dice **qué** se quita, **por qué** y **qué parte C++ lo pedía**.

Estado: **gn gen limpio** con target_os="android", target_cpu="x64" (18-12). La compilación dirá qué Java queda por
quitar; se irá apuntando aquí.

## 1. Flags de lo quitado: `brave/build/android/flyweb_quitado.gni`

Los `.gn`/`.gni` de Android de 1.98.63 importan los buildflags de componentes que no existen en FlyWeb. Esos import se
cambian por uno solo a `flyweb_quitado.gni`, que fija a off:
`enable_brave_ads`, `enable_brave_rewards`, `enable_brave_wallet` (y `_dev_cmd_line_unlock`, `enable_snap`),
`enable_email_aliases`, `enable_web_discovery(_native)`, `is_brave_origin_branded`, `enable_ai_chat`,
`brave_p3a_enabled`, `enable_brave_vpn`, `enable_playlist`; `webcompat_report_api_endpoint = "https://flyweb.invalid"`.

Ficheros: `brave/android/BUILD.gn`, `brave/android/android_browser_tests.gni`, `brave/android/junit/BUILD.gn`,
`brave/browser/android/BUILD.gn`, `brave/browser/android/preferences/BUILD.gn`, `brave/build/android/BUILD.gn`,
`brave/build/android/config.gni`.

## 2. Referencias a lo quitado en los `.gn`/`.gni` de Android (79 líneas)

Líneas que solo nombran un fichero o un target que ya no existe en el árbol. La lista completa, fichero por fichero,
está en `porte/bloques/06-quita-referencias-ausentes.lista.txt`. Por grupos:

| Grupo | Qué se quita | Lo pedía (C++/mojom) |
|---|---|---|
| Monedero | 13 browsertests de `brave/browser/brave_wallet`; `brave_wallet/common:mojom_java`; `brave_wallet/browser/pref_names.h`; recursos del proveedor Ethereum; `wallet_page` | `components/brave_wallet` (quitado) |
| Anuncios | `brave_ads/android:jni_headers` y `:java`, `BraveAdsNativeHelper.java`, `brave_ads/browser`, `brave_ads/core/mojom(:mojom_java)`, `brave_ads/buildflags`; `brave_ads_java_sources` en `brave_java_sources.gni` | `components/brave_ads`, `browser/brave_ads` |
| Recompensas | `brave_rewards/core(:mojom_java)`, `pref_names.h`; `brave_adaptive_captcha` | `components/brave_rewards` |
| Noticias | `brave_news/common(:mojom_java)`, `pref_names.h`, `brave_news:browser_tests` | `components/brave_news` |
| Chat de IA | `browser/ai_chat`, `ai_chat/core/common/mojom:mojom_java`, `pref_names.h` | `components/ai_chat` |
| VPN | `brave_vpn/common/mojom:mojom_java`, `pref_names.h` | `components/brave_vpn` |
| Lista de reproducción | `playlist/core/common/mojom:mojom_java` | `components/playlist` |
| SKUs | `browser/skus/android:jni_headers` y `:java`, `skus/common:mojom_java`, `renderer/skus:browser_tests` | `components/skus` |
| Brave Account / Origin | `brave_account/android:java`, `:features_java`, `brave_account_constants_srcjar`, `mojom:mojom_java`, `pref_names.h`; `brave_origin/android:java`, `:jni_headers`, `mojom:mojom_java`, `pref_names.h` | `components/brave_account`, `components/brave_origin` |
| Métricas | `misc_metrics(:misc_metrics_impl)`, `misc_metrics/common:mojom_java`, `p3a/pref_names.h`, `brave_stats/browser`, `brave_referrals/browser` y `/common` | `components/misc_metrics`, `p3a`, `brave_stats`, `brave_referrals` |
| Web Discovery / webcompat | `web_discovery/browser/android:java_pref_names_srcjar`, `webcompat_reporter/common:mojom_java` | quitados |
| Otros que FlyWeb no tiene | `decentralized_dns:browser_tests`, `ntp_customization:java`, `url_sanitizer/core/common/mojom:mojom_java`, `script_injector/common/mojom`, `perf` y `search_engine_tracker` browsertests, `private_new_tab_page` browsertest | quitados o con otra estructura en FlyWeb |

## 3. Provisional

- ~~**BLOQUEO DE PUBLICACIÓN: iconos de Brave.**~~ Resuelto el 20-12: nombre e iconos de FlyWeb, ver §9. El paso de
  marca de Android (copia de `branding.js`, bloque 07) sigue copiando el canal default (`res_brave_default*`), que
  ahora es «FlyWeb Debug» con el icono morado.
- **Leo (resuelto, 19-12)**: ya está `@brave/leo` c5f9c8f7, la de 1.98.63, bajada de GitHub. Los
  iconos de `nala/icons.gni` y los colores compuestos de `nala/BUILD.gn` vuelven a estar como en 1.98.63; se ha quitado
  `flyweb_strip_leading_blank.py`.
  - **Para la rama (parche 8, 22-12):** `brave/package.json` pide leo c5f9c8f7 y `package-lock.json` se ha regenerado
    con `npm install` por la vía normal (COORDINACIÓN-67, 22-12). Su `prepare` usa pnpm 11.27.0. Además de
    Leo, el lock sube diez paquetes que Leo comparte con el resto de brave (entre ellos postcss 8.5.35, tslib 2.8.1,
    fast-glob 3.3.3 y magic-string 0.30.21) y quita cssesc. En escritorio esto cambia svelte (de 4 a 5) y pnpm, y se
    estudia aparte.
  - **Solo en Android:** `brave/ui/webui/resources/BUILD.gn` quita `social-dribbble.svg`, que la nueva leo ya no trae
    y no usa nadie. Con leo nueva en escritorio también habría que quitarlo.
- **Pruebas**: el grupo `brave_tests` no se genera en Android (`brave/BUILD.gn`).

## 4. Java

- **Ficheros enteros fuera de las listas de fuentes** (lista completa en `porte/bloques/08-java-<grupo>.lista.txt`):
  - monedero: 128;
  - VPN: 47;
  - noticias: 21, incluido el feed de la NTP, fuera como en escritorio;
  - IA: 17;
  - Origin/Account: 11;
  - lista de reproducción: 10;
  - DNS descentralizado: 5;
  - métricas: 4, con UsageMonitor;
  - webcompat: 2.
- **Clases que se quedan, con solo las llamadas quitadas** (lista en `porte/bloques/09-java-llamadas.lista.txt`):
  - BraveActivity, BraveToolbarLayoutImpl, BraveNtpAdapter, BraveNewTabPageLayout, BraveMainPreferencesBase,
    BraveUnifiedPanelHandler (sin webcompat: la sección «Informar de un sitio roto» queda oculta),
    BraveSiteSettingsDelegate y BraveSiteSettingsPreferencesBase;
  - el omnibox, sin la fila de Leo;
  - Wallpaper;
  - las 6 clases que pedían MiscAndroidMetrics.
- **Métodos públicos que se dejan vacíos** porque otras clases los llaman: en BraveActivity, `showWalletPanel(boolean)`,
  `openPlaylistActivity`, `openBravePlaylistSettings` y `openBraveNewsSettings`; en BraveToolbarLayoutImpl,
  `addMediaToPlaylist`, `showWalletPanel`, `dismissWalletPanelOrDialog` y `showWalletIcon` (siempre oculto). En
  BraveNewTabPageLayout, `updateNewsOptin`, `getFeed` y `loadNewContent`, que exige OnBraveNtpListener.

## 5. C++ (lista en `porte/bloques/10-cpp.lista.txt`)

- **Fuera, de componentes quitados:**
  - IA en browsing_data_bridge y chrome_feature_list;
  - VPN y suscripción en brave_content_renderer_client (solo Android);
  - estadísticas en brave_init_android;
  - el inyector de scripts de YouTube en brave_tab_helpers (la reproducción en segundo plano se queda);
  - noticias y recompensas en brave_pref_service_bridge (funciones JNI sin efecto, por las declaraciones Java).
- **Adaptado a nuestra API:**
  - filtros y URLSanitizer (`GetForContext`);
  - brave_shields_content_settings (nuestro brave_shields_util);
  - cabeceras JNI de sync_devices;
  - GetWordsCount de sync;
  - delegado de la barra de direcciones de Android (`flyweb://`);
  - el include que faltaba en favicon_source.

## 6. Pendiente, no quitado (COORDINACIÓN-67, 18-12)

Funciones de escudos y sincronización, que FlyWeb SÍ tiene, cuya API de 1.98.63 no existe en nuestro brave. Se han
dejado **con un comportamiento por defecto** en vez de quitarlas. Hay que portarlas para no perder privacidad.

| Dónde | Función | Qué hace ahora | Qué falta |
|---|---|---|---|
| brave_first_party_storage_cleaner_utils.cc | EnforceSiteDataCleanup | nada | BraveShieldsTabHelper::EnforceSiteDataCleanup (limpiar los datos de primera parte del sitio) |
| brave_first_party_storage_cleaner_utils.cc | TriggerCurrentAppStateNotification | nada | EphemeralStorageService::TriggerCurrentAppStateNotification (avisar al pasar a segundo plano) |
| ntp_background_images_bridge.cc | getCurrentWallpaper | null: la NTP de Android sale sin fondo | sin imágenes de Brave, igual que escritorio. Falta el **fondo propio del usuario** en Android (escritorio lo da como URL chrome://; Android espera un fichero). No es de privacidad |

Pendiente, sin tocar todavía (COORDINACIÓN-67, 22-12):
- **Recorrido de estadísticas de la nueva pestaña** (`HighlightDialogFragment`): se queda, pero su «Learn more» abre un
  tutorial de brave.com (`NTP_TUTORIAL_PAGE`). Hay que quitarlo o cambiarlo por uno propio.
- **«This is your first ad»** (`BraveOnboardingNotification`): aviso de Recompensas, que FlyWeb no tiene. Lo enseña
  `OnboardingPrefManager`; no pasa por `RetentionNotificationUtil`.

Cerrado: el **servidor de sync de pruebas** (`brave_main_delegate.cc`) era solo un interruptor de desarrollo de Brave
(BraveQAPreferences, que 1.98.63 ya no tiene). FlyWeb usa siempre el servidor de sync de compilación; no cambia nada
real.

### Quitado, igual que escritorio; candidato a portar en FlyWeb entero (COORDINACIÓN-67, 18-12, opción a)

El **borrado de datos (AutoShred, «Shred» manual, borrar historial al borrar)** y el **bloqueador de elementos**
(selector de contenido, restablecer filtros cosméticos, permitirlo en pestañas privadas) no existen en el FlyWeb de
escritorio. En Android se quedan fuera igual: su interfaz depende de `BraveShredFeature` (apagada en nuestro brave) y de
`BraveShieldsElementPicker` (añadida apagada, solo Android), así que no aparece. Sus funciones JNI no hacen nada
(`brave_shields_content_settings.cc`: ResetCosmeticFilter, AreAnyBlockedElementsPresent, Get/SetAllowElementBlocker…,
Get/SetAutoShredMode, IsShredBrowsingHistoryEnabled/SetShredBrowsingHistory; `cosmetic_filters_utils.cc`:
LaunchContentPickerForWebContent; `website_preference_bridge.cc`: no borra BRAVE_SHIELDS_METADATA). No se pierde
privacidad respecto a escritorio. Portarlos a FlyWeb entero (escritorio y Android) sería una tarea aparte.

## 7. Provisional por Leo viejo (revertido el 19-12 con leo c5f9c8f7)

- Los colores de `BraveUnifiedPanelHandler.java`, `BraveToolbarLayoutImpl.java` y `BookmarkRemoteViewsFactory.java` vuelven
  a ser los de 1.98.63. Lo provisional está en `android-a1/descartados/leo-provisional-20261219`.
- `brave-res/xml/brave_main_preferences.xml`: fuera la fila «Cuenta Brave» (origin/account quitado; su texto ya no existe
  y el Java ya la quitaba).
- (Resuelto) Las 4 listas de filtros de YouTube de Ajustes > Multimedia vuelven: sus UUID se han añadido a
  `filter_list.mojom`. Funcionan si el catálogo de listas que descarga FlyWeb las trae.

## 8. Prueba en el emulador (19-12, Android 15 x86_64 AOSP, perfil vacío)

Arreglado tras la prueba (todo en la copia, en los parches 90/91):
- **Arranque:** faltaba `//brave/browser/ntp_customization:java` (traído de 1.98.63). Lo pide la reescritura de bytecode;
  sin él, la app se caía al abrirse.
- **Perfil:** `brave::MigrateHttpsUpgradeSettings` pasa en Android a `DoFinalInitForServices`, como en 1.98.63. En
  `InitProfileUserPrefs` creaba el IdentityManager antes de tiempo y saltaba el CHECK de `profile_impl.cc`. El
  escritorio no cambia (`IS_ANDROID`).
- **Java que preguntaba por funciones quitadas** (caída en la barra de direcciones):
  - el banner de Brave Search en el omnibox;
  - Leo en la barra adaptable y en su ajuste;
  - el sync de Leo (dos sitios).
  También se ocultan las opciones de Leo y de **monedero** de la barra adaptable.
- **Ping de uso de Brave:** fuera la fila de Ajustes › Privacidad. Su preferencia no existe en FlyWeb, igual que en
  escritorio.
- **Escudos, adaptado:** los ajustes de embebidos de Facebook, Twitter y LinkedIn se leen y guardan en el perfil, donde
  los usa FlyWeb. En 1.98.63 van en el estado local.

Restos resueltos (COORDINACIÓN-67, 19-12; nueva prueba sin caídas):
- Bienvenida: fuera el título «Private product insights» (P3A) que quedaba suelto.
- Aviso del widget de búsqueda: fuera «Open Leo» de la vista previa; el widget real ya lo ocultaba.
- **Informes de fallos, como en escritorio:**
  - «Send crash reports» viene **desmarcado**; la bienvenida ya no da el consentimiento sola en la primera instalación.
  - Nunca se suben: `BraveHttpURLConnectionFactoryImpl` no crea conexión, y `MinidumpUploader` falla sin enviar
    nada. En escritorio, la URL de Crashpad está vacía.
  - La casilla se queda, igual que en el escritorio de FlyWeb.

Pendiente:
- ~~El nombre de la app es «Brave - Debug» y lleva iconos de Brave~~: resuelto el 20-12, ver §9.
- Escudos: el panel funciona, pero marca 0 bloqueados en cnn.com. Lo más probable es que, sin clave de servicios, no
  bajen las listas (en Linux da 403 y Shields a 0). El APK de A1 se compila sin claves a propósito. No se toca: se
  decide al llevar el porte a rama, con el mecanismo del escritorio (COORDINACIÓN-67, 19-12).
- Safe Browsing sale apagado en el emulador porque la imagen AOSP no tiene Google Play Services (lo dice el aviso de
  Android). No es cosa nuestra.

## 9. Nombre e iconos de FlyWeb (COORDINACIÓN-67, 20-12)

**Iconos.** Salen de los maestros de `FlyWeb/branding/` que usa el escritorio (`imagenes.md`, `generar-marca.sh`). Los
genera `android-a1-estudio/marca/genera-marca-android.py`: los PNG con librsvg (cargador SVG de GdkPixbuf, ya instalado)
y los vectores de Android con los trazados del SVG. No se ha bajado nada. Los copia `aplica-marca.py` (lista en
`porte/bloques/12-marca-iconos.lista.txt`) y luego `marca-android.py` los pasa a `chrome/android/java/res_chromium*`.

| Qué | Fichero (brave-core) | Maestro |
|---|---|---|
| Lanzador adaptable: fondo y primer plano, mdpi–xxxhdpi | `app/theme/brave/android/<canal>_base/mipmap-*/layered_app_icon{,_background}.png` | Fondo: el color del disco. Delante: la mosca sin disco, a la escala que tiene en M1 si el disco ocupa los 72 dp visibles |
| Icono clásico, mdpi–xxxhdpi | `<canal>_base/mipmap-*/app_icon.png` | M1-01 / O1-01 entero, con 2 dp de margen sobre 48 |
| Icono temático (Android 13+) | `<canal>_base/drawable{,-night}/themed_app_icon.xml` | M3_1, vectorial, 48 dp centrados en 108 |
| Logo del primer arranque de Chromium | `<canal>/drawable-*/fre_product_logo.png` | M1-01 / O1-01 |
| Notificación (barra de estado) | `android/java/res/drawable-*/ic_chrome.png` | M3_1 en blanco, 24 dp con 2 dp de margen |
| Bienvenida (logo animado) | `browser/first_run/android/java/res/drawable/ic_brave_splash.xml` | M1-01, vectorial; se conserva el grupo `brave_logo` que anima `ic_brave_splash_scale` |
| Logotipo con nombre (bienvenida en apaisado y en tableta) | `browser/first_run/android/java/res/drawable{,-night}/ic_brave_brand.xml` | M4 fondo claro / fondo oscuro. `drawable-night` es nuevo y se añade a `browser/first_run/android/BUILD.gn` |

Canales: `res_brave` (estable) lleva **M1-01** (naranja #f90) y el nombre **«FlyWeb»**; `res_brave_default` (el que
compila A1: debug/development) lleva **O1-01** (morado #951b81) y **«FlyWeb Debug»**. El nombre está en
`<canal>_base/values/channel_constants.xml`, junto con los títulos de los widgets: «FlyWeb bookmarks», «FlyWeb search»
y «FlyWeb quick action search».

**«Acerca de»** no lleva logotipo en Android: la pantalla de Chromium solo tiene versión, sistema e información legal.
El nombre que enseña sale de las cadenas.

**Cadenas.** Se aplica el criterio del escritorio, `brave/script/flyweb-rebrand-strings.py`: «Brave» pasa a «FlyWeb»
salvo los servicios de Brave (Wallet, Rewards, News, VPN, Search, Talk, Ads, Leo…) y los avisos legales, y las `.xtb`
se reasignan a la huella nueva del mensaje inglés. Se pasa solo a las carpetas de cadenas de Android
(`porte/marca-cadenas.py`; 316 ficheros, lista en `porte/bloques/11-marca-cadenas.lista.txt`):
- `browser/ui/android/strings` (`android_brave_strings`, `android_chrome_strings` y su override);
- `android/features/tab_ui/java/strings`;
- `components/browser_ui/strings/android`.

Sobre todo brave-core, el guion también cambiaría traducciones huérfanas del escritorio
(`components/resources/strings/brave_components_resources_*.xtb`, mensajes que ya no están en el `.grd`). Ahí pondría
«FlyWeb es una marca registrada de Brave Software». Eso no es de A1 y no se toca. **Para la rama:** el guion debería
saltarse las traducciones sin mensaje inglés.

Para ejecutarlo hacía falta `lxml`, que no está instalado. Se usa un sustituto mínimo sobre `xml.etree`
(`android-a1-estudio/lxml-shim`). Comprobado que da las mismas huellas: todas las `.xtb` de Android encuentran su
mensaje.

Quedan 59 «Brave» en los mensajes ingleses de Android, todos nombres de servicios de Brave (Wallet 16, Rewards 13,
News 7, VPN 7, Ads 6, Search 6, Leo 3) y uno en «Brave Authors». Con la misma regla quedan formas como «FlyWeb wallet»
o «FlyWeb vpn» (en minúscula no cuentan como servicio). En escritorio pasa igual, y en A1 esas funciones están
quitadas. Fuera de los `.grd` solo hay un literal: el asunto del correo de soporte de la VPN
(`BraveVpnSupportActivity`), que está quitada.

**No tocado (anotado):**
- **applicationId/package:** sigue `com.brave.browser_default` (args de `a1-compila.sh`). Se decide al pasarlo a rama;
  `docs/android.md` propone `net.lamosquita.flyweb`. Para cambiarlo:
  - `chrome_public_manifest_package` en los args, y los paquetes por canal de `build/commands/lib/config.js`;
  - las constantes de `android/java/.../BraveConstants.java` y `BraveActivity.java` (comparan el paquete);
  - los canales de notificación de `BraveChannelDefinitions.java`;
  - la lista de paquetes de `brave-res/xml/autofill_service_configuration.xml`;
  - `chromium_src/.../android_browser_backend_settings.py` (telemetry).
  Las autoridades del manifiesto salen del paquete solas.
- Iconos de los canales beta, dev y nightly (`res_brave_{beta,dev,nightly}*`) y los restos sin uso de la raíz de
  `app/theme/brave/android/` (`mipmap-*`, `values/` con «Brave - Debug»): siguen siendo de Brave. A1 no los compila.
- Botón de Escudos (el león de la barra de direcciones): en escritorio es el escudo provisional (M6, sin entregar).
  Aquí sigue el de Brave.
- `brave-res/drawable/ic_brave_notification.xml`: ilustración de un aviso en la pantalla del permiso de notificaciones
  de las estadísticas de Brave.

**Visto en la prueba del 20-12 y resuelto (COORDINACIÓN-67, 20-12):**
- **Caída al pasar la app a segundo plano**, con cualquier página abierta. La provocaba
  `paint_preview::PaintPreviewClient::CapturePaintPreview`, que lee `version_info::GetVersion().components()[3]`.
  En Android, Chromium toma esa versión del `versionName` del APK, «1.98.63», que solo tiene tres números.
  - **Brave no se cae:** en 1.98.63 tiene dos parches que en Android devuelven `PRODUCT_VERSION`, de cuatro números:
    `base-version_info-version_info.cc.patch` y `base-version_info-version_info_values.h.version.patch`.
  - Se perdieron en el porte, no en FlyWeb: el bloque 02 cogió los parches con «android» en el nombre y estos tocan
    ficheros compartidos. **Recuperados** (`porte/bloques/02d-parches-recuperados.lista.txt`). El versionName no se
    toca.
  - Prueba: inicio con example.com y con wikipedia.org, vuelta a la app; mismo proceso y logcat sin caídas.
  - Otros 70 parches de 1.98.63 tocan ficheros compartidos, mencionan Android y no estaban en la copia (aplicarían).
    Criba: `porte/criba-parches.sh`. Se revisan uno a uno más abajo, en «Criba de los 70».
- **Etiqueta del botón de menú:** decía «Customize and control Google Chrome». Es `IDS_ACCESSIBILITY_TOOLBAR_BTN_MENU`
  de `ui/android/java/strings/android_ui_strings.grd`, que Brave tampoco cambia. Ahora dice «Customize and control
  FlyWeb»: sus 81 traducciones pasan a la huella nueva, con «(Google) Chrome» → «FlyWeb», como hace el guion del
  escritorio (`porte/marca-menu.py`).
- **Ilustración de la bienvenida** (`onboarding_p3a_illustration`, un león dibujado a rayas, 1,3 MB): sustituida por
  **M2**, la mosca con disco, centrada en los mismos 272×221 dp. En escritorio no hay sustituto. La genera
  `genera-marca-android.py`, que ahora también pasa elipses giradas.

Se quedan como están, anotados (COORDINACIÓN-67, 20-12):
- los canales beta, dev y nightly;
- la applicationId;
- el león del botón de Escudos (M6);
- las traducciones huérfanas del escritorio.

## 10. Criba de los 70 parches compartidos de 1.98.63 (COORDINACIÓN-67, 20-12)

Tabla completa, con el motivo de cada uno: `porte/bloques/02e-criba-70.tsv`. **Ninguno está en el árbol de escritorio
de FlyWeb** (`flyweb-compila/u2/src`, brave-core 58cfe710). Algunos ficheros tienen un parche con el mismo nombre en el
escritorio, pero con otro contenido.

Cómo se comparan las funciones: el escritorio no usa los parches de funciones de 1.98 (`BASE_OVERRIDDEN_FEATURE`, que
genera plaster). Las fija en `chromium_src` (`OVERRIDE_FEATURE_DEFAULT_STATES`), y eso vale también en Android porque A1
comparte esos ficheros. Por eso se compara el valor final en Android, uno a uno: `porte/criba-features.py`.

- **a: 2.** Los dos de `version_info`, ya recuperados (§9).
- **b: 54.** Por grupos:
  - 14 de funciones: FlyWeb las fija igual en `chromium_src`, o lo decide FlyWeb (IA apagada, kMixedContentAutoupgrade).
  - 12 enganches de compilación a `sources.gni` que FlyWeb no tiene o declara de otra forma.
  - 4 mezcladores de color y el id de mundo aislado: FlyWeb los hace por `chromium_src`.
  - 10 solo valen con extensiones en Android (`enable_extensions_core`), que en A1 están apagadas.
  - Servicios de Brave que FlyWeb no tiene:
    - el país de la semilla de variaciones;
    - el tipo de proceso de los informes de fallos;
    - el IPH de Escudos de escritorio;
    - SODA y la voz en el dispositivo (3 parches);
    - los contenedores.
  - Sin efecto en Android: el aviso de navegador predeterminado, las pestañas en árbol y `search_terms_data` (ese
    cambio está dentro de `!IS_ANDROID`).
  - La exclusión de idiomas de Brave (2): FlyWeb no la tiene, igual que en escritorio.
  - Pruebas de sync.
- **c: 14, recuperados el 20-12** (COORDINACIÓN-67). Condición: el escritorio no cambia, todo cambio en un fichero
  compartido va bajo `BUILDFLAG(IS_ANDROID)` o `is_android`. Lista en `porte/bloques/02d-parches-recuperados.lista.txt`.
  - **Contraseñas en Android.** Las contraseñas van a la base de datos local en vez de al backend de Google Play
    Services. Hizo falta más que los 8 parches de la criba:
    - **los 8 parches**, tal cual: cada cambio ya está dentro de código de Android, o solo amplía condiciones que el
      escritorio ya cumplía (`|| IS_ANDROID`, `|| true`);
    - **`components-password_manager-core-browser-password_store-BUILD.gn.patch`**, con su
      `brave/components/password_manager/core/browser/password_store/sources.gni`: compila `LoginDatabase` y
      `PasswordStoreBuiltInBackend` en Android. No salía en la criba porque su texto no dice «android»; solo cambia la
      rama `is_android`;
    - **9 ficheros de `chromium_src` de 1.98.63**, nuevos en A1: las factorías de almacén, backend y ajustes,
      `password_store_built_in_backend.cc`, `password_store_factory_util.cc`, `password_manager_constants.cc`,
      `password_manager.{h,cc}` y `autofill_client_provider.cc`;
    - **dos adaptados** para que el escritorio no cambie: en `password_store_backend_factory.cc` y en
      `password_manager.{h,cc}` el renombre `_ChromiumImpl` solo se hace en Android (en 1.98.63 se hacía en todas
      partes).

    **Prueba en el emulador** (`android-emulador/prueba-contrasenas.sh`, formulario local por adb reverse, contraseña
    tecleada):
    - sale «Save password? To Password Manager on this device»;
    - se guarda;
    - en «FlyWeb Password Manager» aparece «localhost:8765 / prueba-a1»;
    - al volver a un formulario vacío sale «Use saved password?» con prueba-a1, y «Sign in» lo rellena y lo envía con
      la contraseña tecleada.

    Antes no salía la oferta y el gestor seguía vacío.

    `use_login_database_as_backend=true` sale de `a1-compila.sh`: en 1.98 ese arg no existe. La versión anterior del
    guion está en `porte/antes/a1-compila.sh.20261220`.
  - **Autorrelleno:** el parche de `autofill_client_provider.cc`, su `chromium_src` y la dependencia
    `//brave/browser/autofill/android:jni_headers` en la rama `is_android` de `chrome/browser/ui/autofill/BUILD.gn`.
  - **Funciones** (en el `chromium_src` de FlyWeb, bajo `IS_ANDROID`; los parches `BASE_OVERRIDDEN_FEATURE` de 1.98 no
    sirven porque FlyWeb no tiene esa macro):
    - `kFeedContainment` y `kAndroidOpenIncognitoAsWindow` apagados;
    - `kOmniboxMobileParityUpdateV2` apagado;
    - `kHttpsFirstDialogUi` apagado, para que el aviso de HTTPS-First sea una página. Va en un fichero nuevo,
      `brave/chromium_src/components/security_interstitials/core/features.cc`.
  - **Sitios frecuentes:** 15 en Android y 12 en escritorio (`chromium_src/.../top_sites_constants.h`).
  - **Punteros colgantes:** `DisableDanglingPtrDetection` en `header_modification_delegate_impl.h`, bajo `IS_ANDROID`.
  - **Fuera, a propósito:**
    - `components-password_manager-core-browser-features-password_features.cc.patch`, que solo cambia valores de
      escritorio (Linux, Mac, Win, iOS);
    - el `weak_check_utility` de Brave (medidor de fuerza, no es de Android);
    - `chrome_autofill_client.h` (solo pruebas).
  - **Comprobación del escritorio en la máquina** (20-12; `porte/objetos-escritorio*.sh`):
    - **gn gen de escritorio** (args de la Release 330) en la copia A1: los 14 633 `.ninja` son iguales a los de
      `flyweb-compila/u2`, salvo los 6 de pruebas de Blink ya conocidos y 4 `toolchain.ninja` que solo cambian en la
      ruta (`android-a1/u2` en vez de `u2`). Los cambios de BUILD.gn y .gni de A1 no tocan el escritorio.
    - **Los 15 objetos de escritorio de los `.cc` tocados**, compilados en la copia. No se pudieron sacar con ninja
      normal, porque el grafo pide `social-dribbble.svg` de leo d8705079 y la copia tiene c5f9c8f7. Se compilaron con
      su orden exacta (`ninja -t commands`), las cabeceras generadas de la Release 3.3.0 y el módulo de clang
      construido en la copia. Los 15 compilan y se comparan con los de la Release 3.3.0: símbolos iguales, e IR de
      LLVM (son bitcode de ThinLTO) idéntico salvo `!srcloc`, hashes de nombre y números de línea de
      `base::Location`, que se mueven al añadir líneas.
    - **Ajustes que salieron de la comprobación:**
      - el `features.cc` de security_interstitials llevaba un «overrider» vacío también en escritorio; ahora todo el
        bloque va bajo `IS_ANDROID`;
      - con PGO (`-fprofile-use`) compilar a través de un envoltorio de `chromium_src` cambia el nombre del fichero
        principal, y con él los pesos de rama y el inlining de funciones internas. Por eso se retiraron los
        envoltorios de las dos factorías, `password_manager.{h,cc}` y `password_store_built_in_backend.cc`: su cambio
        va ahora en el fichero de chromium, bajo `IS_ANDROID` o quitando la guarda `!IS_ANDROID` de una línea que el
        escritorio ya tenía. Están en `android-a1/descartados/envoltorios-factorias-20261220`.
  - **Primera ejecución tras instalar: resuelto (20-12).**
    - **Causa:** no era el almacén de contraseñas. Con `kEsbAsASyncedSetting` (activa por defecto en Chromium), en
      Android cualquier cambio del pref de Safe Browsing saca el mensaje «Enhanced protection is off / Turn on»
      (`TailoredSecurityConsentedModalAndroid` desde `SafeBrowsingPrefChangeHandler`, sin mirar sync ni cuenta). En
      la primera ejecución ese pref cambia al arrancar, y el mensaje queda en la cola. «Save password?» se apila
      encima, en el mismo sitio, y el primer toque en «Save» va al «Turn on» de debajo. El guardado no llega a
      `PasswordFormManager::Save`. En la segunda ejecución ya no sale y todo funciona.
    - **Cómo se encontró:** `LOG(ERROR)` temporales (`FWDBG`) en la cadena de guardado, solo en la copia y ya
      quitados; copias en `android-a1/descartados/instrumentacion-20261220`. Los backends y la base de datos arrancan
      bien, pero en la primera ejecución `Save` no se llama. uiautomator muestra los dos mensajes apilados.
    - **Además, para un usuario:** pulsar «Save» podía encender la «protección mejorada» de Google. Las preferencias
      de UPM o migración no intervienen: no cambian entre la primera y la segunda ejecución, y en Android no hay
      ninguna `upm_*`.
    - **Arreglo:** `kEsbAsASyncedSetting` apagado solo en Android, en
      `brave/chromium_src/components/safe_browsing/core/common/features.cc`. Es la sincronización de la protección
      mejorada de Google entre dispositivos, que no tiene sentido en FlyWeb. El escritorio no cambia: el objeto
      `safe_browsing/core/common/features.o` sale igual que en la Release 3.3.0 (símbolos e IR).
    - **Prueba:** tres instalaciones limpias seguidas. El mensaje ya no sale, el primer «Save» guarda (1 fila en
      `Login Data`), al volver ofrece «Use saved password?» y «Sign in» entra. Ronda completa sin caídas.
    - **La prueba también tenía un fallo:** `prueba-contrasenas.sh` esperaba poco a que el mensaje estuviera quieto
      y pulsaba con uiautomator. Ahora espera 6 s, pulsa por coordenadas y comprueba que el mensaje se cierra.

## 11. Paso a rama (COORDINACIÓN-67, 22-12)

**applicationId: `net.lamosquita.flyweb`** (decidido en `docs/android.md` §1.1, §3.2 y A3). Debug:
`net.lamosquita.flyweb.debug`; beta, dev y nightly: `net.lamosquita.flyweb.{beta,dev,nightly}`, para que no queden
paquetes de Brave aunque esos canales no se compilen todavía. Cambiado:
- `build/commands/lib/config.js` (`chrome_public_manifest_package` de cada canal, dentro de `targetOS === 'android'`)
  y el `chrome_public_manifest_package` de los args de `a1-compila.sh`;
- `BraveConstants.java` (los cuatro paquetes, que usan `BraveSetDefaultBrowserUtils`, `BraveActivity` y
  `BravePackageReplacedBroadcastReceiver`) y su prueba `BraveSetDefaultBrowserUtilsTest.java`;
- el canal de notificación `BraveActivity.CHANNEL_ID` y `BraveChannelDefinitions.ChannelId.BRAVE_BROWSER`;
- los tres paquetes de Brave de `brave-res/xml/autofill_service_configuration.xml`;
- `chromium_src/.../android_browser_backend_settings.py` (telemetry) y `brave_public_test_manifest_package` de
  `test/BUILD.gn` (dentro de `is_android`).
Las autoridades del manifiesto salen del paquete. Quedan `com.brave` solo en dos comentarios y en los canales de
notificación de anuncios (`BRAVE_ADS*`), que no se crean. **Prueba:** APK instalado como
`net.lamosquita.flyweb.debug`, bienvenida, aviso con el icono, 14 apartados de Ajustes y contraseñas en tres
instalaciones limpias (guarda al primer «Save», 1 fila en `Login Data`, «Use saved password?» al volver). Logcat sin
caídas.

**Sin avisos para que la gente vuelva (COORDINACIÓN-67, 22-12).** Brave programa con `AlarmManager` avisos de
`RetentionNotificationPublisher`: en la primera ejecución, con cualquier paquete, a las 3 h y 24 h (estadísticas), a
los 6 días («marketing») y a los 10, 30 y 35 días (Recompensas); uno semanal los domingos cuando el recorrido de
estadísticas de la nueva pestaña (`HighlightDialogFragment`) las enciende; y los de «usuarios inactivos» a los 14, 25
y 40 días, en la primera ejecución y al actualizar, con el paquete de producción o el interruptor de QA
`dormant_users_engagement`. Ahora:
- en `RetentionNotificationUtil`, las cuatro funciones que programan (`scheduleNotification`,
  `scheduleNotificationWithTime`, `scheduleNotificationForEverySunday` y `scheduleDormantUsersNotifications`) están
  vacías. Todas las llamadas pasan por ellas, también las que reprograman desde `RetentionNotificationPublisher`;
- se quitan las llamadas: el bloque de la primera ejecución y el de inactivos en `BraveActivity`, el de inactivos en
  `BravePackageReplacedBroadcastReceiver` y el semanal en `HighlightDialogFragment`.
- `HighlightDialogFragment` se queda: es el recorrido que resalta los contadores de la nueva pestaña, enciende las
  estadísticas de Brave y puede abrir un tutorial; solo pierde el aviso semanal.
Solo Java de Android; las notificaciones normales (descargas, avisos web, multimedia, privadas) no cambian.
**Prueba**, instalación limpia en el emulador (`prueba-inactivos.sh`): con el APK anterior, 6 alarmas de
`RetentionNotificationPublisher` tras el primer arranque; con este, 0, y 0 tras encender el interruptor de QA y
reinstalar encima. El aviso de una página (`prueba-marca.sh`) sigue llegando. Logcat sin caídas. El semanal y el
camino del paquete de producción no se han podido ejercitar; ahí la comprobación es del código.
**Sin tocar:** `BraveOnboardingNotification` («This is your first ad» de Recompensas), que no pasa por `RetentionNotificationUtil`.

**Parches de chromium que el escritorio ya tenía en `brave/patches`.** El bloque 02 puso en el árbol de chromium la
versión de 1.98.63 de 15 ficheros que en escritorio ya llevan un parche de `brave/patches`, pero sin tocar esos
`.patch`. En una rama limpia, `npm run init` habría aplicado el del escritorio. Ahora los `.patch` dicen lo mismo
que el árbol de A1:
- 9 son el de 1.98.63 tal cual: `base-BUILD.gn`, `build-android-gyp-proguard.py`, `build-config-android-BUILD.gn`,
  `build-config-android-rules.gni`, `chrome-android-java_sources.gni`, `chrome-browser-notifications-BUILD.gn`,
  `components-external_intents-android-BUILD.gn`, `components-permissions-android-BUILD.gn` y
  `third_party-android_deps-autorolled-BUILD.gn`;
- 3 se quitan, porque 1.98.63 no parchea esos ficheros de Android y A1 los deja como en chromium:
  `chrome-android-features-tab_ui-BUILD.gn`, `chrome-browser-tab_ui-android-BUILD.gn` y
  `components-browser_ui-settings-android-BUILD.gn` (en `android-a1/descartados/parches-escritorio-quitados-20261222`);
- 3 se regeneran con el contenido de A1: `chrome-app-theme-BUILD.gn` y `ui-webui-resources-cr_elements-BUILD.gn`
  (los de 1.98.63 con el ajuste de A1) y `chrome-browser-ui-webui-current_channel_logo.cc` (el del escritorio con
  un bloque `!IS_ANDROID`).
El escritorio ve el mismo contenido que se comprobó el 20-12 (gn y objetos).

**No son de A1:** `chromium_src/base/feature_list.cc` y `chromium_src/media/base/supported_types.cc` tienen cambios sin
commit («piloto P1») que están igual en el árbol de escritorio. Quedan fuera de los parches de A1.

**Recursos de Android obsoletos (parche 11, COORDINACIÓN-67, 22-12).** `updateBranding` copiaba a chromium 16 recursos
de brave-core que en 156 rompen la compilación de los recursos: 14 porque ningún `BUILD.gn` los lista, y 2 porque
pisaban ficheros de chromium con versiones viejas. Se quitan 15 de brave-core y, en `copyAndroidResourceMapping`, sus
5 carpetas (translate, content/public, touch_to_fill, omnibox y widget):
- **Sin objetivo** (chromium 156 ya no los tiene, o los movió):
  - 5× `ic_search.png` (content/public);
  - `omnibox_https_valid_refresh.xml`;
  - `star_outline_24dp.xml`;
  - 5× `infobar_translate_compact.png`;
  - `touch_to_fill_header_item.xml` (156 lo pasó a `common/android`).
- **Pisaban chromium:** `toolbar_hairline.xml`, que usa `@macro/divider_line_bg_color` (no existe en 156), y
  `default_text_color_on_accent1_list.xml`.
- **Se queda** `brave_radio_button_with_description_right.xml`: es de un objetivo propio de brave
  (`components/browser_ui/widget/android`). Solo se quita la copia a chromium, que lo duplicaba.

**Sin restos visibles de Brave (parche 12, COORDINACIÓN-67, 22-12).**
- **Botón de Escudos:** el león deja paso al contorno de escudo del escritorio (`ico-escudo.svg` de FlyWeb, el mismo
  trazado que `flyweb_shields.icon`):
  - verde con los Escudos arriba y rojo con los Escudos abajo, con los colores del escritorio para campo claro y,
    en modo noche, para campo oscuro;
  - neutro donde los Escudos no actúan (sin pestaña, páginas internas y locales).
  - Cambia en `brave_toolbar.xml`, `brave_custom_tabs_toolbar.xml` y `BraveToolbarLayoutImpl`. A diferencia del
    escritorio, el escudo no lleva la cuenta dentro.
- **Tutorial:** fuera el de la nueva pestaña en brave.com (`brave.com/ja/android-ntp-tutorial`), que
  `HighlightDialogFragment` abría al acabar el recorrido si el país era Japón.
- **Primer anuncio:** fuera el aviso «This is your first ad» de Recompensas (`BraveOnboardingNotification`, que
  apuntaba a `brave.com/my-first-ad`). Ya no lo llamaba nada; la función queda vacía y se quita la llamada muerta de
  `OnboardingPrefManager`.
- **Siguen con el león**, y no son de los Escudos:
  - la nueva pestaña privada (`new_tab_page_incognito.xml`);
  - los buscadores rápidos, para Brave Search;
  - el favicon de las páginas internas en la lista de pestañas.
