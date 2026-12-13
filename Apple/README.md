# Open Rune on Apple TV (tvOS) and iPhone/iPad (iOS)

Personal builds only. The app bundle contains **your own** Rune game files, so it must never be
published or shared. It uses the same engine as the desktop builds: SDL2 for the UIKit window and
input, Vulkan through MoltenVK, and the in-engine Open Rune menu driven by touch, the Siri Remote
or a game controller.

Tested on an Apple TV 4K (2nd generation, A12, tvOS 27), an iPhone 18 Pro Max (iOS 27) and the
tvOS, iPhone and iPad simulators: menu, campaign, saves, sound, touch controls, Siri Remote menu
navigation and a SteelSeries Nimbus gamepad. A real iPad has not been tested yet.

## Game files

Open Rune needs the original game data from your own copy of **Rune Classic (Steam)** or
**Rune Gold (GOG)**. Copy these folders from the game's installation directory into
`Apple/GameData/` in this checkout:

```
Apple/GameData/
├── System/
├── Maps/
├── Meshes/
├── Music/
├── Sounds/
└── Textures/
```

`Apple/GameData/` is git-ignored, so the files never end up in a commit. You can instead point
the build at an existing installation with `-DOPENRUNE_GAME_DIR="/path/to/Rune"`; only the six
folders above are packaged (about 820 MB). Typical installation folders:

- Steam on macOS: `~/Library/Application Support/Steam/steamapps/common/Rune Classic`
- Steam on Windows: `C:\Program Files (x86)\Steam\steamapps\common\Rune Classic`
- GOG: the folder you installed Rune Gold into (the one that contains `System`)

**Other languages.** Localized game files are packaged like the rest: text files next to the
English ones in `System/` (for example `*.det`, `*.frt`, `*.rut`) and localized audio packages in
`Sounds/` (for example `VoiceOverSnd.rut_uax`). Settings → Interface → Language then offers every
language whose text files are present; restart the game after changing it.

The game files are read-only inside the app. On first launch the app prepares a writable game
folder in `Library/Caches`: `System/` is copied (the engine writes `SE-*.ini` and saves next to
it) and the other folders are APFS clones of the bundle, which use no extra space. Files that a
newer build adds (for example a language) are added on the next launch; existing files, settings
and saves are kept.

**tvOS has no persistent app storage.** The system may purge `Library/Caches` when the Apple TV
runs low on space; saves and settings are then lost (the next launch prepares the folder again).

## What works

- Campaign, saves, settings and the in-engine menu (touch on iPhone/iPad).
- **Siri Remote:** menu navigation (swipe or click the edges, click to select, Back/Menu to go
  back). On Apple TV the open settings tab is drawn subdued and tabs follow the focus, so only one
  item is highlighted at a time.
- **Game controllers** (MFi, Xbox, PlayStation): same bindings as the Windows build. Kick is on
  RB/R1 as well as the right-stick click, for MFi pads without stick clicks. During play the D-pad
  picks weapons: up sword, right hammer/mace, down axe (only those Ragnar carries), left the next
  weapon. L2/R2 press at 40% travel and release below 15%, so a trigger held near one point does
  not repeat Block (which chained shield bashes).
- **Touch controls on iPhone/iPad:** ported from Android (`Apple/AppleTouchControls.mm`: same
  layout, icons, sticks, look area and double-tap-to-jump). They show during play, hide in menus,
  cutscenes and on the death screen, and hide once a physical controller is used (they return
  when it disconnects). The Kick button only shows while the character can kick (Laws of Battle,
  kick-capable model). An extra Weapon button switches to the next carried weapon (Rune's own
  NextWeapon does nothing; Rune's SwitchWeapon 2/3/4 draw a sword, hammer or axe). During play,
  touches outside the controls are ignored instead of acting as Attack clicks. Text fields open
  the system keyboard.
- **Screen:** landscape only, at the display's full resolution. On iPhones with a notch or
  Dynamic Island the game stays inside the safe area with black side bars; Settings → Video →
  Display → Screen area → Full screen stretches it under the cut-out instead. On iPhone the HUD,
  subtitles and game messages are drawn about twice as large as on a 1024×768 monitor, so they
  stay readable on the small screen.
- **Graphics** adapt to the device. A12-class GPUs (tier-1 Metal argument buffers) use the
  non-bindless renderer automatically. A fresh install starts with the Balanced preset and a render
  scale that keeps the 3D scene near 1080p worth of pixels (4K Apple TV: 50%, iPhone/iPad: 75%);
  menus stay at full resolution.
- **Background:** while the app is in the background it renders nothing and pauses its sound
  (iOS forbids GPU work there); the game continues where it was when you return.
- A start-up loader (the Open Rune emblem with a turning gold ring) covers the window until the
  menu is on screen.

## What is not available

- **Multiplayer is off** (the menu item is hidden). Finding and hosting games and bots start
  separate processes (server, bot clients, the HyperDHT discovery runtime), which tvOS and iOS do
  not allow. Android embeds the discovery runtime (Bare Kit, which also supports iOS), so Find
  games could return later.
- **Update checks and external links** are disabled (they start other programs).
- **No Quit item** (Apple's guidelines); leave the app with Home/TV.
- **No window mode:** the game is always full screen, so Settings has no Window mode option.
- **Cutscenes** that the original marks as not interruptible (for example the opening in Ragnar's
  village) cannot be skipped, unless you build with `OPENRUNE_CUTSCENE_SKIP` (see below).

## Build options

| CMake option | Default | Meaning |
|---|---|---|
| `OPENRUNE_APPLE_SDL_SOURCE` | — (required) | SDL2 2.32.10 source folder |
| `OPENRUNE_MOLTENVK_XCFRAMEWORK` | — (required) | `MoltenVK/MoltenVK/dynamic/MoltenVK.xcframework` |
| `OPENRUNE_GAME_DIR` | `Apple/GameData` | Folder with your game files |
| `OPENRUNE_BUNDLE_ID` | `local.openrune.game` | Bundle identifier; must match your provisioning profile on a device |
| `OPENRUNE_CUTSCENE_SKIP` | `OFF` | Adds a Skip for cutscenes: a Skip button on iPhone/iPad, Select on the Siri Remote or A on a controller (Apple TV shows a hint). It plays the cutscene eight times faster to its end, so its script still runs completely; sound plays fast too. Off keeps the original behaviour. |

## Prerequisites

- Xcode with the tvOS and/or iOS platform; for the simulator also its runtime, for example
  `xcodebuild -downloadPlatform tvOS`.
- `brew install cmake ninja`.
- SDL2 2.32.10 source (same version as Android):
  https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
- MoltenVK 1.4.2 `MoltenVK-all.tar` from https://github.com/KhronosGroup/MoltenVK/releases
  (the only archive with tvOS). Use `MoltenVK/MoltenVK/dynamic/MoltenVK.xcframework`: MoltenVK is
  embedded as a framework, because a static link would merge volk's `vk*` function pointers with
  MoltenVK's `vk*` functions of the same names.

## Build

```sh
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
cmake -B build-tvos -G Ninja \
  -DCMAKE_SYSTEM_NAME=tvOS -DCMAKE_OSX_SYSROOT=appletvos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 \
  -DCMAKE_BUILD_TYPE=Release \
  -DOPENRUNE_APPLE_SDL_SOURCE=/path/to/SDL2-2.32.10 \
  -DOPENRUNE_MOLTENVK_XCFRAMEWORK=/path/to/MoltenVK/MoltenVK/dynamic/MoltenVK.xcframework \
  -DOPENRUNE_BUNDLE_ID=com.yourname.openrune
cmake --build build-tvos --target SurrealEngine   # -> build-tvos/OpenRune.app
```

Use a separate build folder for each target:

| Target | `CMAKE_SYSTEM_NAME` | `CMAKE_OSX_SYSROOT` |
|---|---|---|
| Apple TV | `tvOS` | `appletvos` |
| Apple TV simulator | `tvOS` | `appletvsimulator` |
| iPhone / iPad | `iOS` | `iphoneos` |
| iPhone / iPad simulator | `iOS` | `iphonesimulator` |

The build packages the game files, MoltenVK, the icons and the launch screen into the app.
`Apple/make_icons.swift` creates the icons (a layered parallax icon and Top Shelf images on tvOS),
the launch screen and the loader emblem from `Resources/open-rune-mark.png` and
`Resources/menu-background.png`; CMake compiles them with `actool`, as Xcode would. Nothing
generated is committed. iOS caches launch screens, so after changing the icons the first launch
may still show the previous emblem.

## Run in the simulator

```sh
codesign --force --sign - build-tvos-sim/OpenRune.app/Frameworks/MoltenVK.framework
codesign --force --sign - build-tvos-sim/OpenRune.app
xcrun simctl boot "Apple TV 4K (3rd generation) (at 1080p)"
xcrun simctl install booted build-tvos-sim/OpenRune.app
xcrun simctl launch --console-pty booted com.yourname.openrune
```

In Xcode 27 the simulator window is in `Xcode.app/Contents/Applications/DeviceHub.app`. A
controller paired with the Mac is forwarded to the simulator. The simulator attaches the Mac
keyboard as a hardware keyboard, and SDL then ignores Siri Remote presses, so test remote
navigation on a real Apple TV. Mouse clicks in an iPhone/iPad simulator act as touches.

## Install on an Apple TV, iPhone or iPad

1. **Pair the device.** Apple TV: Settings → Remotes and Devices → Remote App and Devices, then
   select it in DeviceHub (or Xcode → Window → Devices and Simulators) on the Mac and enter the
   code it shows. iPhone/iPad: connect it with a cable and tap Trust. Turn on Developer Mode when
   asked (iPhone/iPad: Settings → Privacy & Security → Developer Mode).
2. **Get a signing identity and profile.** Add your Apple ID in Xcode → Settings → Accounts (a free
   Personal Team works; its profiles expire after 7 days). Xcode only creates profiles for Xcode
   projects, so build any small app project for the same platform once with automatic signing,
   your team, the same bundle identifier and the device as destination, for example with
   `xcodebuild -allowProvisioningUpdates -allowProvisioningDeviceRegistration`. The profile
   appears in `~/Library/Developer/Xcode/UserData/Provisioning Profiles`. Apple TV and
   iPhone/iPad need separate profiles.
3. **Sign and install:**

```sh
APP=build-tvos/OpenRune.app            # or build-ios/OpenRune.app
PROFILE=~/Library/Developer/Xcode/UserData/Provisioning\ Profiles/<uuid>.mobileprovision
IDENTITY="Apple Development: you@example.com (XXXXXXXXXX)"   # security find-identity -v -p codesigning
security cms -D -i "$PROFILE" > profile.plist
plutil -extract Entitlements xml1 -o entitlements.plist profile.plist
cp "$PROFILE" "$APP/embedded.mobileprovision"
codesign --force --sign "$IDENTITY" "$APP/Frameworks/MoltenVK.framework"
codesign --force --sign "$IDENTITY" --entitlements entitlements.plist "$APP"
xcrun devicectl list devices                      # find the device identifier
xcrun devicectl device install app --device <id> "$APP"
xcrun devicectl device process launch --console --device <id> com.yourname.openrune
```

On an iPhone/iPad signed with a free account, the first launch asks you to trust the developer:
Settings → General → VPN & Device Management → your Apple ID → Trust.

Re-run step 3 (and step 2 when the profile has expired) after every rebuild. Installing replaces
the running game, so save first; saves and settings stay on the device.
