# Dependencias con parches (Android A1)

FlyWeb Android compila skia, angle y leveldb con parches de seguridad encima del commit que fija `DEPS`. Los punteros de
`DEPS` no se mueven: en cada dependencia se parte del commit base y se aplican los parches con `git am`, en el orden de
las tablas. Así se compiló `out/A1-rama` el 22-12-2026.

Los commits que salen de `git am` son locales y su sha cambia en cada aplicación. Lo que identifica cada parche es su
`git patch-id --stable`, que coincide con el del fichero publicado o con el del commit de nuestro fork.

Rutas de `softmac` relativas a la rama `main`. La columna sha256 es la del fichero `.patch`.

## skia (`third_party/skia`)

Base: `d361a1e37122543c2c54fb4136d7232dc49d3ee8`.

| # | Parche | Fuente | sha256 | patch-id |
|---|---|---|---|---|
| 1 | Guard GrBufferAllocPool against overflow | `FlyWeb/seguridad/pendiente/skia/0001-M156-ganesh-Guard-GrBufferAllocPool-against-overflow.patch` | `c62b7081bf285a6968e34a9a75219b0bd58c9167d96357d7758e1a174984e4c4` | `eb434cd430d33870d60a395b8776c74fda63d5f5` |
| 2 | Harden LCD16 and getImage bounds | `FlyWeb/seguridad/pendiente/skia/0002-M156-SkScalerContext-Harden-LCD16-and-getImage-bounds.patch` | `5c3a0dd308b733a060dc6df04f063cf0107c0e3e8ce0cb223dbe211e05c8a5e5` | `38a6e5929e15f7baf10255eb46e1a26bf04f28a3` |
| 3 | Restrict scissor by dst-read bounds | `FlyWeb/seguridad/pendiente/skia/0003-M156-Ganesh-Restrict-scissor-by-dst-read-bounds.patch` | `75106fc59b56685184f3b1e8b2c082790224fda96648e2e897e4552e523662fb` | `a80446c2f5e720149f24912fd382ae713c8f9a07` |
| 4 | Drop mask domain in SoftwarePathRenderer | `lamosquita-net/skia` commit `912a640f0c8c62646acdb24487815e025d8175c3` | — | `8609c73828d976a657e97f0567c324b4c2ac8e85` |
| 5 | Call predrawNotify on source-free saveLayer draws | `lamosquita-net/skia` commit `0cf3473ee5ef9631c69e5ae7da8a540575929aa2` | — | `2c7c53c23e1bfbe3e07449087cb96e01592368a0` |
| 6 | Call the submitted procs during abandon | `lamosquita-net/skia` commit `3cdaf9a1fccc85092e9e258b324c76f8f8089b98` | — | `dff143c4cb3e6c94480bb36fad7f5f1f0de3fc92` |
| 7 | Only create child symbol tables for required blocks | `lamosquita-net/skia` commit `aca8f6385a2031b8639eb0669806557e7095cbec` | — | `1042f2d4dd0e9972b170643fa2d05b58259eecf7` |
| 8 | Use 64-bit generation IDs in ClipStack | `buzon/LOCAL/20261205-1100-MOTOR-48-candidata-330-arbol-unico/skia/0001-M156-ganesh-Use-64-bit-generation-IDs-in-ClipStack.patch` | `cf087089646310f9574c7e415b47bcd440aa5ee01f742d4ca7c223f9d8f677e6` | `cb77b0a11c37477807c00258ae9cbf7d4da44a90` |
| 9 | Vulkan: don't readback on device lost | `buzon/LOCAL/20261205-1100-MOTOR-48-candidata-330-arbol-unico/skia/0002-M156-Ganesh-Vulkan-Don-t-readback-on-device-lost.patch` | `4dabcb0712ffa154c66a195d307ba76ab6292a7020e1bf18a64f66cb5daa44f5` | `e2d10c0ca4a367f07cd9ab3ae96f0ceb3b89da9a` |
| 10 | Clamp coords in nearest decal subsets | `buzon/LOCAL/20261205-1100-MOTOR-48-candidata-330-arbol-unico/skia/0003-M156-Ganesh-Clamp-coords-in-nearest-decal-subsets.patch` | `639f8b848c40169af18cc564d6f47727701879965ad3b0ff4a06f0eb7d5f332f` | `5f10105486f508dd10d7dde2f67664a2a772ae66` |
| 11 | Keep nearest decal subset test edges within fp16 precision | `buzon/LOCAL/20261205-1100-MOTOR-48-candidata-330-arbol-unico/skia/0004-M156-Keep-nearest-decal-subset-test-edges-within-fp1.patch` | `db863658c57187778fb878ac7714566539316197710abc892f7c8d0d45c19a0c` | `02409b46fd7b6c4d01ff6471f84bd6aa64cc3e57` |

Los commits 4 a 7 están en la rama `local/323-skia` de `lamosquita-net/skia`, encima de los 1 a 3 (`d3d52285`,
`c0da4227`, `675eb2e7`) y de la misma base.

## angle (`third_party/angle`)

Base: `271bafce1620bf9e283a394fc2414c74220093f5`.

| # | Parche | Fuente | sha256 | patch-id |
|---|---|---|---|---|
| 1 | Validate extensions in ValidES3ExtensionFormatCombination | `FlyWeb/seguridad/pendiente/angle/0001-M156-Validate-extensions-in-ValidES3ExtensionFormatCo.patch` | `5089455d72de7c9caa956bf0a490f3d826a0ad5dd8ba8aefc3b5f871713f33f7` | `53571bf905ca68102849e3d52f399699d5761859` |
| 2 | B1d: honor Chromium's explicit Metal device id on macOS < 10.15 | `lamosquita-net/angle` commit `47207c30b7453cf82ffb8b436eeaa8555f579916` | — | `57baefed9902b7c5c48cce8c036a2256425ca123` |

B1d es solo Mac, inerte en Android: solo toca `src/libANGLE/renderer/metal/DisplayMtl.mm`, que no se compila para
Android. Se deja para que el árbol de angle sea el mismo en todas las plataformas.

## leveldb (`third_party/leveldatabase/src`)

Base: `7ee830d02b623e8ffe0b95d59a74db1e58da04c5`.

| # | Parche | Fuente | sha256 | patch-id |
|---|---|---|---|---|
| 1 | Prevent potential integer overflow when validating block entry lengths | `buzon/LOCAL/20261205-1100-MOTOR-48-candidata-330-arbol-unico/leveldb/0001-Prevent-potential-integer-overflow-when-validating-b.patch` | `4bf23704bcef9d9b35fa573f8fd491746615e8f637efcab13c318164c8992ee3` | `cb3901f0ead5ebca99d9c5df50fecf2ce38b6392` |

## Iconos de buscadores (`brave/android/.../search_engines/res/drawable-nodpi`)

Sacados tal cual, sin retocar, de la etiqueta `<Image>` (URI `data:` en base64) de los plugins de búsqueda de iOS de Brave
que hay en este mismo árbol, `ios/brave-ios/Sources/Brave/Assets/SearchPlugins/`. Los usa `FlyWebSearchEngineIcons`.

| Icono | Plugin de origen | Formato | sha256 |
|---|---|---|---|
| `ic_flyweb_search_engine_duckduckgo.png` | `duckduckgo.xml` | PNG 96x96 con transparencia | `e915b12c2f347733d437436ee7ae06b48f6d7d381c42ec5776c4fcde11b6de18` |
| `ic_flyweb_search_engine_qwant.png` | `qwant.xml` | PNG 96x96 con transparencia | `944ba44be78682784dcadf49693bdc6120620f3af82e6585b50af97a15a4438c` |
| `ic_flyweb_search_engine_ecosia.jpg` | `ecosia.xml` | JPEG 48x48 | `b9718d89fd5336827959f1bb52521172908b0a12069ee74dea948cdcc2c73f86` |

## No borrar

Las ramas `local/323-skia` de `lamosquita-net/skia` y `local/323-angle` de `lamosquita-net/angle` no se pueden borrar
mientras Android dependa de ellas: son la única copia publicada de los parches skia 4 a 7 y de angle B1d.
