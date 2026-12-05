<p align="center">
  <img src="screenshots/open-rune-mark.png" width="120" height="120" alt="Open Rune logo">
</p>

<h1 align="center">Open Rune</h1>

<p align="center">
  Rune Classic on native macOS, Windows, Linux and Android, with new combat, physics, multiplayer and graphics options.
</p>

<p align="center">
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-macos-arm64.zip"><strong>Download for macOS</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-windows-x64-client.zip"><strong>Download for Windows</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-linux-x64-client.tar.gz"><strong>Download for Linux</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-android-arm64.apk"><strong>Download for Android</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/tag/v1.2.1">Release notes</a>
</p>

[![Ragnar dual wielding a Viking short sword and Roman sword on Thorstadt, with WIP 4× character and scenery textures](screenshots/ragnar-dual-swords-wip-4x.jpg)](screenshots/ragnar-dual-swords-wip-4x.jpg)

*Captured in Open Rune with WIP 4× textures on Ragnar and the surrounding scenery. Dual wielding is an Open Rune addition.*

This started with a simple question. Could I get *Rune Classic* running natively on Android and keep the parts of the game I still love?

Open Rune grew into native macOS Apple Silicon, Windows, and Linux clients, Windows and Linux dedicated servers, an Android port, and a collection of optional changes to combat, movement, physics and presentation. I led the project using ChatGPT and Claude for development, with a local Qwen worker assisting some investigations.

**You need your own copy of Rune Classic.** First-time setup imports its maps, scripts, models, textures and sounds into Open Rune's data folder. [Get Rune Classic on Steam](https://store.steampowered.com/app/210950/Rune_Classic/).

## Start playing

**Current release: Open Rune 1.2.1, build 48**

| Platform | Download | First launch |
| --- | --- | --- |
| macOS Apple Silicon (ARM64) | [App ZIP, about 71 MB](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-macos-arm64.zip) | Extract the ZIP, drag **Open Rune.app** to Applications, and open it. |
| Windows x64 | [Client ZIP, about 24 MB](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-windows-x64-client.zip) | Extract the ZIP and run **Start Open Rune.cmd**. |
| Linux x64 | [Client tar.gz, about 53 MB](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-linux-x64-client.tar.gz) | Extract the archive and run `./open-rune.sh` (Ubuntu 22.04+ / glibc 2.35+, Vulkan, SDL2, OpenAL). |
| Android ARM64 | [APK, about 124 MB](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-android-arm64.apk) | Install the APK and open **Open Rune**. |
| Windows dedicated server | [Server ZIP](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-windows-x64-dedicated-server.zip) | Extract it and follow the included hosting README. |
| Linux dedicated server | [Server tar.gz](https://github.com/Mokomis/open-rune/releases/download/v1.2.1/open-rune-1.2.1-linux-x64-dedicated-server.tar.gz) | Extract it and run `./start-server.sh /path/to/Rune --public --mode dm --players 12 --bots 4`. |

1. Choose **Use an existing Rune installation** in the setup screen. It also offers a Steam purchase link.
2. Select the complete Rune Classic folder. On Android, copy that folder into accessible device storage first.
3. Let the import finish, then begin a campaign or open **Multiplayer**.

macOS bundles MoltenVK (Vulkan over Metal), OpenAL, SurrealVideo and its own Node.js HyperDHT discovery runtime in a self-contained app bundle. Because the app is ad-hoc signed rather than notarized, right-click **Open Rune.app** → **Open** (or allow it in **System Settings → Privacy & Security**) on first launch.

Windows needs a Vulkan-capable graphics driver. If Windows reports a missing Microsoft runtime DLL, install the Microsoft Visual C++ x64 Redistributable. Internet hosting and **Find games** on Windows use a separately installed Node.js x64 runtime. Android bundles its discovery runtime. The Windows dedicated-server launcher also uses Python 3.

Install Android updates over the existing app to retain its data. The in-game update checker links to newer GitHub releases for manual installation.

Linux x64 builds are compiled on Ubuntu 22.04 (glibc 2.35+) with the full Open Rune HUD and bundled HyperDHT `discovery/` modules. Install `libsdl2-2.0-0`, `libopenal1`, `libvulkan1`, `libcairo2`, and `nodejs` (plus `python3` for the dedicated server launcher). On Steam Deck (`SteamDeck=1`), Open Rune automatically uses a Steam Deck shadow profile (1 dynamic shadow light by default, overridable in Settings) alongside CPU-optimized mesh batching, fast shadows, and multi-threaded map-load environment probes. Linux builds are CI-compiled and discovery-tested; graphical desktop testing on Linux is still community-verified.

## What Open Rune adds over original Rune Classic

Open Rune rebuilds *Rune Classic* on a modern native engine while preserving the original campaign, maps, weapons, and UnrealScript gameplay.

### Engine & Platforms
- **Modern 64-bit C++20 Engine (SurrealEngine Fork):** Replaces the 2000-era 32-bit Direct3D/OpenGL Unreal Engine 1 binary with a native C++20 engine that runs your original Rune Classic game files directly.
- **Native Vulkan Renderer (Metal via MoltenVK on macOS):** Overlapped frame submission, triple-buffered Metal VSync on macOS, Swappy frame pacing on Android, and native high-DPI, widescreen, and FOV support.
- **Cross-Platform Native Clients & Cross-Play:** Native clients for **macOS Apple Silicon (ARM64)**, **Windows x64** (client + dedicated server), **Linux x64** (client + dedicated server, with Steam Deck auto-profile), and **Android ARM64**, all able to play together in the same match.
- **Stability & Camera Polish:** Close-camera occlusion fading, smoother stair/ceiling recovery, and upstream SurrealEngine stability, physics, and lighting fixes.

### Graphics, Lighting & Atmosphere
- **Remastered Lighting & Dynamic Shadows:** Modern lighting pipeline with up to **8 dynamic shadow-casting lights** (3 nearby by default), **Physical GGX** material response, and baked **local environment probes**.
- **Native Crest 3D FFT Water:** Real-time 16-cascade FFT wave simulation adapted from Crest 4.23.0 to Vulkan compute shaders, with surface refraction and underwater distortion across macOS, Windows, and Android.
- **Dynamic Outdoor Snowfall:** Automated Clear, Light, and Heavy snowfall in outdoor areas (with per-client override).
- **Surface Detail & Post-Processing:** Procedural material maps, normal/bump detail, parallax depth, adaptive sharpening, up to 16× anisotropic filtering, shadow/midtone clarity tuning, Enhanced bloom, and optional SSAO ambient occlusion.
- **Upgraded Fire, Gore & Effects:** Fuller fire and embers, sharper combat impacts, enhanced gore, and persistent blood stains.
- **Optional 2× / 4× Remastered Texture Pack:** In-app downloader with **542 approved remasters** (698 texture entries) at both resolutions, explicit download consent, and instant tier switching.
- **Scaling & Anti-Aliasing by Platform:**
  - **macOS (ARM64) & Windows (x64):** Native (100%), 75%, 50%, and 25% scene resolution with GPU GSR upscaling (menus stay full native resolution), plus Off / 2× / 4× MSAA.
  - **Android (ARM64):** Native (100%), 75%, 50%, and 25% scene resolution with **Hardware Scaling** or **Snapdragon GSR** upscaling, plus Off / 2× / 4× MSAA, refresh-rate requests, and Swappy frame pacing.

### New Combat Moves & "Laws of Battle" *(all optional & host-configurable)*
- **Dual Wielding & Crossed-Weapon Blocking:** Wield two compatible one-handed weapons with alternating strikes, dual-wield chest impale finishers, and crossed-blade blocking.
- **Combat Kick (with Leg Severing):** Close-range shove to break turtles; catching an exposed kicking leg with a sword severs it, leaving the fighter hopping and bleeding.
- **Shield Bash & Shield Rush:** Double-tap Block for a stunning shield swipe with head recoil, or hold Block + Attack to bull-rush enemies.
- **Two-Handed Aerial Slam:** Double-jump and Attack with a heavy two-handed weapon for a plunging ground slam.
- **Giant Leap (Multiplayer):** Directional double-tap Jump for high-mobility arena combat (plus optional **Special Moves Without Rage**).
- **Spider Monkeys (Wall Climbing):** Jump onto walls and hold Use to grab, climb, and traverse vertically.
- **Corpse & Loose Prop Throwing:** Pick up and hurl finished corpses or loose stools, kegs, and buckets as physics projectiles.

### Physics, Animation & Characters
- **Jolt Rigid-Body Physics & Ragdolls:** Recoverable physical knockdowns, articulated ragdoll corpses, wall-slam damage/stuns, sword impale pinning, and breakable loose props (**Standard**, **Cinematic**, and **Legacy** modes).
- **Character IK & Active Physics:** Foot placement IK on uneven ground, smoothed airborne jump IK, dynamic joints, physical hit-reaction recoil, outdoor visible breath on living Vikings, and distinct idle gestures for undead rosters.
- **Upgraded Animation & Combat Interpolation:** Smooth sub-tick animation interpolation, immediate attack/block anticipation, and cleaner dual-wield and combat playback.
- **36 Characters / 37 Character-Skin Combinations:** Full animated character and skin browser usable in both Multiplayer and new Campaigns.

### Multiplayer, Networking & Smarter Bots
- **Rewritten C++ Multiplayer & Encrypted Transport:** Authoritative-host networking over **Mbed TLS DTLS** encryption, with local movement prediction, adaptive interpolation, ~33 ms late-block forgiveness, and connection recovery.
- **Serverless Public Discovery (HyperDHT):** Built-in **Find games** browser and **Host & Play** with no central master server. Host from macOS, Windows, Android, or the Windows dedicated server, or share private invitation files.
- **Up to 16 Players & Automatic Bot Bumping:** Matches support up to 16 participants (humans + bots), and connecting human players automatically replace a bot when joining a full match, with **Find games** showing bumpable bot slots as open.
- **Overhauled Tactical Bots:** Weapon-measured reach, whiff punishes, 1v1 blocking/defense, third-partying and wounded-target selection, closing-velocity swing timing, lift/map traversal, and randomized Nordic names and appearances.
- **Custom Deathmatch Map (`DM-JarlsHall`):** Original octagonal three-level Viking great hall designed for Open Rune with a sunken lever-triggered fire-trap pit, balcony sightlines, jump tarps, side rooms (Mead Hall, Armoury, Shrine, Courtyard), and a hidden well tunnel.

### UI, HUD, Audio & Controls
- **Unified Norse Knotwork UI & Animated Main Menu:** Braided iron knotwork interface across macOS, Windows, and Android, featuring live additive flickering main-menu flames, wet-stone puddle reflections, and solid opaque confirmation dialogs.
- **Native Platform HUD & In-World Respawn:** CoreGraphics/CoreText HUD on macOS, GDI+ HUD on Windows, customizable View HUD on Android, and an in-world multiplayer **Respawn** button instead of a full-screen menu interruption.
- **Remastered Audio:** Environmental EFX reverb, sound muffling, and optional HRTF headphone spatial audio.
- **Haptic & Rumble Feedback:** Event-driven vibration for weapon hits, incoming damage, shield blocks, kicks, shield bashes, heavy landings, and item pickups, with an on/off toggle and strength slider (XInput dual-motor gamepad rumble on Windows; controller and device vibration on Android).
- **Full Controller, Mouse & Touch Support:** Lossless sub-pixel mouse input, gamepad support, and customizable dual-stick touch controls on Android.

## Play the campaign or host a match

**The single-player campaign should be playable and finishable from start to finish, though it has not been 100% manually vetted end-to-end.** It has been verified primarily through automated testing, representative level checks, transitions, and save/load checkpoints. Full playthrough feedback is welcome.

Choose the original story character or select from **36 original character entries and 37 character/skin combinations**. The browser has animated cards, larger previews and skin selection. Campaign character choice applies when starting a new campaign; existing saves retain their character.

Multiplayer supports **Deathmatch, Team Deathmatch, Arena and HeadBall**, using compatible original maps. macOS, Windows and Android players can join the same Open Rune match.

- **Host and play** from any client, or use the Windows dedicated server.
- Set a server name, mode, maps, rotation, limits, starting bots and Laws of Battle before hosting.
- Add or remove bots during a hosted match; bots are automatically bumped to make room when human players join a full match. Tactical bots use weapon-measured reach, whiff punishes, one-on-one defense, target selection and closing-velocity swing timing, with random character appearances and Nordic-flavored names.
- Use **Find games** for public HyperDHT discovery, or join with a shared invitation.
- Keep a player name across matches. Team-colored overhead names identify allies and opponents. Hiding names keeps the team markers; **[BOT]** appears in the scoreboard.
- An in-world **Respawn** button on death, connection recovery, movement prediction and adaptive smoothing keep matches responsive.

The current participant limit is **16, including bots**. Host and client must have compatible gameplay and network versions. Original Rune servers use a different networking protocol.

## Multiplayer networking

Open Rune's multiplayer uses a new C++ networking layer written for this project. The original Rune gameplay and mode scripts run through an Open Rune host, which decides movement, weapon contacts, damage, blocking, pickups, physics and scoring. This also lets the new combat moves follow the same rules for players and bots.

Clients send their inputs and receive world snapshots and confirmed combat results. Local movement prediction, immediate attack/block presentation and adaptive interpolation keep controls responsive while the host resolves the match. Important events have reliable delivery; current movement and snapshots use update paths that can discard stale information.

Melee keeps its authored attack wind-ups. The host allows up to two simulation ticks, about **33 ms**, for an on-time block that arrives late. Committed damage stays committed.

The networking uses Mbed TLS for authenticated DTLS encryption and HyperDHT for public discovery and peer connections. These libraries provide the security and discovery foundations for Open Rune's own game protocol.

[Networking source](Network) · [Combat timing](Docs/RunePort/NETWORK-RESPONSIVENESS.md) · [Combat animation playback](Docs/RunePort/COMBAT-INTERPOLATION.md)

### How Find games builds the server list

Public hosts advertise their identity through **HyperDHT**, a distributed peer-discovery network. The browser assembles its list by finding those hosts and asking them for their current status. We operate no central Open Rune master directory.

1. Choose **Host game** with public visibility and start the match. Your client or dedicated server announces the host identity to the shared network.
2. Another player opens **Find games**. Open Rune looks for hosts advertising the compatible protocol.
3. Each candidate must answer a fresh, authenticated status request before it appears. The browser shows the match name, mode, current map, player count and capacity.
4. Selecting a host requests a player slot and establishes the encrypted connection. The Open Rune host continues to run the match and decide gameplay.

Refresh checks hosts again, helping filter stale advertisements after a host stops or disconnects. Discovery is best effort; one search may find only some available matches. HyperDHT uses public bootstrap infrastructure to find peers and can attempt NAT traversal. Restricted networks or blocked UDP can still prevent joining.

A hosted match lasts while its host runs. Players can host for a game night or run the Windows dedicated server for longer sessions. Invitation-only matches use shared invitations and stay out of the public list.

[Discovery implementation and hosting details](Tools/RuneDiscovery/README.md)

## Choose your Laws of Battle

Single-player and multiplayer have separate checklists. Choose campaign rules before starting or change them under **Settings → Gameplay → Laws of Battle**. Hosts choose multiplayer rules before starting their match. Eligible enemies and bots obey the enabled rules.

| Law | What it adds |
| --- | --- |
| Kick | A close-range shove. Shields absorb most of its force. A sword strike that catches an exposed kicking leg can sever it, leaving a surviving fighter hopping and bleeding. |
| Shield bash | Double-tap Block with a shield for a swipe, head recoil and a brief stun on a clean hit. |
| Dual wield | Use a second compatible one-handed weapon. Attacks alternate between hands. |
| Crossed-weapon block | Hold Block with two weapons for weaker protection than a shield. |
| Giant leap | Double-tap Jump in a direction during multiplayer. |
| Shield rush | Hold Block and press Attack with a shield to stow the weapon and charge forward. |
| Two-handed aerial slam | Jump, tap Jump again in the air, then Attack with a heavy two-handed weapon. |
| Corpse pickup & throw | Use near an intact, finished corpse to lift it. Attack or Throw launches it; Use drops it. |
| Loose prop interaction | Lift, throw or kick eligible loose stools, kegs and buckets. |
| Physical knockdowns | Strong impacts can send eligible fighters into recoverable ragdolls. |
| Tactical campaign enemies | Give eligible campaign humanoids more deliberate spacing, defense and use of permitted moves. |
| Special moves without rage | Allow the enabled leap and shield rush without bloodlust. Equipment requirements and cooldowns still apply. |
| Spider Monkeys | Jump toward a wall and Use to grab it, then move to climb or traverse. |

**Giant leap is disabled for everyone in the campaign.** Spider Monkeys defaults Off there. Bosses, scripted actors and incompatible creatures retain their movement safeguards.

[Full Laws of Battle controls and rules](Docs/RunePort/LAWS-OF-BATTLE.md) · [Character selection](Docs/RunePort/CHARACTER-SELECTION.md)

## Physics and character movement

**Standard** physics is the default and uses the more exaggerated behavior previously called Chaos. **Cinematic** and **Legacy** are also available.

Supported characters have foot placement on uneven ground, physical hit reactions, recoverable knockdowns and articulated corpses. Hard wall impacts can add damage and stun. Combat-driven bodies and thrown props can break eligible loose objects. Scripted scenery has its own handling.

Animation interpolation and multiplayer combat playback have been improved, including dual-wield poses, attack anticipation and block response. Living characters show breath outdoors. Undead have their breathing idle motion suppressed and use additional idle gestures.

[Physics details](Docs/RunePort/CINEMATIC-PHYSICS.md) · [Character IK and reactions](Docs/RunePort/CHARACTER-IK-ACTIVE-PHYSICS.md) · [Combat interpolation](Docs/RunePort/COMBAT-INTERPOLATION.md)

## Graphics, audio and controls

The themed settings menus group each feature under Video, Audio, Controls, Interface or Gameplay.

| Area | Options and changes |
| --- | --- |
| Lighting | Original and Remastered lighting; nearby moving shadows (three nearby by default, up to eight shadow-casting lights across macOS, Windows and Android); Physical GGX material response and local environment probes. |
| Surfaces | Material maps, surface detail and depth, adaptive sharpening, up to 16× anisotropic filtering, shadow/midtone tuning, Enhanced bloom and optional ambient occlusion. |
| Water | Original and Enhanced water, plus experimental native **Crest** 3D FFT waves, refraction and underwater distortion on macOS, Windows and Android. |
| Effects | Fuller fire, embers, combat impacts, gore and persistent blood stains, plus animated additive main-menu flames and wet-stone reflections. |
| Weather | Changing Clear, Light and Heavy snowfall in outdoor areas. Each client can follow automatic weather or force Off, Light or Heavy. |
| Display & pacing | Widescreen framing, a field-of-view slider, selectable frame-rate targets, Off/2×/4× MSAA, and frame pacing. macOS uses overlapped submission, triple-buffered Metal VSync and lossless sub-pixel mouse accumulation; Android adds refresh-rate requests and Swappy frame pacing. |
| Scaling | **macOS & Windows:** Native, 75%, 50% or 25% scene resolution with GPU GSR upscaling (menus stay full resolution). **Android:** Native, 75%, 50% or 25% rendering with Hardware Scaling or Snapdragon GSR. Settings show the active resolution and scaling method. |
| Audio | Environmental reverb, sound muffling and optional headphone spatial audio. |
| Input and HUD | Unified Norse knotwork iron menus with solid opaque confirmation dialogs, native HUD rendering (CoreGraphics/CoreText on macOS, GDI+ on Windows, Android View HUD), an in-world multiplayer **Respawn** button, keyboard/mouse navigation, controller support and device-dependent rumble. Android adds movable/resizable HUD elements, horizontal or vertical meters, two touch sticks and movable/resizable touch buttons. |

Touch controls hide when a physical controller is connected, while Menu stays available. Double-tapping the center of the right touch stick also jumps.

Crest and ambient occlusion remain experimental and can be expensive on mobile GPUs. Hardware Scaling depends on the device's display path and may use GPU composition. Performance varies with the map, effects, bot count, device and render resolution.

[Native Crest implementation](Docs/RunePort/CREST-NATIVE.md) · [Material lighting](Docs/RunePort/MATERIAL-LIGHTING-PROBES.md) · [Outdoor weather](Docs/RunePort/SNOW.md)

## Optional remastered textures

**Original artwork is the default. Both WIP 2× and WIP 4× are unfinished and incomplete.**

Select either WIP tier under **Video → Textures & surfaces**. Open Rune shows the download size and asks permission. **Cancel** keeps your current artwork. **Download** prepares the pack on an unmetered connection, then applies the selected tier. You can play with Original while it installs.

The shared pack contains **542 approved remasters**, covering **698 in-game texture entries** at both resolutions. Assets without a replacement use their original artwork. The artwork combines local AI upscaling and generative remaster work, with color calibration, mipmaps and material maps.

| Platform | Download | Installed pack |
| --- | --- | --- |
| Windows | About 9.1 GB | About 21.6 GB |
| Android | About 4.25 GB | About 4.25 GB |

Allow additional space for the download and extraction. Downloading either tier makes both tiers available. Switching between installed tiers needs no further download. Texture resolution and the game's rendering-resolution percentage are separate settings.

The older 1.0.0 release stores the texture parts used by the in-app downloader. GitHub labels them **Optional WIP textures · Downloaded by Open Rune**.

| Original artwork | WIP 4× artwork |
| --- | --- |
| [![Original stonework and wood on DM-Hildir](screenshots/windows-original.jpg)](screenshots/windows-original.jpg) | [![The same DM-Hildir view with WIP 4× replacements](screenshots/windows-remastered.jpg)](screenshots/windows-remastered.jpg) |

## Screenshots

These captures show development builds. Select an image to see it at full size.

| Android gameplay and touch controls | Themed title screen |
| --- | --- |
| [![Ragnar with touch controls in a stone interior](screenshots/android-gameplay.jpg)](screenshots/android-gameplay.jpg) | [![Open Rune title screen and menu](screenshots/main-menu.jpg)](screenshots/main-menu.jpg) |

| Multiplayer on Thorstadt | Water on DM-Seaside |
| --- | --- |
| [![Android client in a Windows-hosted Thorstadt match](screenshots/multiplayer.jpg)](screenshots/multiplayer.jpg) | [![Native Crest ocean waves on DM-Seaside](screenshots/seaside.jpg)](screenshots/seaside.jpg) |

## How this was built

Open Rune builds on **SurrealEngine**, an open-source reimplementation of the engine used by games from the Unreal Engine 1 era. Our fork runs Rune Classic's original content and UnrealScript through a native C++ engine, compiled for macOS ARM64 (Metal via MoltenVK), Windows x64 and Android ARM64, with Vulkan rendering.

The work combines source development with investigation of original-game behavior and binaries to recover missing engine contracts. New native systems handle networking, interface, input, rendering and optional combat. Jolt supplies the rigid-body physics backend. The water implementation adapts the MIT-licensed Crest 4.23.0 spectrum and FFT work to Vulkan.

AI-assisted work was checked through builds, native gameplay tests, repeatable input runs, screenshots and device testing. The original campaign, scripts and licensed game data still supply the worlds and much of Rune's behavior.

## Recent patches

| Release | Included updates |
| --- | --- |
| **1.2.1 · build 48** | Visual polish and Android native packaging fix: eliminated skybox crease lines and dot artifacts by keeping SkyZone portals at far depth for SSAO and disabling height fog and relief maps on skybox surfaces, tuned Nordic Rain into fast slanted world-vertical rain streaks, restored subtle natural cold-air breath for Ragnar and NPCs, smoothed swimming water ripples to remove center puckering, switched BSP lightmaps and shadow masks to clamp-to-edge and defaulted TAA to Off to eliminate motion streaking, fixed Android HUD Score and Menu overlap, and ensured the Android APK packages the freshly built `libruneclassic.so`. |
| **1.2.0 · build 47** | Chromatic-selective HDR bloom (richer warm glow on torches, lava, and runic weapons without washing out bright snow), real world-space animated underwater caustics projected onto submerged BSP floors and riverbeds, expanded 8-actor dynamic character contact shadows, Nordic Rain weather mode alongside snowfall, and a full Desktop and Android UI/Menu redesign with two-line category cards, universal auto-scrolling settings viewports (zero overlap), forged On/Off toggle pills, Left/Right keyboard/gamepad cycling, slider help updates, and Title version badges. |
| **1.1.0 · build 46** | Sun-aligned screen-space god rays, neighborhood-clamped TAA temporal anti-aliasing, wet specular sheen on blood decals, weapon clash spark bursts with real dynamic point-light flashes, timed Perfect Parry and Riposte window, Souls-style Target Lock-On camera (middle-mouse, L key, gamepad left-stick click, and Android Move-stick double-tap), ambient cave dust motes, footstep water splashes and landing dust puffs, L1-cached shadow/environment BSP CPU optimization (`scene_ms` down to 6.23 ms), and in-game Settings toggles for TAA, Perfect Parry, and Target Lock-On on Desktop and Android. |
| **1.0.9 · build 45** | Major Visual Remaster and Combat Feel update: ACES filmic tone mapping, IGN-jittered screen-space god rays, subtle vignette, underwater caustics, soft-knee emissive bloom, contact-hardening shadows (PCSS with blocker-search early-out), depth-faded soft particles, volumetric height fog, dynamic character rim lighting, organic torchlight flicker, screen-space reflections (SSR) on Crest water, melee hitstop and micro screen shake, dynamic weapon swing trails, parallel shadow visibility prep, parallel multi-threaded skeletal skinning, and new in-game Settings toggles for Cinematic post-processing and Combat impact feel on Desktop and Android. |
| **1.0.8 · build 44** | Persistent GPU static BSP shadow vertex buffer (single batched draw call per shadow light with zero per-frame vertex uploads), cached per-surface relief light direction (~5 to 8% lower render CPU on top of 1.0.7), and upgraded resolution- and distance-scaled IGN-rotated SSAO with quality-tier tap scaling (Low 4 taps, Medium 8 taps, High 16 taps) and silhouette-halo rejection. |
| **1.0.7 · build 43** | Hotfix for character and skeletal mesh shading: fixed `VulkanRenderDevice::DrawGouraudTriangles` vertex normal and opacity packing so pixel-lit characters render with full lighting and shading instead of appearing flat-shaded and gray. |
| **1.0.6 · build 42** | Cross-platform CPU, shadow, physics and load-time optimizations (~14% lower CPU frame time on top of 1.0.5): persistent `USkelModel` pose caching with zero-copy mesh prep, frustum-culled static-light shadow tile caching, `ULevel::Tick` dormant-actor and compaction fast paths, idle Jolt physics skipping and hoisted actor scans, disk-cached environment probes (~300x faster repeat map loads), and desktop `VkPipelineCache` persistence enabled by default. |
| **1.0.5 · build 41** | Major cross-platform rendering and gameplay CPU optimizations (2.4x faster render CPU and 23% faster actor ticking), 4.75x faster multi-threaded desktop environment probe baking, Steam Deck GPU auto-detection (`VANGOGH` / `Custom GPU 0932`) in both Game Mode and Desktop Mode, Linux Vulkan frame overlap, native Linux x64 client and dedicated server with Cairo HUD rasterization, and multiplayer bot-scaling and deleted-actor snapshot crash fixes. |
| **1.0.4 · build 40** | Automatic bot bumping: connecting human players automatically replace a bot when joining a full match across macOS, Windows, Android and dedicated servers, and **Find games** counts bumpable bot slots as open for humans. |
| **1.0.3 · build 39** | Native macOS Apple Silicon (ARM64) client with CoreGraphics/CoreText HUD and bundled MoltenVK/OpenAL/HyperDHT; unified Norse knotwork UI, animated additive main-menu flames with puddle reflections, in-world multiplayer Respawn button and solid opaque modals; desktop Crest 3D FFT water and raised visual defaults; macOS triple-buffered Metal VSync, overlapped frame submission, persistent multiplayer frame pacing and smoothed jump IK; and six upstream SurrealEngine stability backports. |
| **1.0.2 · build 38** | Stronger tactical multiplayer bots (weapon-measured reach, whiff punishes, one-on-one defense, target selection and closing-velocity swing timing); slow-peer isolation and leg-sever disconnect fix; and Android in-game multiplayer Respawn button. |
| **1.0.1 · build 27** | Permission before a WIP texture download, a displayed download size, Cancel retaining the current artwork, and automatic application of the selected tier when installation finishes. |
| **1.0.0 · build 26** | Consolidated combat, character, physics, rendering and multiplayer updates; first-run game-file import; all approved 2×/4× remasters; and a host-join fix for intermission and map rotation. |

The Windows and Android release checks exercised game-file import, representative campaign save/load flows, the four multiplayer modes, discovery/joining and connection recovery. Build 27 also passed the OPPO download-prompt test with an empty cache, both Cancel paths, installation, switching tiers and in-game 2×/4× texture loading. Windows passed the consent flow and full installation using cached archives.

## Development and credits

The release includes the matching source archive, checksums, component notices and library sources. The update checker reports new versions and links to GitHub; installation of updates is manual. Multiplayer compatibility checks cover network protocol, gameplay rules and required content.

[Android build instructions](Android/README.md) · [Windows development instructions](Windows/README.txt) · [Networking and discovery](Tools/RuneDiscovery/README.md) · [Release history](https://github.com/Mokomis/open-rune/releases)

Open Rune is an independent fan project. SurrealEngine is by Magnus Norddahl, Lupert Everett and contributors. Rune Classic and its original artwork belong to their respective rights holders.

[SurrealEngine upstream](https://github.com/dpjudas/SurrealEngine) · [Project and dependency licenses](LICENSE.md) · [Component notices](NOTICE.txt)
