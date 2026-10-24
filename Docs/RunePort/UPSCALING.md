# Native / Snapdragon GSR comparison and Android frame pacing

## Controls and behavior

The second top-right button switches live between Native and Upscaled 75%.
On this OPPO, Native renders 2520×1680; Upscaled renders 1890×1260 and uses
Snapdragon GSR v1 in the final presentation shader to reconstruct 2520×1680.
The lower scene resolution has 43.75% fewer pixels. Both retain 4× MSAA.
The first button independently switches Original / Enhanced bloom and color.
Both choices persist. Fresh installations default to Native and Original.

The overlay shows engine FPS, a 120 FPS target, and battery temperature. Engine
FPS is not a display measurement; battery temperature is not the device's surface
or GPU temperature. Actual presentation timing is independently collected with
`Tools/RuneValidation/android_present.py`. `android_thermal.py` records battery,
charging, brightness and thermal-service state without changing device settings.

The game's HUD still shares the scene resolution and is upscaled with the world.
Android controls remain at native resolution. A mode switch briefly reallocates
render targets and rebuilds scene pipelines; discard the transition/warmup from
measurements. No motion vectors, frame generation or temporal reconstruction are
used. Fine detail can differ from native; this is a spatial quality/performance
tradeoff, not a claim of identical pixels.

## Implementation

- Qualcomm's BSD-3-Clause GSR v1 shader is retained under `Thirdparty/sgsr`, with
  source revision and adaptations documented there. The filter runs after bloom,
  before existing color/gamma/output conversion, with sharpening reduced to 1.5
  and a clamp that preserves source bloom highlights above 1. It adds no extra
  image/pass. UV rotation remains in the presentation shader.
- AndroidX Games Frame Pacing **2.1.3** is fetched from official Google Maven with
  a pinned SHA-256 in `Android/FramePacing.cmake`; no binary/toolchain is committed.
  The APK includes Apache-2.0 and GSR license notices.
- Swappy requests the supported device extensions, tracks the presentation queue,
  receives SDL's native window, targets 8,333,333 ns, and uses mailbox presentation
  when available (FIFO fallback). Swappy, rather than a sleep cap, limits the
  production cadence. Explicit `--ei mailbox 0` selects FIFO for diagnosis.
  Automatic interval selection is disabled after initialization (the API only
  changes existing instances); automatic pipeline selection is on.
  Display/thermal policy still controls the achievable refresh rate. No clocks,
  thermal rules or global refresh settings are modified.
- Swappy's 2.1.3 internal semaphore pool triggered VUID 00067 on this driver's
  four-image swapchain. `androidframepacing.cpp` uses Swappy's supported function
  provider API to consume the library's semaphore in an ordered queue submission
  and pass WSI a separate semaphore per acquired image. Swappy's presentation-time
  `pNext` data is preserved. This costs one empty queue submission per presentation.
  Resources are destroyed after device-idle on swapchain replacement/teardown.
  Initial failing and final passing validation logs are retained separately.
  A FIFO + Swappy trial rendered about 116 FPS but displayed about 59 FPS;
  the same build with uncapped FIFO displayed 120 FPS. Paced mailbox subsequently
  displayed 119.993 FPS with an 8.334 ms p95 interval in a 20-second control.
  These are device observations, not a claim that FIFO is generally unsuitable.
- Desktop and standalone diagnostics retain their previous presentation behavior.
  APK pacing defaults on. Launch extra `--ei pacing 0` disables it for diagnostic
  comparisons; `--ez upscale true/false` selects quality. Avoid combining the old
  `fps` sleep-cap extra with pacing. The legacy `scale` extra remains diagnostic.

## Validation and measurements

The final native run displayed **119.870 FPS over 185.193 seconds** (22,200
unique presentation timestamps); median 8.3345 ms, p95 8.3350 ms. Hardware reported
120 Hz. Engine profiling over 1,200 frames measured 120.311 FPS and a 6.078 ms GPU
interval. Over the accompanying 180-second thermal log, battery temperature rose
from **38.0 to 39.5°C**, and the vendor PhoneTemp reading from **41 to 44°C**.
The device was unplugged throughout, brightness setting 4095, Enhanced effects on,
seed 1, DM-Hildir, same stationary starting view. These are prototype scene tests,
not a full-game or long-session performance guarantee.

The matching GSR run is collected after cooling back toward the same start.
Raw temperature and frame traces are retained; battery readings are coarse and
updated irregularly. The thermal service's cached CPU/battery fields can be stale,
so they are retained for diagnosis but are not used as current temperature claims.
Reported battery-current readings are not a calibrated power measurement.

## Sources

- https://github.com/SnapdragonGameStudios/snapdragon-gsr/tree/d926f074bcb9d714e179f1ce0fcb9ee2eeb5074e/sgsr/v1
- https://developer.android.com/games/sdk/frame-pacing/vulkan/add-functions
- https://developer.android.com/games/sdk/reference/frame-pacing/group/swappy-vk
- https://docs.vulkan.org/guide/latest/swapchain_semaphore_reuse.html
