<p align="center">
  <img src=".github/uvria.svg" width="320" height="81" alt="Uvria">
</p>

<h1 align="center">First Touch Soccer 15</h1>

<p align="center">
  <img src=".github/fts15.svg" width="460" alt="FTS 15">
</p>

<p align="center">
  <strong>Uvria Development</strong> · Android and iOS<br>
  <a href="codigo/">Engine</a> &nbsp;·&nbsp;
  <a href="integracao/android/">Android</a> &nbsp;·&nbsp;
  <a href="integracao/ios/">iPhone</a>
  <br><a href="README.md">Português</a> · English
</p>

## Decomp-FTS15

Uvria Development maintains this rewrite of First Touch Soccer 15, based on Android version 2.09. The C engine handles match simulation, career progression and the game interface. Each platform has its own layer for communicating with the device.

| Platform | Architectures | Native integration |
| --- | --- | --- |
| Android | ARM32 (`armeabi-v7a`) and ARM64 (`arm64-v8a`) | [Java and JNI](integracao/android/) |
| iPhone | ARM64 (`arm64`) | [C and Objective-C](integracao/ios/) · Uvria 15 [0.3.4, build 8](integracao/ios/identidade.h) |

## Source layout

| Directory | Contents |
| --- | --- |
| [codigo/](codigo/) | Match logic, physics, animation, rendering, audio, menus, career and saved games. |
| [tipos/](tipos/) | Structures, function signatures, constants and memory alignment rules. |
| [integracao/comum/](integracao/comum/) | External library interfaces and local responses for unavailable services. |
| [integracao/android/](integracao/android/) | Startup, expansion file access, native diagnostics and JNI exports. |
| [integracao/ios/](integracao/ios/) | Application lifecycle, display, touch input, audio, file access and engine communication. |
| [integracao/ios/motor/](integracao/ios/motor/) | iPhone-specific engine variants. |

### Finding the right implementation

Android uses all 1,208 C files in [codigo/](codigo/). The iPhone shares 1,175 of these files. For the remaining 33, the iOS implementation replaces the file of the same name with its counterpart in [integracao/ios/motor/](integracao/ios/motor/).

For example, the match HUD has separate implementations for [Android](codigo/uvria_CGraphicsHUD_14.c) and [iPhone](integracao/ios/motor/uvria_CGraphicsHUD_14.c). Both platforms share [ball physics](codigo/uvria_CBall.c).

## Reading guide

File names identify game components. Numbered suffixes distinguish files within a component and carry no architecture information.

| Area | Entry point | What to look for |
| --- | --- | --- |
| Match | [CBall](codigo/uvria_CBall.c) | Ball movement, player contact and collisions. |
| Career | [CSeasonSchedule](codigo/uvria_CSeasonSchedule_gera.c) | Tournament placement in the season calendar. |
| Squads | [CDataBase](codigo/uvria_CDataBase.c) | Teams, players and edit mode data. |
| Profile | [CMyProfile](codigo/uvria_CMyProfile.c) | Profile loading, statistics and saved data recovery. |
| Interface | [CFEPanelScreen](codigo/uvria_CFEPanelScreen.c) | Screen panel layout. |
| Pitch | [CGfxPitch](codigo/uvria_CGfxPitch.c) | Grass textures and pitch rendering. |
| Android | [UvriaPrepara](integracao/android/UvriaPrepara.java) | Display initialization and expansion file location. |
| iPhone | [iphone.m](integracao/ios/iphone.m) | UIKit events, touches and frame presentation. |
| iPhone | [visor.c](integracao/ios/visor.c) | Aspect ratio and screen coordinates. |

## Architecture compatibility

Pointers are wider on ARM64. A structure containing pointers can therefore occupy more memory on ARM64 even when its on-disk size is fixed.

[uvria_fts15_tipos.h](tipos/uvria_fts15_tipos.h) defines alignment rules and size checks. [uvria_disco.h](tipos/uvria_disco.h) handles reading and writing blocks containing pointers. When changing a field used by profiles or saved games, check both its memory layout and its on-disk representation.

## Notes from Uvria Development

- **Scope.** This repository contains the rewrite's source files. Game resources, external dependencies and APK and IPA packages are excluded. On iOS, [dados.s](integracao/ios/dados.s) references an external block named `dados.rodata`. Building complete apps requires additional files.
- **Online services.** [uvria_semrede.c](integracao/comum/uvria_semrede.c) provides the offline responses needed for single-player mode. Multiplayer, purchase and advertising functions may exist even when their services are inactive.
- **Compatibility.** Uvria Development adapted the engine for ARM64. Changes to shared structures can affect both architectures and compatibility with existing saves.
- **Rights and distribution.** This is an independent Uvria Development project. Review the [source review license](LICENSE.md) and [third-party notices](THIRD_PARTY_NOTICES.md) before reusing content.
