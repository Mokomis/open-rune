<p align="center">
  <img src="screenshots/open-rune-mark.png" width="120" height="120" alt="Open Rune logo">
</p>

<h1 align="center">Open Rune</h1>

<p align="center">
  A native 64-bit Vulkan reimplementation of <em>Rune Classic</em> for macOS, Windows, Linux, Steam Deck, and Android, with overhauled melee combat, Jolt rigid-body physics, Crest 3D FFT water, remastered lighting, and serverless cross-platform multiplayer.
</p>

<p align="center">
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.4/open-rune-1.2.4-macos-arm64.zip"><strong>Download for macOS</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.4/open-rune-1.2.4-windows-x64-client.zip"><strong>Download for Windows</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.4/open-rune-1.2.4-linux-x64-client.tar.gz"><strong>Download for Linux</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/download/v1.2.4/open-rune-1.2.4-android-arm64.apk"><strong>Download for Android</strong></a>
  &nbsp;·&nbsp;
  <a href="https://github.com/Mokomis/open-rune/releases/tag/v1.2.4">Release notes (v1.2.4)</a>
</p>

[![Open Rune title screen with braided Norse knotwork and animated flickering flames](screenshots/title-menu.jpg)](screenshots/title-menu.jpg)

*Open Rune 1.2.1 (build 48) unified title menu with live flickering torch flames and wet-stone puddle reflections.*

---

## What Open Rune Is, How It Works, and Why It Exists

### What it is
**Open Rune** is a native 64-bit C++20 engine port and modern expansion of Human Head Studios' *Rune Classic* (2000). It runs the full single-player campaign and 16-player multiplayer natively on **macOS Apple Silicon (ARM64)**, **Windows x64**, **Linux x64 / Steam Deck**, and **Android ARM64**, alongside headless **Windows** and **Linux** dedicated servers.

### What it does
Open Rune replaces the original 32-bit Direct3D/OpenGL Unreal Engine 1 executable with a modern Vulkan renderer, modern rigid-body physics, an encrypted peer-to-peer and dedicated-server multiplayer stack, and a comprehensive suite of optional combat, movement, visual, audio, and UI upgrades. Every gameplay and visual enhancement is configurable: you can play with every remastered system turned on, or flip the live **Compare original visuals** toggle and **Legacy** rules to experience classic 2000-era *Rune*.

### How it does it
Open Rune is forked from **SurrealEngine** and extends it with a complete *Rune Classic* compatibility layer. Instead of relying on Wine, x86 translation layers, or static binary recompilation, Open Rune loads **your own original Rune Classic game packages** (`.run` maps, compiled UnrealScript `.u` packages, class defaults, `SkelModel` 38-joint skeletal meshes and 612+ animation sequences, `.utx` textures, and `.uax` sounds) directly into a native 64-bit engine backed by:

- **Vulkan** (and **MoltenVK** over Metal on macOS) for modern per-pixel lighting, dynamic shadows, post-processing, and compute-driven water.
- **Jolt Physics** for articulated ragdolls, knockdowns, wall slams, impale pinning, and breakable props.
- **Crest 4.23.0** ocean spectrum and 2-axis FFT wave/foam simulation ported natively to Vulkan compute shaders.
- **Mbed TLS (DTLS)** and **HyperDHT** (Node.js 24 on desktop, embedded Bare Kit on Android) for encrypted, serverless cross-play and NAT traversal.
- **OpenAL Soft** with EFX room reverb, wall-obstruction muffling, and optional binaural HRTF.

### Why it exists
This started with a simple question: *could Rune Classic run natively on Android at 120 Hz while keeping everything that made the original game special?* From that prototype (`v0.1.0`), it grew into a cross-platform preservation and modernization effort designed to keep *Rune Classic* playable on modern 64-bit operating systems and handhelds, deepen its melee combat with optional physicality, and make hosting or joining a multiplayer match effortless without needing a central master server.

I led the project using ChatGPT and Claude for development, with a local Qwen worker assisting some investigations. AI-assisted work was validated through native builds, automated gameplay probes, repeatable input runs, benchmarks, and live device testing across Windows, macOS, Linux, and Android.

There are a great number of changes here, and it is impossible for one person to test every permutation across every platform, map, and setting. If you run into a bug, please [open an issue](https://github.com/Mokomis/open-rune/issues) and I will do my best to address it. Feature requests are also welcome if they make sense for the project.

---

## Start Playing

**You need your own copy of Rune.** Open Rune does not ship copyrighted game assets; first-run setup imports maps, scripts, models, textures, and sounds from your existing installation. Both **Rune Classic 1.10/1.11 (Steam)** and **Rune Gold 1.07 (GOG, including multi-language text and audio)** are supported. [Get Rune Classic on Steam](https://store.steampowered.com/app/210950/Rune_Classic/).

**Latest release: [Download from GitHub Releases](https://github.com/Mokomis/open-rune/releases/latest)**

| Platform | Download | First Launch |
| --- | --- | --- |
| **Windows x64** | [Latest Release (Client ZIP)](https://github.com/Mokomis/open-rune/releases/latest) | Extract the ZIP and run **Start Open Rune.cmd**. |
| **Linux x64 / Steam Deck** | [Latest Release (Client tar.gz)](https://github.com/Mokomis/open-rune/releases/latest) | Extract the archive and run `./open-rune.sh` (Ubuntu 22.04+ / glibc 2.35+, Vulkan, SDL2, OpenAL). |
| **Android ARM64** | [Latest Release (APK)](https://github.com/Mokomis/open-rune/releases/latest) | Install the APK, copy your Rune Classic or Rune Gold folder to device storage, and open **Open Rune**. |
| **macOS Apple Silicon (ARM64)** | [Releases / Build from Source](https://github.com/Mokomis/open-rune/releases) | Extract the ZIP, drag **Open Rune.app** to Applications, and right-click -> **Open** on first launch (ad-hoc signed). |
| **Apple TV / iPhone / iPad** | [Build from Source](Apple/README.md) (personal builds only) | Build with your own game files inside the app and install it with Xcode tools. Campaign only: multiplayer is not available on tvOS/iOS yet. |
| **Windows Dedicated Server** | [Latest Release (Server ZIP)](https://github.com/Mokomis/open-rune/releases/latest) | Extract and follow the included hosting README. |
| **Linux Dedicated Server** | [Latest Release (Server tar.gz)](https://github.com/Mokomis/open-rune/releases/latest) | Extract and run `./start-server.sh /path/to/Rune --public --mode dm --players 12 --bots 4`. |

1. Choose **Use an existing Rune installation** in the first-run setup wizard.
2. Select your complete *Rune Classic* folder.
3. Let the import finish, then start a **New campaign** or jump into **Multiplayer**.

### System Requirements

All platforms require your own *Rune Classic* game files (~1 GB storage; add ~5 to 22 GB if installing the optional WIP 2x/4x texture pack) and a **Vulkan 1.1+** capable GPU.

| Platform | Minimum | Recommended (Remastered + Crest Water) |
| --- | --- | --- |
| **Windows** | 64-bit Windows 10/11, x64 CPU, Vulkan 1.1+ GPU, 4 GB RAM | Modern quad-core x64 CPU, dedicated Vulkan 1.2+ GPU, 8 GB+ RAM |
| **macOS** | Apple Silicon (M1 or newer), macOS 13+, 8 GB unified memory | Apple Silicon M1 Pro / M2 or newer, macOS 14+ (MoltenVK, OpenAL, and HyperDHT are bundled) |
| **Linux / Steam Deck** | 64-bit x86_64, Ubuntu 22.04+ / glibc 2.35+ (or SteamOS), Vulkan 1.1+ GPU, SDL2, OpenAL, 4 GB RAM | Steam Deck (auto-detected profile) or modern x86_64 GPU with 8 GB+ RAM |
| **Android** | Android 9.0+ (API 28+, `arm64-v8a`), Vulkan 1.1+ GPU, 4 GB RAM | Snapdragon 8-series / flagship ARM64 device with Turnip or Adreno Vulkan driver, 6 GB+ RAM, 120 Hz display |
| **tvOS / iOS** | Apple TV 4K (2nd gen, A12) or iPhone/iPad with A12+, tvOS/iOS 17+, a game controller recommended | Apple TV 4K (3rd gen) or a recent iPhone/iPad; see [Apple/README.md](Apple/README.md) |
| **Dedicated Server** | 64-bit Windows or Linux (Ubuntu 22.04+), 2 CPU cores, 1 GB RAM, no GPU required | 2+ CPU cores, 2 GB RAM for 16-player bot/human matches |

---

## Complete Feature Breakdown

Everything added to Open Rune since the start of the project, ordered by what matters most to players.

### 1. Combat, Movement & Gameplay Overhaul

[![Laws of Battle single-player combat options menu](screenshots/laws-of-battle.jpg)](screenshots/laws-of-battle.jpg)

*The Laws of Battle checklist lets you toggle every combat and physicality rule independently for Single-Player Campaign and Multiplayer matches.*

#### All 16 Laws of Battle
Open Rune adds 16 optional gameplay rules (`Settings -> Gameplay -> Laws of Battle` for Campaign, and `Host game -> Match rules` for Multiplayer). Eligible campaign humanoids and multiplayer bots obey the active laws; bosses and scripted campaign actors retain movement safeguards.

| # | Law of Battle | How It Works |
| --- | --- | --- |
| 1 | **Kick & Leg Severing** | Press `F` / Right-stick click / Touch Kick for a fast close-range shove that breaks turtles (raised shields absorb most force). Catching an exposed kicking leg with a strong sword strike can sever it, leaving survivors hopping and bleeding. |
| 2 | **Shield Bash** | Double-tap Block with a shield for a quick shield swipe that triggers head recoil, a brief stun, and visual arc impact trails on a clean hit (countered by a raised shield). |
| 3 | **Dual Wield** | Press Use near a second compatible one-handed weapon to wield both; Attack alternates hands while shields remain stowed. Compatible Vikings and bots can also dual wield. |
| 4 | **Crossed-Weapon Block** | Hold Block while dual wielding for a lighter defensive guard than a shield (requires Dual Wield). |
| 5 | **Giant Leap** | Double-tap Jump in a direction to vault across arenas (Multiplayer only; shares a 4-second cooldown with Shield Rush). |
| 6 | **Shield Rush** | Hold Block and press Attack with a shield to stow your weapon, brace two-handed, and bull-rush forward with slipstream visuals. Can trigger physical knockdowns even in Legacy physics (shares a 4-second cooldown with Giant Leap). |
| 7 | **Two-Handed Aerial Slam** | Jump, tap Jump again mid-air, then Attack with a heavy two-handed weapon to flip upward and plunge-slam down hard. |
| 8 | **Corpse Pickup & Throw** | Press Use near an intact, finished corpse to lift it; Attack or Throw launches it as a physics projectile; Use drops it. Eligible humanoids can also throw corpses. |
| 9 | **Loose Prop Interaction** | Lift eligible stools, kegs, and buckets with Use, throw them with Attack/Throw, drop with Use, or shove them with Kick (Standard/Cinematic physics; scripted scenery stays protected). |
| 10 | **Physical Knockdowns** | Heavy blows send eligible living fighters into recoverable Jolt ragdolls; slamming into walls adds wall-impact damage and stun. |
| 11 | **Tactical Campaign Enemies** | Eligible campaign humanoids (Vikings, Goblins, Dwarves) run a ~10 Hz tactical AI with spacing, safe retreat, delayed reactions to visible swings (never reading hidden player input), finite blocking windows, flanking, simultaneous-attacker limits, kicks, shield bashes, and enabled special moves scaled by difficulty. |
| 12 | **Special Moves Without Rage** | Default On ("Normal combat"): Giant Leap and Shield Rush use their 4-second shared cooldown without requiring or draining Bloodlust. Toggle Off ("Bloodlust only") to restore the half-meter Bloodlust cost. |
| 13 | **Spider Monkeys (Wall Climbing)** | Jump toward a wall and press Use (`Ctrl` / Left-stick click / Use button) to grab and climb or traverse; Jump pushes off; Use or Crouch drops (Multiplayer default On, Campaign default Off). |
| 14 | **Weapon Finishers & Sword Impale Pinning** | Attack or throw a weapon at an exposed back, or punish a missed swing or shield-bash stun, for lethal finishers. One or two swords (including dual-wield chest impales) can pin and hold a defeated enemy until you press Attack again or step away. |
| 15 | **Dual-Sword Start** | Multiplayer only (default Off): every fighter spawns with twin Viking short swords ready to dual wield. |
| 16 | **Undead Roster** | Multiplayer only (default Off): every fighter spawns as an undead warrior with thick black ichor, suppressed breathing idle motion, extra undead idle gestures, and sunken white glowing eyes. |

[![Ragnar dual wielding a Viking short sword and Roman sword with WIP 4x textures](screenshots/ragnar-dual-swords-wip-4x.jpg)](screenshots/ragnar-dual-swords-wip-4x.jpg)

*Dual wielding a Viking short sword and Roman sword on DM-Thorstadt with optional WIP 4x character and scenery textures.*

#### Additional Combat, Physics, Camera & Character Systems
- **Timed Perfect Parry & Riposte (Single-Player, default On):** Raising your shield right before a melee strike lands staggers the attacker, fires a golden clash spark burst with a dynamic point-light flash, and opens a brief counter-riposte window.
- **Souls-Style Target Lock-On (default On):** Lock onto nearby enemies (acquire up to 900 units, break at 1100 units) via **Middle Mouse**, **L**, **Gamepad Left-Stick Click**, or **Android Move-stick double-tap** for smooth orbital camera tracking and crisp strafing.
- **Combat Impact Feel (`Off` / `Shake only` / `Full`):** Adds tactile melee hitstop and micro camera kick on confirmed hits and shield blocks (hitstop is automatically disabled in multiplayer).
- **Shield Taunt:** Custom in-memory 3-beat shield taunt animation (`OpenRune_ShieldTaunt`) injected cleanly without modifying original game files.
- **Three Jolt Physics Modes:** **Standard** (energetic articulated ragdolls, recoverable knockdowns, wall-slam damage, sword impale pinning, breakable props, and hazard authoring), **Cinematic** (softer forces), and **Legacy** (original Rune physics).
- **Character IK, Active Hit Reactions & Sub-Tick Animation Interpolation:** Uneven-ground foot placement IK, smoothed airborne jump IK, stair presentation smoothing, physical muscle hit recoil, close-camera occlusion fading, and smooth sub-tick skeletal joint blending (preserving original authored weapon-sweep timing).
- **36 Characters & 37 Skins:** Full 3D rotatable character and skin browser usable for both Multiplayer and new Campaigns (saves preserve their chosen character).
- **Practice Arena & Physics Playground:** Dedicated practice combat mode with instant restart, plus an isolated cinematic-physics playground.

[![3D Character and Skin browser showing playable Ragnar variants](screenshots/character-browser.jpg)](screenshots/character-browser.jpg)

*Browse and select from 36 playable characters and 37 skins for multiplayer and new campaigns.*

#### Audio & Haptic Feedback
- **OpenAL Soft Environmental Audio:** Dynamic room EFX reverb (density, diffusion, decay, high-frequency attenuation) and per-channel low-pass wall-obstruction muffling.
- **Binaural Headphone Spatial Audio (HRTF):** Optional OpenAL Soft HRTF for stereo headphones.
- **Optional Layered Remastered Sound Pack (WIP):** SHA-1 validated WAV replacement pack preserving exact frame counts, sample rates, and loop points while keeping original dialogue and music intact.
- **Bloodlust Audio Cleanup:** Replaces the repetitive original berserk audio loop with a subtle red head halo.
- **Event-Driven Haptics & Dual-Motor Rumble:** Priority-queued feedback across 7 combat events (`WeaponHit`, `ShieldBlock`, `Damage`, `Kick`, `Bash`, `Landing`, `Pickup`) with an intensity slider (0% to 100%), XInput dual-motor rumble on Windows, and Controller / Device / Automatic routing on Android.

---

### 2. Visual & Rendering Remaster

Open Rune's Vulkan renderer upgrades every layer of presentation while preserving *Rune Classic*'s Nordic mood and letting you compare against stock visuals at any time with the live **Compare original visuals** toggle.

| Original Visuals (Windows) | Remastered Visuals (Windows) |
| :---: | :---: |
| [![Original Rune Classic lighting and stone](screenshots/windows-original.jpg)](screenshots/windows-original.jpg) | [![Open Rune remastered per-pixel lighting, relief stone, and HDR torch bloom](screenshots/windows-remastered.jpg)](screenshots/windows-remastered.jpg) |

#### Lighting, Materials & Shadows
- **Remastered Per-Pixel Lighting:** Replaces legacy vertex-lit shading with per-pixel lighting across BSP world geometry, skeletal characters, and weapons.
- **Dynamic Shadow-Casting Lights (1 to 8 Nearby):** Configurable shadow budget (`One`, `Three` default, `Four`, `Six`, or `Eight` nearby lights; Steam Deck auto-profiles to 1).
- **Contact-Hardening Shadows (PCSS):** 4-tap rotated blocker search with early-out for soft penumbras that sharpen near contact.
- **8-Actor Dynamic Character Contact Shadows:** Analytic ground-contact shadows for up to 8 nearby living characters, grounding fighters even on ambient-only floors without wall bleed.
- **Physical GGX Material Lighting:** Roughness-aware GGX specular highlights, Schlick Fresnel, separable Smith geometry, and metallic armor response.
- **Baked Local Environment Probes:** Multi-threaded baked room color and broad specular reflections for static scenery, disk-cached for instant repeat loads.
- **Procedural Surface Relief & Parallax Depth (`Off` / `Low` / `Medium` / `High`):** Normal shading and up to 16-step parallax occlusion depth on stone and wood surfaces, plus optional pack-supplied normal and roughness **Material Maps**.
- **Dynamic Character Rim Lighting & Organic Torchlight Flicker:** Subtle view-angle rim highlights tinted by local illumination, paired with organic per-torch warm light flicker.
- **16x Anisotropic Texture Filtering & Optional WIP 2x/4x HD Texture Packs:** Built-in downloader (Windows and Android) with explicit size confirmation and background downloading for **542 approved remasters** covering **698 in-game textures**.

[![Torchlit remastered arena gameplay on Android at 118 FPS with bloom, shadows, relief stone, and touch HUD](screenshots/arena-gameplay.jpg)](screenshots/arena-gameplay.jpg)

*Live gameplay in DM-Hildir at 118 FPS with 4x MSAA, selective HDR torch bloom, dynamic shadow-casting torchlight, GGX armor speculars, rim lighting, relief-mapped stonework, and the redesigned Android touch HUD.*

#### Water Rendering & Crest 3D FFT Ocean Simulation
- **Four Water Modes:** `Original`, `Enhanced` (animated sheen, ripples, and underwater distortion), `Full scene (legacy)` (planar scene reflections), and **`Crest (experimental)`** (default).
- **Native Vulkan Crest 4.23.0 FFT Ocean:** Four Vulkan compute pipelines (`SpectrumInit`, `SpectrumUpdate`, `FFTX`, `FFTY`) plus a compute **CrestFoam** pass across 16 cascades (`128x128` float arrays with an 8-level mip chain).
- **Refraction, SSR, Swimming Ripples & Underwater Caustics:** Vertex wave displacement, depth-tested surface refraction, IGN-jittered **Screen-Space Reflections (`WATER_SSR`)**, smoothed swimming water ripples around the player, real **world-space animated underwater caustics** projected onto submerged BSP floors and riverbeds, and screen-space underwater distortion.

[![Crest 3D FFT ocean water on DM-Seaside](screenshots/seaside.jpg)](screenshots/seaside.jpg)

*Native Vulkan Crest 3D FFT ocean simulation with animated waves, foam, reflections, and underwater visibility on DM-Seaside.*

#### Weather, Atmosphere & Combat VFX
- **Dynamic Outdoor Weather (`Automatic` / `Always Off` / `Light Snow` / `Heavy Snow` / `Nordic Rain`):** Automated snowfall cycles (multiplayer host-synced with local client override) plus fast, slanted world-vertical **Nordic Rain** streaks. Smart 5-point BSP sky-column traces and live moving-brush roof culling keep precipitation strictly outdoors.
- **Outdoor Cold-Air Breath:** Subtle, natural frosty breath wisps emitted from living characters' mouths in cold outdoor areas (suppressed on undead).
- **Undead Sunken Glowing Eyes:** Narrow-cone bone-attached white eye pinpoints on undead enemies that naturally vanish behind the skull ridge in profile.
- **Ambient Cave Dust Motes & Footstep FX:** Floating dungeon dust motes and embers around the camera, footstep water splashes, sprint dust puffs, and heavy landing bursts.
- **Procedural 48 FPS Fire & Embers:** 64-frame procedural 3-tongue flames and rising embers replacing legacy fire sprites.
- **Smooth 60/120 FPS Animation (`Video -> Effects & weather -> Smooth animation`, default Enhanced):** Cubic Catmull-Rom skeletal interpolation, smoothstep 8-way locomotion cross-fades, subtle torso banking lean, separated dual-wield ready stance, and continuous 3D Catmull-Rom weapon ribbons (purely visual; toggleable back to `Original` at any time with zero gameplay or hitbox changes).
- **Dynamic Weapon Swing Trails:** Blade-tracked ribbons that render steel silver normally, icy cyan when Rune-Powered, and fiery red-orange during Bloodlust.
- **Weapon Clash Sparks & Dynamic Flash Lights:** Ballistic spark arcs paired with real temporary dynamic point-light flashes differentiated for flesh hits, steel/shield clashes, and golden Perfect Parries.
- **Enhanced Gore & Persistent Wet Blood:** Tumbling cosmetic fragments, wound shading, corpse settling, up to 256 persistent ledge-checked floor blood and black-ichor stains per map, and **wet specular sheen** on crimson blood decals.
- **Volumetric Height Fog & Depth-Faded Soft Particles:** Distance- and height-attenuated atmospheric mist (excluded from skyboxes) and smooth depth-faded translucent smoke/fire/mist particles.

[![Outdoor RagnarVillage Nordic twilight skybox and remastered runestones](screenshots/ragnar-village-twilight.jpg)](screenshots/ragnar-village-twilight.jpg)

*Seamless Nordic twilight skybox (with SkyZone far-depth SSAO preservation), remastered carved runestones, and falling snow in RagnarVillage at 120 FPS.*

#### Post-Processing, Anti-Aliasing & Upscaling
- **Chromatic-Selective HDR Bloom (`Original` / `Enhanced`):** Saturation-weighted soft-knee bloom that gives torches, lava, and runic weapons a warm glow without blowing out bright snow.
- **Cinematic Post-Processing:** ACES filmic tone mapping, sun-aligned 5-tap IGN-jittered **Screen-Space God Rays**, subtle vignette, and underwater caustic shimmer.
- **IGN-Rotated SSAO (`Off` / `Low` / `Medium` / `High`):** Resolution- and distance-scaled screen-space ambient occlusion with quality-tier tap scaling (4 / 8 / 16 taps), silhouette-halo rejection, and far-depth skybox exclusion so skybox corners stay completely clean.
- **Anti-Aliasing:** `Off` / `2x MSAA` / `4x MSAA` (default 4x MSAA).
- **Resolution Scaling, Upscaling & Clarity:** `Native (100%)` / `75%` / `50%` / `25%` internal render scaling (menus and HUD always stay native), **Tier 2 SGSR v2** temporal super-resolution on all platforms, **Hardware Scaling** on Android, optional **Hexagon NPU (QuickSRNet 2x)** plugin on Snapdragon 8 Elite Android devices, **AMD FidelityFX CAS / RCAS** adaptive sharpening, luminance-preserving **Shadow Lift**, automatic **Hor+ Widescreen Framing**, and a **70 to 120 degree** base FOV slider.

##### Upscaling Methods: Trade-Offs & Disadvantages

Open Rune offers four ways to scale the 3D scene (menus and HUD always render at native display resolution):

| Method | Platforms | Image Quality | Performance & Power | Latency | Trade-Offs & Disadvantages |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Native (100%)** | All | True native sharpness with zero reconstruction artifacts | Highest GPU cost and heat | 0 frames added | Heavy GPU load when paired with Crest FFT water, SSGI, volumetric fog, and 4x MSAA on handhelds or mobile GPUs. |
| **Hardware Scaling** *(original Android method)* | Android | Softest; display controller simply stretches the lower-res buffer | Lowest GPU cost and best battery life (zero shader work) | 0 frames added | Noticeably softer textures and shimmering/jagged edges on thin geometry (iron grates, chains, stairs) compared to temporal or neural upscaling. |
| **Snapdragon GSR (Spatial / SGSR v1)** *(original software method)* | Desktop, Steam Deck, macOS, Android | Single-frame edge-aware sharpening; cleaner than Hardware Scaling | Low GPU cost | 0 frames added | Only has a single low-res frame to work with, so distant thin geometry still shimmers in motion and fine detail cannot be recovered. |
| **Tier 2 SGSR v2 (Temporal)** *(recommended daily driver)* | All (Vulkan 1.1+) | Near-native 1080p detail from 50% scale; eliminates edge shimmer using 16-phase Halton jitter, full-res HDR history, per-actor motion vectors, Catmull-Rom bicubic sampling, depth disocclusion rejection, and full-res RCAS sharpening | Low GPU cost, lowest power/heat for near-native quality (holds 120 FPS on Snapdragon 8 Elite) | 0 frames added | Slight temporal softening during very fast camera whips; minor disocclusion artifacts possible behind fast-moving edges. |
| **Hexagon NPU (Plugin - QuickSRNet 2x)** *(optional Android plugin APK)* | Snapdragon 8 Elite (Hexagon v79 HTP) | Punchy neural micro-texture reconstruction on stone, wood, and armor with zero temporal ghosting | Offloads 2x upscaling to the Hexagon NPU via Direct QNN + Zero-Copy `AHardwareBuffer` (0 CPU copies, 0 ONNX Runtime; holds 120 FPS on Odin 3 Portal) | +1 to 2 frames (~8 to 16 ms at 120 FPS) for async GPU/NPU overlap | **Disadvantages:** (1) Adds 1 to 2 frames of async pipeline latency. (2) Powers up the Hexagon HTP/CDSP block alongside the GPU, so on GPU-light scenes it can draw slightly more power/heat than SGSR v2. (3) Spatial-only (no temporal history), so thin distant geometry can shimmer slightly more in motion than SGSR v2. (4) Requires installing the optional 5.84 MB `open-rune-npu-plugin.apk` (zero bloat in core APK) and an accessible `/dev/fastrpc-cdsp` (for example via O3PTools on Odin 3 Portal); automatically falls back to SGSR v2 if unavailable. |

---

### 3. Multiplayer, Tactical Bots & Dedicated Servers

[![Open Rune Multiplayer Hub](screenshots/multiplayer-hub.jpg)](screenshots/multiplayer-hub.jpg)

*Serverless public discovery, host-and-play, private invitations, and character customization directly from the Multiplayer hub.*

- **Authoritative C++20 Networking over DTLS:** Custom authoritative-host netcode encrypted with **Mbed TLS DTLS**, featuring 4 delivery lanes (reliable events, replaceable state, redundant input history, chunked transfers), local movement prediction, immediate attack/block anticipation, **adaptive interpolation**, late-join/reconnect recovery, slow-peer isolation, and ~33 ms (2-tick) late-block melee defense forgiveness.
- **Serverless Public Discovery (HyperDHT) & Private Invitations:** Built-in **Find games** browser and **Host game** flow powered by HyperDHT with Noise-authenticated host verification, NAT hole punching, and encrypted datagram relay, requiring **no central master server**. Private matches use shareable encrypted invitation files kept off the public list.
- **4 Modes, 45 Maps & 16-Player Cross-Play:** Play **Deathmatch**, **Team Deathmatch**, **Arena**, and **HeadBall** across all 44 compatible original maps plus the custom Open Rune map **`DM-JarlsHall`** (an octagonal three-level Viking great hall with a lever-triggered fire-trap pit, jump tarps, balcony sightlines, and hidden well tunnel), with full cross-play across macOS, Windows, Linux, Android, and dedicated servers.
- **Automatic Bot Bumping:** Connecting human players automatically replace a bot when joining a full match, and **Find games** counts bumpable bot slots as open for humans.
- **Overhauled Tactical Multiplayer Bots:** Authenticated non-cheating bot clients with 4 difficulty tiers, randomized characters, and Nordic names (`[BOT]`). Bots profile real weapon reach and swing timing, time closing-velocity swings, punish whiffs, sever exposed kicking legs, defend 1v1, pick wounded or third-party targets, throw weapons/corpses/props, climb walls (Spider Monkeys), ride lifts, avoid teammate collisions, and read HeadBall scoring openings.
- **Native Dedicated Servers & Match UX:** Headless Windows x64 and Linux x64 dedicated server packages, Android foreground host/bot services, persistent player names with team-colored overhead markers, in-match Add/Remove Bot controls, an optional **Network Diagnostics** overlay, and an in-world **Respawn** button on death.

---

### 4. Redesigned UI, Controls & Cross-Platform Native Support

[![Redesigned Settings screen with two-line category cards](screenshots/settings-categories.jpg)](screenshots/settings-categories.jpg)

*Redesigned Settings menu featuring two-line category cards, forged On/Off toggle pills, Left/Right keyboard/gamepad cycling, and universal auto-scrolling viewports.*

#### Unified Norse Knotwork Interface
- **19 Organized Settings Sections across 7 Categories:** Video (Display & performance, Camera & FOV, Lighting & shadows, Textures & surfaces, Effects & weather), Audio, Controls, Interface, Gameplay, Connection, and Support (Diagnostics, in-game GitHub Updates checker, About & licenses).
- **Consistent Cross-Platform Experience:** Unified braided-iron Norse knotwork styling across macOS, Windows, Linux, and Android, with animated main-menu flames, Title version badges, Android startup loading banner, multi-language selection (`.int`/`.det`/`.frt`/`.itt`/`.est` and localized audio), classic options (`Screen flashes`, `Classic death messages`, `Auto-pickup items`), solid opaque confirmation modals, quick/manual/checkpoint save slots, themed death recovery, and a first-run importer with an in-app **Change game files** option.

#### Controls & Input
- **Desktop Keyboard & Mouse:** `WASD` Move, lossless sub-pixel Mouse Look, `Space` Jump (double-tap Giant Leap / Aerial Slam), `LMB` Attack, `RMB` Block (timed Perfect Parry / double-tap Shield Bash / hold + Attack Shield Rush), `MMB` or `L` Target Lock-On, `Ctrl` Use / Wall Grab / Corpse & Prop Lift, `Q` Throw, `E` Rune Power, `F` Kick, `Esc` Menu. Full keyboard menu navigation (`Tab`, Arrows, `Enter`/`Space`, scroll wheel, `Ctrl+A`/`Ctrl+V`).
- **Gamepad (XInput / Android):** Left stick Move, Right stick Look, `A` Jump, `B` Crouch, `X`/`RT` Attack, `LT` Block, `Y` Throw, `LB` Rune Power, `L3` Use / Lock-On, `R3` Kick, `Start` Menu.

#### Customizable Android Touch Controls & Live HUD Editor
Open Rune on Android ships with full, in-game visual layout editors so every phone and tablet screen can be tailored to your hands:

[![Open Rune live Touch Layout Editor on Android](screenshots/touch-controls-editor.jpg)](screenshots/touch-controls-editor.jpg)

*Live Touch Layout Editor (`Settings -> Controls -> Touch controls -> Edit touch controls`): drag any control to reposition, pull corners to resize, tune per-control opacity, or cycle controls directly on-screen.*

- **12 Independently Customizable Touch Controls:** Open **Settings -> Controls -> Touch controls -> Edit touch controls** to drag, pull corners to resize (**50% to 200%**), and adjust opacity (**20% to 100%**) independently for every on-screen control: **Move stick**, **Camera stick**, **Look area**, **Attack**, **Block**, **Jump**, **Kick**, **Use**, **Throw**, **Crouch / Dive**, **Rune Power**, and **Menu**, with per-control or full-layout reset. Controls use responsive free-space anchors so your layout stays reachable across different aspect ratios and screen sizes.
- **Live HUD Layout Editor:** Open **Settings -> Interface -> Customize HUD layout** to reposition and scale (**50% to 200%**) all 8 HUD elements (**Health**, **Shield**, **Rune power**, **Bloodlust**, **Air**, **Messages**, **FPS**, and **Score / time**), switch meters between **Horizontal** and **Vertical** orientations, apply quick presets, or adjust layout with touch or a connected controller.
- **Smart Touch Gestures & Automatic Controller Switching:** Dual virtual sticks with double-tap right-stick center to jump, double-tap move-stick to toggle Target Lock-On, amber Bloodlust-move cues on combat buttons, and automatic hiding of all on-screen touch controls whenever a physical controller connects.

#### Native Platform Engineering
- **macOS Apple Silicon (ARM64):** Self-contained `.app` bundle with bundled MoltenVK, OpenAL, SurrealVideo, and Node.js HyperDHT runtime; native **CoreGraphics/CoreText HUD**; triple-buffered Metal VSync and overlapped frame submission.
- **Windows x64:** Native **GDI+ HUD**, XInput dual-motor rumble, Windowed/Fullscreen support, PowerShell texture-pack installer, and dedicated server bundle.
- **Linux x64 & Steam Deck:** Native **Cairo HUD**, Vulkan frame overlap, dedicated server bundle, and automatic **Steam Deck detection** (`SteamDeck=1` / `VANGOGH` / `Custom GPU 0932` in both Game Mode and Desktop Mode) with a tuned shadow profile.
- **Android ARM64:** Self-contained APK with embedded Bare Kit HyperDHT runtime, native **Android View HUD**, **Swappy** frame pacing, **60 / 90 / 120 / 144 / 165 / Custom Hz** display refresh selector, Hardware Scaling + Snapdragon GSR, device/controller vibration routing, and dedicated **ARM Mali / mobile tile-GPU optimizations** (persistent Vulkan pipeline cache, in-pass MSAA resolve, transient lazily-allocated MSAA attachments, Forward Pixel Kill opaque draws, fast 4-tap PCF mobile shadows, runtime BC1-BC3 to `ETC2_R8G8B8A8` texture transcoding, and a smart Mali first-run preset).

#### Built-In Crash & Bug Reporter
Open Rune includes a privacy-friendly, zero-telemetry crash and bug reporter across **macOS, Windows, Linux, and Android**:

[![Open Rune built-in Report a bug / crash screen](screenshots/crash-reporter.jpg)](screenshots/crash-reporter.jpg)

*Open `Settings -> About & support -> Report a bug / crash` at any time to submit a pre-filled GitHub issue or share a saved crash log.*

- **Automatic Local Capture:** If Open Rune encounters an unexpected native crash (SEH on Windows, POSIX signals on macOS/Linux/Android, uncaught C++ exceptions, or Android UI exceptions), it writes a local `last-crash.txt` containing your Open Rune version and build, platform, Vulkan GPU and driver, active map, native stack trace, and the last 48 engine log lines.
- **Nothing Is Sent Automatically:** On your next launch after a crash, a **Crash report ready** button appears on the Title screen. You can also open **Settings -> About & support -> Report a bug / crash** at any time to file a bug report or feature request.
- **One-Click Submission:** Choosing **Report on GitHub** opens a pre-filled GitHub issue with your environment and crash summary ready for you to review before submitting. On desktop, **Open crash log folder** jumps directly to `last-crash.txt`; on Android, the full log is automatically copied to your clipboard and can also be sent via **Share crash log**.

---

### 5. Forked Engine Architecture & Performance Optimizations

Beyond gameplay and visuals, Open Rune includes deep structural upgrades to the forked SurrealEngine core:

- **Complete Rune Classic Compatibility Layer:** Full `SkelModel` loader and compressed animation decoder (supporting Ragnar's 25 mesh variants, 38 joints, 612 sequences, and 15,594 frame-table entries), body/upper-body proxy animation groups, spring/accelerative joints, native Rune function bindings, blade-frame weapon sweeps, joint collision and shield blocking, `Polyobj` moving-brush encroachment and rider cleanup, ledge grabbing, swimming controls, and six upstream SurrealEngine stability/physics/lighting backports.
- **GPU & Vulkan Optimizations:** Persistent GPU static BSP shadow vertex buffer (single batched draw call per shadow light with zero per-frame vertex uploads), frustum-culled static-light shadow tile caching, parallel shadow visibility prep, early depth testing for opaque draws, desktop `VkPipelineCache` persistence, overlapped Vulkan frame submission, `CLAMP_TO_EDGE` BSP lightmaps/shadow masks, and SkyZone far-depth preservation.
- **CPU & Multi-Threading Optimizations:** L1-cached shadow and environment BSP lookups (2.4x faster render CPU and 23% faster actor ticking), parallel multi-threaded skeletal skinning with persistent `USkelModel` pose caching, cached per-surface relief light directions, `ULevel::Tick` dormant-actor and compaction fast paths, idle Jolt physics skipping, and 15 Hz stripped bot snapshots with sleeping multiplayer ragdolls for smooth 16-player bot hosting.
- **Load-Time Optimizations:** 4.75x faster multi-threaded desktop environment probe baking, plus disk-cached environment probes (~300x faster repeat map loads).

---

## Recent Releases

| Release | Highlights |
| --- | --- |
| **1.2.4 · build 51** | Hotfix for dead player/ragdoll lighting (probes open room air above floor-resting `Carcass` and `Pawn` bodies so they receive real torchlight instead of glowing unlit or turning pitch black) and `StaticBspSurfaceCache` fix (full-vertex FNV-1a hash and corrected `Macro`/`Detail` UV lanes eliminating dark wall patches). |
| **1.2.3 · build 50** | Pseudo-PBR metallic and roughness material response (expanded steel/chainmail/bronze/ice classification, per-texel metallic inference on armor, roughness-attenuated environment reflections), half-resolution depth-aware bilateral SSAO (~70% lower AO GPU cost), Static BSP World surface cache, morphological subpixel edge AA (SMAA), shadow-preserving ACES tone mapping for brighter indoor dungeons and halls, and `PF_Portal` water-zone detection enabling Crest 3D FFT water in `DM-JarlsHall`. |
| **1.2.2 · build 49** | Built-in cross-platform crash and bug reporter (SEH/POSIX/terminate + Android Java handler saving `last-crash.txt` with stack trace, GPU, map, and recent logs, plus Title-screen alert and `About & support -> Report a bug / crash` one-click pre-filled GitHub issue flow), plus smoother combat and movement animation interpolation (55 ms visual-only Hermite blending on zero-tween combat/movement transitions and Hermite smoothstep on negative-`AnimFrame` tweens without altering authored hit frames). |
| **1.2.1 · build 48** | Skybox SSAO seam and dot-artifact fix (SkyZone far-depth preservation, disabled skybox height fog and relief maps), fast slanted Nordic Rain streaks, balanced natural cold-air breath for Ragnar and NPCs, smoothed swimming water ripples, `CLAMP_TO_EDGE` BSP lightmaps/shadow masks, TAA default Off, Android HUD Score/Menu overlap fix, and verified Android `libruneclassic.so` packaging. |
| **1.2.0 · build 47** | Chromatic-selective HDR bloom, world-space animated underwater caustics, expanded 8-actor character contact shadows, Nordic Rain weather mode, and full Desktop and Android UI/Menu redesign with two-line category cards, forged On/Off toggle pills, auto-scrolling settings viewports, and Title version badges. |
| **1.1.0 · build 46** | Sun-aligned screen-space god rays, neighborhood-clamped TAA, wet specular sheen on blood decals, weapon clash spark bursts with dynamic point-light flashes, timed Perfect Parry and Riposte, Souls-style Target Lock-On, ambient cave dust motes, footstep water splashes and landing dust, and L1-cached BSP CPU optimization. |
| **1.0.9 · build 45** | ACES filmic tone mapping, IGN-jittered god rays, subtle vignette, underwater caustics, soft-knee bloom, contact-hardening shadows (PCSS), depth-faded soft particles, volumetric height fog, dynamic rim lighting, torchlight flicker, Crest water SSR, melee hitstop and screen shake, dynamic weapon trails, and parallel shadow prep and skinning. |
| **1.0.8 · build 44** | Persistent GPU static BSP shadow vertex buffer, cached per-surface relief light direction, and quality-scaled IGN-rotated SSAO with silhouette-halo rejection. |
| **1.0.6 · build 42** | Persistent `USkelModel` pose caching, frustum-culled shadow tile caching, `ULevel::Tick` dormant-actor fast paths, idle Jolt physics skipping, disk-cached environment probes (~300x faster repeat loads), and persistent desktop `VkPipelineCache`. |
| **1.0.5 · build 41** | 2.4x faster render CPU, 23% faster actor ticks, 4.75x faster multi-threaded probe baking, Steam Deck auto-detection, native Linux x64 client and dedicated server with Cairo HUD, and multiplayer bot-scaling fixes. |
| **1.0.3 · build 39** | Native macOS Apple Silicon client with CoreGraphics HUD and bundled MoltenVK/OpenAL/HyperDHT, unified Norse knotwork UI with animated flames, desktop Crest 3D FFT water, and triple-buffered Metal VSync. |

---

## Credits & Third-Party Foundations

*Rune* (2000), *Rune: Halls of Valhalla*, and *Rune Classic* were originally created by **Human Head Studios** (originally published by Gathering of Developers). Open Rune is an independent, fan-made open-source engine reimplementation that requires a legitimate copy of the original game files and would not exist without the artistry, world, and combat design Human Head Studios built.

Open Rune builds on **SurrealEngine** and integrates **Jolt Physics**, **Crest 4.23.0** (MIT), **Mbed TLS**, **HyperDHT** (Node.js / Bare Kit), **OpenAL Soft**, **SDL2**, **MoltenVK**, **Qualcomm Snapdragon GSR / SGSR v2**, **AMD FidelityFX CAS / RCAS**, **SurrealVideo**, **OpenMPT**, **AndroidX Games Frame Pacing (Swappy)**, and **Noto Sans**. The optional Android Hexagon NPU companion plugin (`org.runeclassic.port.npu`) uses **Qualcomm AI Engine Direct (QNN)** and **Qualcomm AI Hub QuickSRNet** (BSD-3-Clause), with Direct QNN C ABI and zero-copy `AHardwareBuffer` interop patterns adapted from **Winlator-NeuralScale** (`michaelisomer-cyber/Winlator-NeuralScale`, crediting `BananaNative`). Complete license notices and corresponding LGPL sources are included with every release. See [LICENSE.md](LICENSE.md) and [NOTICE.txt](NOTICE.txt) for details.
