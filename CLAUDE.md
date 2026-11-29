SHIELD TAUNT REVIEW CORRECTIONS November9: user found rear-face grip cavity, floating attachment, sword penetration and silent clangs in Mac demo. Corrected front orientation (authored boss is negative localZ), solved arm grips from idle calibration and drove complete independent equipment frames AFTER body blending. Anatomical bone lengths preserved; attachment positions intentionally animate. Blade broadside now parallel to shield front; native contact whole-mesh margin0.246units. SLOT_Interact replaces incorrect Ambient slot4, which UpdateAmbience stopped.268 frame grip tests, existing four-model/network/auto/team checks, Windows isolated link and Android native build pass. Mac2816x1762/requested4x contact image reviewed with closed front boss; real Core Audio backend reports each shield01 hit playing=1. Demo is closed; tablet/live Windows host unchanged. Evidence ShieldTaunt-20261109/grip-fix. No commits/pushes or paused water-sweep work.

SKELETAL AI SHIELD TAUNT November9: shared native implementation in RuneShieldTaunt.cpp/.h. AI-only (campaign enemies and authenticated MP bot profiles), equipped sword+intact shield, three timed spatial clangs, interpolated baked arm clip,20–30s cooldown and visible opponents240–800units. Human models and friendly teams excluded; no player binding, damage or immunity. Normal AI state/physics preserved, interruptible on hits/equipment/action changes. Appends transient model sequence613 on the tested common rig; originals unchanged. Matching rules39 hosts/clients required (wire25 unchanged). Windows isolated executable/Android native builds, four-model full tick/receiving replica/auto-team tests and native combat495 snapshots/8159ticks pass. Six pose captures visually reviewed at actual1024x768/requested4xAA, not a native FPS benchmark. Not installed; existing tablet/host unchanged. Evidence C:/OpenRune/outputs/shield-taunt-20261109 and ~/OpenRuneArtifacts/ShieldTaunt-20261109. Water map sweep remains paused; no commits/pushes.

Android deployment follow-up: user requested tablet update; dev22/build22 no-Blizzard APK installed with original certificate, installed hash cfd0b3470590e84d53b7a77587d81c80f37cf325f8fb82baaee33f5bf30e9258.15 protected save/config/preference hashes unchanged at install; title-screen launch visually verified. Windows host untouched. Evidence: NoBlizzard-20261109.

BLIZZARD REMOVAL November9: user requested removing Blizzard from use. Android and desktop Snowfall override now expose Automatic / Always Off / Always Light / Always Heavy only. Shared weather weights are40/35/25 for Clear/Light/Heavy; direct runtime/CLI overrides, old saved Blizzard choices and the old --snow-blizzard alias cap at Heavy. Settled Light/Heavy budgets and the weather seed/interval/fade/network format are unchanged. Tests cover1,000,000 schedule states plus legacy preferences and overrides. Evidence: C:/OpenRune/outputs/no-blizzard-20261109 and ~/OpenRuneArtifacts/NoBlizzard-20261109. No tablet installation or live-host restart implied. Water map sweep remains paused; unreviewed Mac-mirror water candidates have NOT been merged. No commits/pushes.

November9 undead idle follow-up: user explicitly requested removing chest breathing. Shared RuneBreath::IdlePose holds chest/spine tracks at the current idle stance for undead, retaining all other joint tracks, living characters, non-idle combat/movement, scripted/rope/swimming poses and corpses. Runs before tween/combat/IK/physics overlays in body/proxy/legacy samplers and character previews. Default-property preview objects are explicitly handled; no spawned menu pawns or original package edits. Guarded4-file merge complete; primary Windows/Mac/Android builds and Windows/Mac/ARM pose checks pass (3420 corrected tracks,1670922 preserved,702 animated idle samples).37 animated/rotating character previews pass;56 living image pairs unchanged,9 undead phase images changed and visually reviewed. Body/proxy, swapped model, corpse and tween checks pass; native combat495 snapshots/8159ticks unchanged. Android APKabc33942718ff52a6fd8fe9b31113bbddd63c4b87a83b679cb45c32d80b4043e installed with original key only after app/host verified stopped;15 protected hashes unchanged. Temporary ARM helpers removed. App left stopped, no new match or Android visual/FPS claim. See Docs/RunePort/OUTDOOR-BREATH.md and UndeadIdle-20261109 artifacts. No commits/pushes. Older authored-idle-unchanged note below is superseded.

November 9 physics labels/outdoor breath: Legacy0 / Cinematic1 / Standard2; Standard is former Chaos and the fresh/reset/client/host default. Existing numeric saved choices remain valid. Living Ragnar/NPCs/bots/remote models emit bounded cosmetic breath outdoors only, using Enhanced Fire & combat effects. Exact sky/roof/mover tests suppress indoor/underwater puffs. Zombie/DarkWarrior/Sark visuals and undead ancestry/flags excluded, including living-class model swaps. Authored idle chest motion remains unchanged; removing undead breathing motion is a separate animation change under discussion. Windows/Mac native breath probes check37 variants and31 outdoor/135 covered samples on3 maps, Windows covered preview emits0, outdoor on/off image change reviewed. Mac outdoor capture2816x1762/4AA reviewed; comparison resized, so no FPS comparison claim. Windows native combat495 snapshots/8159 ticks, Java menu/navigation/laws and physics checks pass. Combat fixture explicitly pins its original-contact baseline to Legacy; production remains Standard. Source merged with hash guards; primary Windows, Mac and Android builds pass. APK778f9d3174f4838f2e8027d04ab92962c6cea2e8718671443852780349568963 is installed with the original key; game/host were already stopped before installation, all15 protected file hashes unchanged. Main Windows and Android ARM breath probes pass37 variants and exposure samples. Android helper copies removed; no app launch, Android visual/FPS qualification or match restoration claimed. Tablet app left stopped; existing saved choices preserved. See Docs/RunePort/OUTDOOR-BREATH.md and PhysicsSettings-20261109 artifacts. No commits/pushes.

November 8 dev.14 carry-hand follow-up: overhead corpse/prop pose now uses palm-up, inward-facing hands and relaxed finger joints, with body support two units higher to prevent hand burial. Shared authority/bot/replica presentation; ordinary animations and shield rush unchanged. Mac single/network/team corpse regressions and four-angle native4x visual review pass. See Docs/RunePort/CORPSE-THROWING.md and CarryHands-20261108 evidence. Android bounded corpseHandProbe requires saveTest and frames. Protocol25/rules34 unchanged; no commits/pushes.

November 8 dev.13: corpse pickup/throw menu icon corrected to a figure lifting a body overhead on Android and Windows. Ordinary weapon Throw icon unchanged; native builds pass, tablet signed update installed. Evidence: ~/OpenRuneArtifacts/BattleLawsMenu-20261108/corpse-icon. No gameplay changes or commits/pushes.

November 8 Laws of Battle menu follow-up: dev.12 replaces Android/Windows pagination with a continuous scrolling icon checklist. Fixed footer, stable Android scroll/focus, desktop wheel/drag/PageUpDown and focus reveal. Existing touch glyphs are shared via Android/RuneControlIcons.java; swords point upward, aerial slam uses a hammer. Source/read-only laws and gameplay semantics are unchanged, protocol25/rules34. Windows isolated rendered checks and Android model/device review are recorded in Docs/RunePort/LAWS-OF-BATTLE.md and outputs/battle-laws-menu-20261108. Android installed with original key; Mac UI not redeployed. No commits/pushes authorized for this task.

WATER CROSS-PLATFORM FOLLOW-UP — dev.11/build11, protocol25/rules34 unchanged.
User-reported regular surface bands replaced with broad domain warping and varying
local band energy, using the existing two modulation oscillators. No new samples/pass.
New Enhanced water now defaults on Mac/Android as on Windows. Original/Legacy
choices preserved. Native4x rendered-pixel water and animated underwater refraction
checks pass on Mac2816x1762 and OPD2515 2520x1680. Refraction now6px at1080-high,
render-scale independent, edge-HUD preserved; user found the earlier1.4-source-pixel
effect too faint. Same existing presentation pass, no new depth read/scene render.
Initial coastal ABBA about58->81 Mac and89->111 Android engineFPS, bounded camera
profiles; wheel approximately neutral. Final sky-exposure correction additionally
rendered on Mac: cached BSP ray from water facet replaces visible-sky heuristic.
Wheel camera has actual overhead sky, so snow there is legitimate. Do not call
outdoors=0 from old view-dependent water log proof of an enclosed room. Point/nearby
snow diagnostic: directSky1,73exposed/317,covered0. No snowfall behavior change.
User flagged testing loops: stop comparative runs; finish deployment/preservation
and hand back. Evidence outsideGit: WaterCrossPlatform-20261108. No new all-map,
sustained FPS, public multiplayer or physical-controller qualification. Unity stays
archived. See Docs/RunePort/WATER-REBUILD.md. Historical notes below superseded.

CLIENT CONSOLIDATION November8 — dev.7/build7, protocol25/rules34.
Surreal is the only active engine/client. Android uses Unity-style circular touch
buttons and edge-anchored layout, with overlap-free right-side actions, Rune Power,
Menu top right, editable position/size/opacity, controller hiding and camera-centre
jump. One-time layout-v2 migration retains the old layout under touchLayout.previous.*.
Runtime multiplayer feature settings now retain material lighting/environment bits;
RuneBash pose/impact handles probes without a live level. Both isolated Unity fixes
are integrated; Unity-only rendering/bridge paths and rejected skinning worker are NOT.
Windows/Mac/Android rebuilt; Mac installed app and signed original-key tablet updated.
Windows15 network tests, physics, discovery5 and production texture17 checks pass;
Mac/Windows package/model and native combat/playback pass. Java touch layout migration,
persistence/bounds/non-overlap and real Android View multi-touch/centre-jump checks pass.
Tablet UI reviewed on live Thorstadt2520x1680/4xAA. Normal saves and game INIs byte-identical;
only requested touch-layout preferences change, normal graphics settings preserved.
No new all-map, public network or sustained FPS qualification. New water remains
Windows-default only pending other-platform visual/performance qualification.
Unity source/builds/results and APKs archived at C:/OpenRune/archive/unity-20261108;
Mac evidence archive SHA/CRC verified before removing3.85GB redundant local files.
Unity Android test packages and prototype game shortcuts removed; production app kept.
See Docs/RunePort/CLIENT-SYNC-20261108.md and TOUCH-CONTROLS.md. Deployment/rollback/hash
records are outsideGit in Consolidation-20261108. Both repositories stay PRIVATE,
unreleased; no upstream contribution, game assets, private keys or generated artwork
are published. Historical milestone notes below are superseded by this checkpoint.

WATER REBUILD November8 — Windows Vulkan candidate built and GPU-tested.
Video/Enhancements water1 now selects original custom Enhanced water on Windows;
water0 Original and water2 Legacy reflections retained. --water-model=0 restores
former approximate surface for comparisons; non-Windows defaults remain old.
Four ripple bands, derivative fade, cached vertex depth, authored sky reflection,
one nearby-light glints, preserved opaque BSP water. Gentle camera-water-zone
shimmer in existing final presentation; no extra scene/reflection pass. No Crest
code/assets or Unity dependency. Unity migration only discussed, not started.
Final3840x2160/actual4AA coastal oldapprox GPUscene1.221ms vs0.923/0.906ms new;
frame9.395ms vs9.111/9.103ms, about25% GPUscene /3% total frame reduction.
Wheel remains CPU-bound ~77ms even original/wateroff, GPU~1.53ms. Do NOT claim
120FPS there. New path avoids legacy planar ~121ms traversal penalty.
Final v5 rendered/readback tests pass animation, depth, transparent/opaque water,
zero extra scene passes, underwater centre changes with0 edge changes; existing
Vulkan resolve/depth/alpha/hit outputs pass. No validation-layer run. Coast and
wheel screenshots reviewed; indoor energy/transparency adjusted after overly
dark prototype. Indoor water still subdued; appearance needs user review.
No true local-scene reflection, screen-depth refraction, displaced waves or
waterfall rebuild. Final-image distortion can affect custom centre-position HUD.
Windows app rebuilt; Mac/Android NOT rebuilt/deployed for this feature, tablet
untouched. Public host remains stopped; bounded test children exited. No commits
or pushes. Normal assets/saves/settings and concurrent source preserved.
Docs/RunePort/WATER-REBUILD.md, evidence C:/OpenRune/outputs/water-rebuild-20261108
(v5 latest), Mac ~/OpenRuneArtifacts/WaterRebuild-20261108.

CHAOS CANVAS FIX November8 — newer than deathmatch-sweep hold below.
ChAoS world was NOT permanently absent: initial black captures caught the
startup fade. Rune canvas style5/AlphaScale were ignored in native image-tile
calls, and all three tile backends forced alpha1. Shared DrawTile/Clipped now
map Rune style5 to marked premultiplied alpha; Vulkan/D3D11/OpenGL honor opacity
only for that marker, preserving normal/legacy DrawColor-alpha behavior.
No assets/scripts/fade timing, brightness, lighting, resolution or AA changed.
Mac native-scene2816x1762/four-sample timelines show gradual reveal. After fade,
ChAoS and Alfheim central world crops pixel-identical to original; HUD tiles
now honor scripted fades. All10 ChAoS post-startup views rendered/reviewed.
Mac/Windows apps build; Windows GL/D3D compile, runtime GPU proof is Mac Vulkan.
Temporary isolation bypasses removed. No tablet build/install or public host,
commit/push. See Docs/RunePort/CANVAS-ALPHA.md and evidence at
~/OpenRuneArtifacts/ChaosRendering-20261108. Prior black-world hold is resolved;
other overnight rendering/performance limitations remain.

DEATHMATCH SWEEP November8 — latest performance work, Windows and Mac built/tested; NO tablet update.
25 DM maps covered, excluding Hildir/Skorir: 250 Mac fixed-native scene profiles
(2816x1762, four samples; presentation sometimes2048x1488, not display-FPS proof),
ten-bot 40s private Windows loads per map. Stock RunePlayer DetermineLookFocus
now rejects self/owned/non-look-focus actors BEFORE visibility traces. Original
script scoring/order retained; exact caller/query/package guard and opt-out
--rune-look-focus-filter=0. --rune-look-focus-verify compares original ordered
candidates; all25 maps pass, at least377000 checks. Follow-up steady host CPU
means: LostCrypt13.07->6.15ms, Team_ships8.46->5.60ms, Ingles4.59->3.97ms.
Autonomous fights vary; not identical input replays or client-FPS promises.
Mac dual native combat with30ms each-way latency/jitter/loss passes; three
paired native4AA captures pixel-identical. Per-actor temporary profiling removed;
optional server stage diagnostics retained. Three GPU shader/blend prototypes
rejected for no repeatable gain; no quality/resolution/shadow-distance reduction.
Main GPU scene pass still expensive in several maps. ChAoS loads/tests but world
is black with stock/enhanced settings and fixed/normal cameras: visual HOLD,
not a qualified playable map. Bothvar/MadKing sample views near walls/rocks,
supplemental normal-camera shots reviewed. No every-room/full-match certification.
Public Windows match remains STOPPED; private children exited. No commits/pushes,
retail assets/saves/settings unchanged. Tablet remainsdev5; prior dev6/rules34
leap/stairs/rush work remains undelivered there. Mac mirror has isolated native
render-extent diagnostic flags; these did NOT go into Windows primary.
Docs/RunePort/DEATHMATCH-PERFORMANCE.md and evidence at
~/OpenRuneArtifacts/DeathmatchSweep-20261108, Windows outputs counterpart.

LAWS OF BATTLE BUILT November7 — newest state, NOT DEPLOYED.
Release0.1.0-dev.4/build4, gameplay compatibility33, wire/ALPN25 unchanged.
Windows/Android themed menus: separate persistent campaign and hosted-match
checklists with descriptions/activation actions, three pages, new-campaign gate,
Settings -> Gameplay access at any time, Host setup/Match rules entry, and current
host rules read-only online. Campaign/host choices never overwrite one another.
Giant leap remains unconditionally forbidden for everyone in RuneSinglePlayer.
Crossed guard depends on dual wield; tactical campaign AI is marked campaign-only
in hosting. Physics intensity is separate; safe props remain limited to stools,
dwarf stools, kegs, buckets. No scenery-interaction expansion is claimed.

RuneBattleLaws.h centralizes12 bits, dependency normalization and shared descriptions.
Player/NPC eligibility, bot decision paths and authoritative execution are gated,
including deferred kick/bash hits, extra-weapon pickup, guard, special readiness,
slam, corpse/prop interaction and living knockdown. Campaign live disable safely
drops held bodies/props; launched objects finish. Shared Mac runtime is tested;
this did NOT port the Windows themed menu framework to the Mac.
Invitation5 carries laws; Java/Node/native validate masks. SHA256 gameplay content
contract additionally binds effective laws, also during map travel. Tampered laws
are rejected; public credential renewal cannot alter rules. Dedicated server
supports --rune-battle-laws=MASK and named --rune-law-KEY=0/1 overrides. Matching
updated client/host builds required. See Docs/RunePort/LAWS-OF-BATTLE.md.

Windows/Mac native combat495snapshots8163ticks, campaign no-leap/AI rush, and NPC
tactics pass. New valid-roster four-mode bot checks prohibit unchecked actions and
confirm ordinary DM weapon attacks remain. Actual localhost host with all-off laws
and named kick override accepts matching clients and rejects tampered rules.
Windows UI paging/new-campaign/host/campaign re-entry/persistence checks pass; native
capture visually reviewed, dark description panels added for readability. Android
4096 preference-mask/migration/host-isolation tests, old settings/navigation and
157 supported map-model/invitation1-5 checks pass; discovery5 tests pass. Mac valid
corpse pickup-off/safe-drop/re-enable fixture passes, as does16365-check physics
fixture. Late-block watermark/bounds/stall/overflow test passes. These are bounded
fixtures, not all-map/live tablet testing or a new GPU performance qualification.
The physics runner first omitted --rune-probe and opened an isolated normal game;
only that diagnostic process was stopped and the corrected headless test passes.
Windows diagnostic command-file lock required bounded retry in the test runner;
product navigation/persistence tests then pass. Failed attempts are retained.

All3 builds pass. Original-key signed APK ready, NOT INSTALLED:
~/OpenRuneArtifacts/LawsOfBattle-20261107/laws-of-battle.apk
SHAb709f018fe9c1591ac5d739f5e48f42aea174cfb58f1d66b65edb59c3527853c.
Installed Mac app NOT replaced. Windows primary binary rebuilt; all temporary
localhost test processes exited. No user match started; no commits/push/publication.
Evidence/receipt at LawsOfBattle-20261107 and C:/OpenRune/outputs/laws-of-battle-20261107.
Normal saves/settings and original retail assets preserved.

AI SPECIALS + QUICKER KICKS BUILT November7 — newest state, NOT DEPLOYED.
User confirmed NO giant leap for anyone in single-player campaign (Ragnar/enemies).
Shared RuneBloodlust readiness/direct activation/gesture gates enforce this for
RuneSinglePlayer; jump/climbing and separate two-hand slam are unchanged. Campaign
shield rush remains enabled without rage; real automatic enemy decision test starts
rush before earning rage, confirms no leap. Multiplayer bots use leap at longer gaps
and rush at shorter gaps/observed guard; shield equipment no longer precludes leap.
Full travel/landing checks and ally corridor guards apply; pending leap cancels if
observed enemy disappears/dies. Mode-aware planner checks pass DM/TDM/Arena/HeadBall
on shared native fixture; not new online matches/all-map coverage.

User approved fewer bot kicks + faster animation, explicitly both players/bots.
Shared RuneKick::PrepareAnimation retimes active neutral_kick body/proxy to authored
first UseNotify near.375s with.08s blend, without disabling notifies or altering hit
count, damage/knockback/range/shield protection/manual cooldown. Actual Ragnar391ms
(previous578), full move731ms(previous1088), autonomous DarkViking375ms. MP and NPC
AI get5-7s opportunities with40% choice, useful close-range context and ordinary
attack fallback. NPC roll occurs after pure policy chooses valid kick; earlier roll
in observation consumed chance before reaction gates and was corrected in testing.
Same stationary45-unit60s seed717 planner sample:19kicks/53attacks ->4/68, actions not
executed in sample; not real-match rates. Ordinary NPC runtime check verifies actual
kick impact/timing. Tests use reproducible repeated separated crowding opportunities
because occasional kicks must not be required within2.5s of every approach.

Windows+Mac native multiplayer495snapshots8163ticks pass; all four planner modes,
zero/full rage, ally lanes, actual rush ragdoll/recovery, faster kick, baseline combat.
Campaign BLOOD_RUNTIME_OK + CAMPAIGN_PLAYER_NO_GIANT_LEAP_OK +
CAMPAIGN_AI_NORMAL_RUSH_NO_LEAP_OK pass. DarkViking TACTICS_RUNTIME_OK and NPC contact
375ms pass. Late-block watermark/bounds/stall/overflow tests pass;33ms window intact.
All three builds pass. Version0.1.0-dev.3/build3, gameplay revision32(shared kick
retiming), wire25 unchanged. Matching client/host update required.
Signed original-certificate APK ready: ~/OpenRuneArtifacts/AISpecials-20261107/ai-and-kicks.apk
SHA02c1fd70b2c6efcdb522821b095466e5099f2894885cd36171404a44e1e2e951.
NOT installed on tablet; installed Mac app NOT replaced. Windows primary executable
rebuilt, no host/match started. Evidence/receipt under AISpecials-20261107 and
C:/OpenRune/outputs/ai-specials-20261107. Docs KICK/BLOODLUST-MOVES/UPDATES updated.
No commits/pushes/publication; original assets and normal saves/settings preserved.

NORMAL-COMBAT MOVES + SHIELD-RUSH RAGDOLL BUILT November7 — newest state, NOT DEPLOYED.
User requested giant leap and shield rush available by default without rage, then
all impacted players/bots knocked backwards into ragdoll/knockdown. Shared runtime,
Windows/Android settings, new host configs, Android service fallback and headless
server now default normal moves ON. Host args always serialize explicit=1/=0;
bare enable flag remains accepted. Master option renamed Giant leap & shield rush;
availability defaults Normal combat, legacy Bloodlust only remains selectable.
Windows/Android one-time normalMovesDefaultV2 preference migration adopts new default
then preserves later opt-outs. Other prefs/saves untouched. Normal mode never spends
meter even while rage active; existing4s cooldown, shield and gesture gates remain.

Rush commits ShieldRushKnockdown on eligible living opponents, including a blocking
shield holder (reduced damage and stopping charge retained). Boss/scripted/heavy and
friendly-fire protections remain. Forced combat-only physics also works in Original
without enabling ambient corpses/props; idle clock advances so grace timers don't
freeze. Existing recoil retained if no physics body can be created. Host sends
existing physical snapshots; no local speculative knockdowns or wire format changes.
Gameplay revision31(previous30), network25 unchanged; release0.1.0-dev.2/build2.
Coordinated host/client update required. No running host/match restarted.

Windows+Mac native tests pass448snapshots6590ticks including actual bot gestures,
normal moves with empty/active rage(no move cost), legacy opt-out, actual backwards
ragdolls in Original/Cinematic/Chaos, physical wire roundtrip/client presentation,
recovery and shield-block knockdown. Windows SP BLOOD_RUNTIME_OK including enemy
rush/wall/save tests. Diagnostic stationary target fixed to suppress its own AI
jump/slam during wind-up, not a production AI change. Legacy meter tests explicitly
select rage-only mode; normal-mode checks sample meter immediately around action,
allowing the original independent rage decay. Script damage scales3 to4 and15 to22;
shield test compares real reduced damage instead of assuming raw parameter3.

All three builds pass. Original-certificate Android APK ready, NOT installed:
~/OpenRuneArtifacts/NormalCombatMoves-20261107/normal-moves-and-rush.apk
SHA18f4209c9530efb93372c9502381304d8b4c2669ee3a8ac495a19a6fd36af79c.
Mac installed ~/Applications/Open Rune.app NOT replaced. Windows primary executable
rebuilt; no match launched. Evidence/receipt and matching Windows outputs under
NormalCombatMoves-20261107 / C:/OpenRune/outputs/normal-combat-moves-20261107.
Docs BLOODLUST-MOVES.md and UPDATES.md updated. No commits/pushes/publication.

UPDATE CHECKER BUILT November 7 — notification/download-page stage only, not deployed.
Windows native, Mac native and Android builds pass. Shared OpenRuneVersion.h owns
0.1.0-dev.1/build1, repository Mokomis/open-rune and existing gameplay revision30;
network protocol25 is unchanged. Android packaging generates Java identity and APK
version fields from native headers. Windows/Android Updates sections and update
available buttons; desktop launcher Updates tab plus --updates standalone window
(Mac normal setup/game route still bypasses legacy launcher; see docs). Stable-only
background checks, startup-check toggle, SemVer precedence, time/size bounds,
release-note preview, allowlisted external GitHub release links. No updater installs.
Repo verified still PRIVATE; real unauthenticated Windows/Mac checks correctly
report no public stable release. No embedded credentials or publication changes.
Native policy39 checks each Windows/Mac, Android host version25 checks, release
staging3 tests, existing network contract1495 and replication293674 pass. Native
match contract now references shared rules constant with identical value30; existing
protocol/ALPN and authenticated rule/content gates retained, no wire changes.
Tools/RuneRelease/prepare_release.py stages matching-tag compatibility/hash manifests
without publishing. Docs/RunePort/UPDATES.md explains coordinated client/server releases.
Signed original-certificate APK SHA2467b931732f62e632561793052667976bb6d55c3d3132ede5efd3d12fdbe4fd
is ready at ~/OpenRuneArtifacts/UpdateChecker-20261107/update-checker.apk; NOT installed.
Mac installed app also NOT replaced. Windows primary build executable is rebuilt;
no match started. Mac --updates window visually checked after desktop permission recheck: text and
buttons fit. Codex Computer Use Accessibility is already enabled; screenshots work.
A duplicate same-path test instance caused later selection timeouts; only that stale
setup instance was closed. Current Updates window remains available, no game loaded. Evidence/receipt/build
logs under UpdateChecker-20261107. No commits/pushes or game/save/config changes.

COMBAT PLAYBACK DEPLOYED November7 — newest state; supersedes previous live-match notes.
User approved the Mac result, stopped further tests, requested update and explicitly shut down the match. Windows main executable, installed ~/Applications/Open Rune.app and Android are updated. Signed Android APK SHA28b594de70ac7acbca1f51b17c7eb0cdad0faf0a6333a2b65d1cd9f058d41cd8;9 saved-game/settings files byte-identical across install. Android normal launcher opened; no private match joined. Mac app binary/PK3 copied and signed, not launched. Windows match1794105273 and all10 bots stopped; both scheduled tasks Ready. Do not restart without instruction. No gameplay tests after stop request, only compilation/packaging/install verification.
Fix: independent bounded playback clock for confirmed nonlooping pawn animation removes packet-arrival pause/catch-up; same-clip tween restart captures displayed source. No protocol,input,damage,windup or33ms block-window changes. Mac actual-skeleton cadence120Hz22holds→0; first-frame local attack/shield/cross-guard response8ms passes. Twelve melee-window cases pass. Matched native2816x1762/4xAA encrypted two-client50ms-each-way jitter/loss runs pass; sampled remote holds29→0, RMS rate error1.11836→.187819. Not an FPS gain.
Unrelated Mac articulated-shadow prototype preserved in CombatInterpolation-20261107/preserved-shadow-prototype; affected renderer/Engine files restored from primary before release build. No unqualified contact-shadow prototype shipped. Scenery/character-shadow visibility work and exact courtyard FPS cost remain OPEN. Details Docs/RunePort/COMBAT-INTERPOLATION.md and ~/OpenRuneArtifacts/CombatInterpolation-20261107/deployment. No commits/pushes. Current user is asking for researched Rust-migration feasibility; no Rust implementation authorized.

CHARACTER SHADOW DEPTH + BOT RECOVERY complete November7. User reported no bots
and missing Ragnar/bot shadows. All ten external bot clients had exited on bot world
timeout; host remained alive. Restored slots7..16 using tested BashProbe executable
without restarting host/score. Companion task OpenRunePrivateBotRecovery20261107 owns
recovery for current session; metadata includes bot_recovery_monitor/bot_slots. Future
launcher source now retains child process handles and respawns exited bots. Status
script checks actual live process identity and fresh latest-launch joins, not stale
historical join markers. Final status: hostlive,10botslive,10latestjoined,10recentlogs.
Shared shield-bash air/head recoil covers eligible SP and MP bots (no human-only path).

Found actual shadow projection error: Math/mat.cpp frustum depth term omitted z_near.
Main camera near1 unaffected; shadow near2 clipped at~half intended far distance.
Single-line correction restores proper depth. New independent analytic192-check
regression fails before/passes after; Mac+Windows Thorstadt culling672views825casters,
missing0. Same-view Mac and Android GPU trace: actors0/pawnvisible0 before -> actors6/
pawnvisible1 after. Native2816x1762/4xMac and2520x1680/4xAndroid captures reviewed;
Android300frame bounded check passes. No added lights/resolution or FPS-gain claim.
User approved install/rejoin. Original-key APK installed, normal hardware50%/4xAA
restored. CLIENT_JOINED owned8454 actors72 in same Chaos2 Thorstadt session1794097174; server/bots/score kept
running. No input after rejoin. Windows shadow/native probe exe tested; live headless
host need not restart for client rendering fix. Mac mirror tested; installed Mac app
not replaced. Exact evidence/APK/logs/scripts: ~/OpenRuneArtifacts/BotRecovery-20261107.
Docs SHADOW-CULLING updated. Temporary Mac-only diagnostics removed before finalbuild.
No commits/pushes. Preserve current user play and private invitations/signing keys.

SHIELD BASH update INSTALLED November7: pale shield-anchored air ribbons (max32 small
quads) during actual authored bash; confirmed unblocked hits add fast~30degree head
recoil, smooth .34s return, preserve bone position/scale. Existing~.35s stun, damage,
windup, 4s cooldown, late-block window and boss/immunity protections unchanged. Client
life-checked outcomes trigger cosmetic recoil even when a recent snapshot superseded
health; duplicate/stale outcomes do not restart it. No wire changes. Master combat
visual-effects setting controls air; no new lights/passes/physics queries.
Mac native430snapshots4093ticks + network480ticks432worlds pass; confirmed/duplicate
head-recoil tests pass. SP blocked/unblocked rendered actual2816x1762 requested4xAA,
captures visually reviewed. Full two-window Mac bash fixture with50ms each-way
latency,jitter/loss passes. Windows native+network probes pass via alternate executable,
live host not replaced/stopped. Android native build and original-key signing/notices
pass: ~/OpenRuneArtifacts/ShieldBash-20261107/shield-bash.apk (SHA ee77f3d25605a02e91a750a5a420322c29bcce8c9eb3b4f091766fe5725fbe66).
User approved restart/install. Original-key APK installed in place; tablet rejoined
current DM-Thorstadt host (session1794097174) with OPEN_RUNE_CLIENT_JOINED owned6198
actors47, Chaos2, hardware50%/4xAA. Touch controls visible. Host/bots/score kept
running unchanged. No automated combat input after rejoin; user has control. Android
launch/rejoin verified, not a new device combat/performance qualification. Evidence/patch/source hashes in ShieldBash-20261107; docs updated
Docs/RunePort/SHIELD-BASH.md. Windows primary source updated guarded; Mac mirror
built/tested but installed Mac app unchanged. No commits/pushes.

RUMBLE HELPER GHOST CONTROLLER fixed November7 (outside game source). Android kept
Razer Kishi V3 Pro(rumble) after unplug because Ember rumblebridged retained its uinput
while ANY typec partner existed, including laptop USB. Installed source-built ARM64 fix
with bounded5s grace, independent of generic port state; initial-grab failure cleans new
uinput too. Settings/token/boot supervisor unchanged, recovery binary retained. Real
kernel uinput lifecycle regression passes; no real Kishi/physical rumble retest yet.
Live game not restarted, controls visible. Separate clean Ember source checkout:
~/Developer/Ember-RumbleFix-20261107, evidence ~/OpenRuneArtifacts/RumbleHelper-20261107.
No commits/push. Manager APK not updated; full assemble/lint blocked by missing SDK
packages on Windows. Avoid old manager's Update action overwriting this daemon until
its packaged source includes the fix. No game input-detection workaround was added.

CHAOS CORPSE CRASH follow-up COMPLETE November 7: user priority "fix the error first".
Original Windows host ended on nonfinite velocity PlayerCarcass23 during world capture.
RunePhysics now validates each post-step body transform before contact dispatch, retains
last-valid articulated poses, restores the whole group with zero motion/contact-cache and
joint warm-start reset, and retires only if recovery is impossible. Snapshot capture can
repair invalid authoritative corpse velocity through its actual rigid owner; other bad
pawn/position data remains rejected. No wire changes or normal Chaos tuning changes.
Exact spontaneous numerical cause not reproduced. Deterministic injection validates
actor velocity, child rotation/position, continued simulation, negative controls;81 checks.
Mac rigid/lift/impact,37-case roster, corpse pile/retirement, interaction19 and death78
regressions pass. Windows rigid and recovery pass. Android2400-frame repeated Chaos
fixture:1658 render samples, actual2520x1680/4xAA;480 profiling samples111.65FPS in this
bounded fixture only. Screenshot visually reviewed. Saves/preferences unchanged;
Android touch dispatch still passes. Original-key signed recovery APK installed; Windows
host updated. Mac mirror build tested; installed Mac application not replaced.
Current live session supersedes all older session/invitation notes below:
C:/OpenRune/outputs/private-botmatch-20261107-1794097174, DM-Thorstadt,10 respawning bots,
time_limit0,frag_limit0,Chaos2. PID/state in current-private-botmatch.json. Tablet verified
OPEN_RUNE_CLIENT_JOINED owned1056 actors88 using app-private chaos-recovery.rune-invite.
No automated input remains; user controls match. Host live checks found no new capture
faults. Recovery evidence/APK/test logs: ~/OpenRuneArtifacts/ChaosStability-20261107.
New native changes: RunePhysics.cpp/.h, Physics/RunePhysicsWorld.cpp/.h, RuneNetwork.cpp,
Tools/RuneValidation/cinematic_world.cpp. RuneBotProbe.cpp restored after rejected soak
fixture (incomplete replica fixture, not a production failure). Failed/stale-binary logs
are explicitly rejected, not passing evidence. Current build preserves touch icon/Jump
shortcut, crouch/dive and scenery-shadow fixes below. No commits/pushes.

TOUCH ICON / CAMERA SHORTCUT follow-up COMPLETE November 7: Android-only source
RuneTouchView, RuneTouchProbe, RuneMenuSections. New kick figure and hand/axe throw;
common inset icon scaling, interior outline clip, caption width fit; Rune Power2lines.
All action-button atlases50/100/200% rendered by actual Android Canvas and visually
reviewed: all fit. Camera-center double tap emits one80ms shared Space jump pulse.
Rejects drag/off-center/long/slow/cancel/multifinger, preserves left movement and
separately held Jump; hide/edit release clears callbacks/history. Android dispatch
regression passes these cases plus existing touch controls. Tests use isolated Sink,
not live-match input. Signed update installed; native2520x1680/4x-AA smoke passes,
saves/preferences unchanged. Right-stick shortcut help in Controls/Touch. Saved
control positions/sizes unchanged. Windows host/bots/session4526 NOT restarted.
Tablet rejoin uses files/multiplayer/touch-icons.rune-invite, physicsMode2. Evidence,
exact patch/hashes, APK: ~/OpenRuneArtifacts/TouchIcons-20261107. Mac mirror Android
files synced; no native/server changes or commits/pushes.

CROUCH / DIVE follow-up COMPLETE: Android touch name/accessibility/editor label now
Crouch / Dive, two-line caption fits existing button. Saved dive storage key/layout
unchanged. Found and fixed real multiplayer bug: held bDuck arrived but downward aUp
was missing. Authority reconstructs original PlayerInput-scaled aUp=-6000 before
PlayerMove; clears on release/unbind/respawn/physics control cancellation. Existing
held bit4/protocol unchanged. Original standalone and multiplayer scripts/collision/
SinkingShip2 water tested on Mac AND Windows:42->25->42 crouch heights; both dive
-29.1065units/20ticks with same -600 post-script axis. Release/disconnect pass. Full
native combat430 snapshots4093ticks passes. Headless SP fixture publishes actual C
alias fields without pumping a nonexistent OS window (first fixture attempt fixed).
User approved update/restart. Original-key APK installed, Windows host relinked and
restarted. Android touch View dispatch passes press/hold/two fingers/release/cancel/
hide; native2520x1680/4x-AA smoke passes480samples. Label visually checked in actual
tablet editor, cancelled without layout changes. Saves/preferences unchanged. Tablet
joined fresh Thorstadt with10 bots, no time/frag limits, Chaos2. Private invitation
files/multiplayer/crouch-dive.rune-invite. OPEN_RUNE_CLIENT_JOINED owned469 actors81.
Evidence, exact patch/source hashes, signed APK: ~/OpenRuneArtifacts/CrouchDive-20261107
and corresponding Windows outputs. No commits/pushes; Mac installed app not replaced.

November 7 LIVE PRIVATE MATCH refreshed at user request: DM-Thorstadt Deathmatch,
10 respawning bots in slots7..16, tablet slot1. Truly no timer or frag limit (both0).
Removed only server validation requiring at least one limit; the existing end-condition
guards already support zero. Native Windows rebuilt successfully. Chaos physics (2)
confirmed on server and tablet; bots also launched with --rune-physics=2. All10 bot
join markers and tablet OPEN_RUNE_CLIENT_JOINED verified. Current session:
C:/OpenRune/outputs/private-botmatch-20261107-1794094526. State/PIDs:
C:/OpenRune/outputs/current-private-botmatch.json. Scheduled task
OpenRunePrivateMatch20261107 owns lifetime; launch-private-botmatch-20261107.py updated.
Private LAN host192.168.68.59; no public DHT advertising. Tablet invitation is app-private
files/multiplayer/crouch-dive.rune-invite. Do not disclose invitation tokens, stop/restart
match or inject tablet controls unprompted. Host/bots now include the scenery shadow
source update from their native rebuild; Android retains signed shadow-fix APK.
No commits/pushes.

Mac cleanup: two old local17GB generated packs were file-hash verified against
C:/OpenRune/migration/mac-texturepacks-20261107.tar.gz (64622 files) and removed. Because
blocks were shared, that alone freed only~80MB. User then explicitly approved deleting
archived generated files in iCloud Drive:28189 resident files matched archive SHA256 and
were removed; differing receipts and cloud-only files remain. Source/artwork/saves/keys
preserved. Unused Oct12 runtime installer, older Sparkle installer and unsigned APKs
removed. Unused expanded Claude rootfs.img matched decompressed rootfs.img.zst byte-for-
byte (SHA7e94ba2d3952af47dfb7bdeb7ace4e911b9b661df3ef7c19341a4c3bc719ce93), so expanded
image alone removed under prior authorization. Sessiondata, compressed image and other
backups preserved. Actual final free space~17GiB, initially~2.6GiB. Evidence/receipts:
~/OpenRuneArtifacts/Cleanup-20261107; archive still intact on Windows. Don't equate
logical pack sizes with reclaimed APFS space. No commit/push.

SCENERY SHADOW FOLLOW-UP November 7: confirmed dropout from pawn TouchingLights
(occlusion/radius) removing lights still affecting visible BSP. Fixed in RenderScene:
main view visibility first; preserve already active lights using nearby visible authored
receivers only when the pawn list would drop/fade them. Keep existing slot budget/fades,
freeze last lit-pawn projection when leaving its light. Do not populate new slots from
unlit receivers (broader trial cost too much and was rejected). Added bounded isolated
position fixture and camera/coverage traces. Guarded primary source updates in
RenderScene.cpp, RenderSubsystem.h, Engine.cpp. Mac10 native2816x1762/requested4x checks
pass; Hildir/Thorstadt walking regression322/229 retained samples vs zero reference.
LostCrypt unchanged. Static captures pixel-identical; timing noisy under Spotlight/
iCloud load, no clean performance gain/no-regression claim. Android signed update
installed after user approval, two native2520x1680/4x checks passed with same322/229
retained samples; normal saves/preferences unchanged. Rejoin current Thorstadt host
with existing invitation; Windows host/bots/binary unchanged. Evidence and exact source
patch: ~/OpenRuneArtifacts/ShadowPersistence-20261107 and corresponding Windows output.
Mac installed app not replaced; build mirror has fix. No commits/pushes.

November 7 torch animation follow-up: denser/wider procedural normal flames and
50% faster cadence (64 frames at48FPS, 1.333s cycle instead of2s). Actor ember ascent
matches the faster cadence; particle/light counts, authored UV vertical wrap border,
texture dimensions and mip choices are unchanged. Side-edge taper keeps the broader
flame inside its texture. Updated the old two-second art-probe expectation.
Android rebuilt and installed in place with original key; native2520x1680/4x Hildir
check passes with the new rate/fullness runtime marker. Reviewed torch capture;
normal saves/preferences unchanged and menu restored. One fixed view measured112FPS;
this is a smoke check, not a before/after performance claim. Evidence:
~/OpenRuneArtifacts/TorchAnimation-20261107. Windows primary source updated;
Windows/Mac clients not redeployed in this Android follow-up. No commits/pushes.

November 7 Android pass-profiling follow-up COMPLETE; user requested stopping after
current feature tests. Optional --profile-passes=1 requires --profile-frames and adds
GPU timestamps at existing pass boundaries, without splitting render passes. Android
intent profilePasses is restricted to bounded, isolated diagnostics. 480 complete
samples per profiled case, zero dropped; pass sums match aggregate GPU interval.
Main scene accounts for 95-97% GPU time in the tested native2520x1680/4x-AA LostCrypt,
village and underwater water-wheel views; shadow maps0.09-0.17ms, presentation~0.4ms.
Bloom and reflected-water passes were inactive in these controlled views: zero time
is not a claim that those optional effects are free. Profiled static captures are
pixel-identical; underwater particles/animation vary between runs.
Two targeted trials were rejected and fully removed: extra world-only pipelines
1.85% frame/1.09% GPU gain (not worth additional pipelines); interpolated world lighting
coordinates3.76% frame/3.14% GPU gain with tiny shadow-edge pixel changes. No new rendering
optimization is retained. Existing qualified specialization/in-pass resolve defaults remain.
Android final APK adf55637ae4bd9f0d87676d9bc8280ed606f2086261d0b035342c965ce9197b3 is
installed with the original key. Final native4x default check83.60FPS, capture pixel-identical
to prior accepted deployment; saves, both preferences and both SE INIs byte-unchanged.
Normal title/scaling restored; profiler inactive normally. Windows primary source holds
the diagnostic changes, but Windows/Mac clients were not redeployed in this Android-only
follow-up. Evidence: ~/OpenRuneArtifacts/AndroidPassOptimization-20261107 and matching
C:/OpenRune/outputs/android-pass-optimization-20261107. No commits/pushes. Work stopped;
do not start another optimization or resume unrelated automation without user direction.

November 7 shader client deployment: the primary Windows build, fresh local Mac mirror
(~/Developer/OpenRune-MacBuild/source) and OPD2515 ARM64 client contain the retained shader
specialization and in-pass MSAA resolve work. Native/4x-AA ABBA testing qualifies enabled
Apple defaults (13-17% lower mean frame time) and Adreno 829/proprietary Qualcomm defaults
(7.4-8.7%, pixel-identical LostCrypt/village captures). Windows measured only 1.6-2.0%
overall improvement and keeps these paths off. Other Android GPUs and Turnip remain off;
explicit --render-specialized-lighting/--render-inpass-resolve overrides remain supported.
Generic Original/PBR-disabled rendering remains available. No packed-HDR change on desktop,
no visual-quality settings reduced and no CPU/GPU-overlap change. The optional full MoltenVK
integer-MSAA diagnostic still has its pre-existing forced hit-buffer-resolve failure;
normal render/capture qualification passes. Do not claim that full optional suite passed.
Android is built/packaged unsigned on Windows and signed on the Mac with the original key;
its recovered key now has a protected local copy outside iCloud/Git. The final installed APK
hash is 8a6300789fc5bd619e531c926f2537c88a61cd154376d2b237a1bac060f2a6f7.
Saves, both preference files and game SE INIs are byte-unchanged. Final native/default
Android check passes; normal hardware 50% scaling and menu restored after qualification.
Mac final app: ~/Applications/Open Rune.app. Windows Launch-OpenRune.cmd already points to
OpenRune-main/build-windows/SurrealEngine.exe, rebuilt and checked at 3840x2160/4x AA.
Evidence: C:/OpenRune/outputs/shader-deployment-20261107 plus the matching Mac
~/OpenRuneArtifacts/ShaderDeployment-20261107 directory. No commits/pushes/publication.

November 7, 2026: Windows is the active development host at C:/OpenRune/work/OpenRune-main.
Read WINDOWS-WORKSPACE.md before work. The Mac is a controller via ~/Developer/OpenRune-control.
Older Mac/iCloud copies are preserved recovery sources, not the active checkout. Some unavailable
cloud files were recovered from saved Windows versions and edit records; see C:/OpenRune/migration
for provenance and outstanding byte-level verification. Do not overwrite new Windows edits with
an older Mac recovery. No texture generation, hosting, commits, pushes or publication are implied.

# Open Rune handoff

November 3 client deployment: [matching Mac, Windows and Android updates](Docs/RunePort/CLIENT-SYNC-20261103.md) supersede the undeployed notes below. Runtime source is `ec8ca837`; protocol/ALPN 22, native rules 22. Both GitHub repositories remain private. The attached OPPO was updated in place with its original key; saves/settings were preserved. Windows default and versioned launchers use the new isolated source/build; its older dirty development checkout remains intact. Mac and Windows single/network/team corpse checks pass; Windows discovery/lifecycle checks pass. This is a build/deployment checkpoint, not fresh sustained Android performance or complete campaign certification.

November 3 corpse throwing: [carry and throw intact bodies](Docs/RunePort/CORPSE-THROWING.md), shared player/eligible-bot gameplay with actual-hand overhead positioning, slower movement, guarded blunt impacts and existing snapshot attachments. Native rules 22, wire/ALPN 22. Relaxed reference poses preserve proportions, hang limbs, use torso support and exact posed visibility bounds; a snapshot flag keeps mid-flight joins consistent. All 36 roster skeletons pass bone invariants. Saves set carried bodies down before serialization. Mac evidence is in outputs/corpse-throw-20261103; no Windows/tablet deployment or Git publication.

November 3 gore: [Original / Enhanced gore presentation](Docs/RunePort/ENHANCED-GORE.md). Independent Video → Effects & weather setting; local 3D fragments, tumbling, wet wound materials, aligned trails/impact marks/pools and bounded post-animation corpse settling. Original actor physics, pickup limbs, damage, callbacks, protocol and saves are retained. Mac native 2816×1762/4× rendered on/off checks preserve 3,540 actor poses per run; existing 24 gib cases and native multiplayer sever/corpse regression (430 snapshots / 4,093 ticks) pass. Frozen same-scene render cost ~0.35 ms plus ~0.02 ms average update, separate measurements rather than an Android FPS claim. Windows/Android menus/JNI wired, not deployed. No tablet access, Windows update, commit or push.


November 3 material lighting: [GGX highlights and local environment probes](Docs/RunePort/MATERIAL-LIGHTING-PROBES.md). Independent Video → Lighting & shadows controls, retained defaults, shared Vulkan implementation. Mac native 2816×1762/4× focused GPU, field/preference and active-combat checks pass. Alternating Hildir/village blocks add about 0.62/0.22 ms (4.3%/1.6% engine FPS); one-time map bake is separate. Broad reflections use static scenery and vertex-weighted radiance; this is not full PBR/GI. Older full hit-buffer GPU tests hit a Mac resolve limitation; the lift camera is unsuitable for a representative visual benchmark. No Android/Windows deployment, commit or push.


November 3 relocation: script `SetLocation` now follows the original FarMoveActor contract ([details](Docs/RunePort/MOVER-ENCROACHMENT.md)). Relocation sets `bJustTeleported`/`OldLocation`, fixing a pawn walking into a Teleporter being launched at teleport-distance/tick velocity (325,070 units/s on DM-IceCavern; now 284). Script relocation also runs CheckEncroachment: non-player pawns are refused onto pawns, pawns into brushes, and the player telefrags pawns at the destination via the original scripts. `--rune-tactics-probe=relocation` passes 5/5 on Mac and Windows (unchanged code 4 fail); mover, lift-rider, combat, bloodlust, dual-wield, network combat and a DM-IceCavern bot match pass. Not deployed.

November 3 mover encroachment: [Rune Mover/Polyobj push, pair rule and rider cleanup](Docs/RunePort/MOVER-ENCROACHMENT.md), from reviewed original Engine.dll evidence (Qwen collision/movement batches; corrections in outputs/qwen-collision-contracts-20261103/*/claude-review.json). Moving brushes now push non-brush blockers before EncroachingOn, undo failed pushes, check rotation steps, use the original IsBlockedBy brush rule, and clear direct riders on successful SetLocation; Rune script MoveSmooth uses the original slide/corner contract and return value. New `--probe-mover-encroach` passes all 22 HelLift and 26 LostCrypt cases on Mac and Windows MSVC (unchanged source failed 9 and 13); real-pawn `--probe-lift-rider`, existing lift/kick/bash/bloodlust/dual-wield fixtures, network native combat (needs `-DOPENRUNE_ENABLE_NETWORK=ON`) and a DM-HelEvator bot match pass. No tablet/Windows deployment or push. Parked: shield-on-ceiling report (needs map and time limit); per-pixel lighting cost left alone to preserve image quality (outputs/map-profile-20261103).

November 2 local Qwen review: the 94-map and five-function batches are complete, independently reviewed, and inference is stopped. See [the workflow and reviewed limits](Docs/RunePort/LOCAL-QWEN-REA.md) and [private helper source](Tools/RuneWorker/README.md). Map visibility comparisons match in all 564,000 sampled queries; no rendered FPS claim. Movement evidence identifies missing push/recheck/reverse-push handling and direct-rider cleanup during relocation as scoped test candidates, not implemented fixes. Two model summaries were rejected for reversed predicates. Do not globally flip the port's base-helper convention; current callers compensate. Raw reports, disassembly, hashes and review decisions remain outside Git and on Windows. No new gameplay changes or tablet tests followed from these audits.

November 2 local-helper pilot: [Windows-local Qwen REA workflow](Docs/RunePort/LOCAL-QWEN-REA.md) registers an immutable original Engine.dll target separately from Amalur. A bounded movement-contract investigation was reviewed against raw pseudocode/disassembly; unsupported model claims were excluded. New Mover/Polyobj completion and callback-chaining checks pass headlessly on Mac LostCrypt and HelLift. No production movement change, tablet installation or Windows game update. Inference is stopped; use only for narrow static questions with independent evidence review.

November 2 moving-lift follow-up: [accelerated fixed-world light visibility](Docs/RunePort/LIFT-PERFORMANCE.md) is installed on OPD2515. The prior exact-ray cache missed as lifts moved; a lighting-only triangle BVH now preserves the original BSP branch predicates, float start bias and reciprocal rounding. Ordinary gameplay collision is unchanged, and moving occluders remain live. Actual moving-lift native 2520×1680/4× comparisons improve LostCrypt 30.52→75.23 and HelLift 100.86→116.45 engine FPS, with byte-identical captures and matching motion. Mac/ARM geometry oracles and UBSan tests pass. Settings preserved and normal save access restored; later normal play generated new autosaves, so pre-test checkpoint bytes are also preserved in previously unused Manual save 9 (Save8.rsa), labelled Before lift fix. Current checkpoint was left intact. Windows not updated. Evidence `outputs/lift-performance-20261102`; no server/commit/push.

November 2 LostCrypt optimization: [fixed-world visibility cache](Docs/RunePort/LOSTCRYPT-PERFORMANCE.md). Live one-light profiling pointed to mover-lighting visibility traces; fixed BSP queries are now memoized per lightmap/ray while moving occluders stay live. Matched OPPO native 2520×1680/4× samples improve 40.10→82.90 engine FPS, with byte-identical captures and matching camera/player state. Mac LostCrypt/HelLift/gong-hatch captures are also identical; ARM/Mac transformed-mover oracle checks and UBSan cache tests pass. Final signed Android update installed, normal LostCrypt session restored, all original saves unchanged. The user's later eight-light choice is preserved; current Hardware 50%/4× short displayed sample is ~67.7 FPS, not directly comparable to the earlier one-light reading. Windows executable untouched. Evidence `outputs/lostcrypt-fix-20261102`; no server/commit/push.

November 2 save-menu recovery: original Save0/Save10 and both .old backups are intact and match pre-update hashes. The previous shadow-menu handoff incorrectly left `saveTest=shadow-menu` active; always cold-launch without test extras before returning control. Also fixed startup metadata: publish the save folder on the first engine frame before Ready, rather than after sixty covered-menu frames (~6 seconds), which let the Load page cache false Empty slots. Signed Android correction installed and normal cold-launch Load menu verifies Checkpoint and Manual save 1 enabled. No save was loaded, copied back or overwritten. New read-only regression: `Tools/RuneValidation/android_save_menu.py`; shadow helper now returns to a fresh normal launch. Evidence `outputs/android-shadow-lights-20261102/save-recovery.json`. Current handoff is the normal Load game page, superseding the earlier shadow-choice dialog.

November 2 Android shadow follow-up: [one/three/four/six/eight lights now on Android too](Docs/RunePort/ANDROID-SHADOW-LIGHTS.md), superseding the three-light restriction in the earlier deployment below. Eight-slot atlas/receiver support, live JNI budget updates and separate saved-count mapping are installed on OPD2515. All 68 GPU shadow cases and the full Vulkan suite pass at native 2520×1680/4× AA. Real DM-Hildir PlayerStart4 exercises four simultaneous lights; short 240-frame samples are about 100 FPS with three versus 95 with four. Actual menu choices/select/restart checks pass; normal saves/config/preferences restored exactly. Existing three-light preference retained. Sound pack remains shelved. Evidence: `outputs/android-shadow-lights-20261102`. No Windows change/server/commit/push.

November 2 Android deployment: current ARM64 client compiled, packaged with the existing local key and optional Turnip payload, and installed over USB on OPD2515 (`99cc517a`). Installed APK hash matches; normal saves/configuration/preferences are byte-unchanged. Previous APK and data backups retained in `outputs/android-deploy-20261102`. Tablet locked; no launch/gameplay test. No sound pack copied or enabled, and Android shadow capacity stays three. No server, commit or push.

November 2 Windows shadows: [configurable 1/3/4/6/8 shadow-caster budget](Docs/RunePort/WINDOWS-SHADOW-LIGHTS.md), with an eight-tile atlas and unsigned four-bit receiver indices. All 68 Windows GPU cases, the broader Vulkan suite, live menu/persistence checks and matched rendered combat pass. Windows-only conservative shadow culling preserves matched pixels; the tested four-light encounter remains CPU-bound. Windows default executable and versioned launcher are updated, preserving the user's three-light choice and Original sounds. Android/Mac retain their three-light capacity; both compile. Evidence: `outputs/shadow-lights-20261102`. No tablet change, server, commit or push.

November 2 sound pack status: SHELVED at the user's request after the full collection received mixed listening feedback and limited improvement. Keep all source, packs and previews for possible later review, but do not resume processing or enable the pack. Original remains selected on Windows; earlier production notes below describe technical validation, not approval of the full collection's sound quality.

November 2 production sounds: [full layered-effects pack and loader](Docs/RunePort/AUDIO-REMASTER.md). All 2,558 sound exports inventoried; 1,612 replacements, 946 preserved originals, 337 loops, zero technical holds, 145 review flags. Windows processing; final `outputs/audio-production-20261102/pack-v3` and optional archive. Windows/Mac whole-pack native checks pass; Mac native/4× goblin smoke passes with null audio. Optional packs installed beside Windows/Mac data; UI default remains Original. Windows/Android Audio → Sound effects exposes Remastered (WIP), restart required, missing-pack help. Native source/file/dimension/loop checks fall back safely; servers use original timing. Android signed build is ready but not installed with the pack. Previous pilot statuses below are historical. No server/commit/push/publication.

November 2 layered sound follow-up: the EQ pilot did not produce a worthwhile difference for the user. Two newly layered impact examples (axe/flesh and shield) are ready in `outputs/audio-remaster-20261102/layered-examples-v2`, produced on Windows. Level/duration/channel/peak checks and all four browser playback controls pass; subjective listening approval is pending. No game sounds replaced. Construction, stems and exact source are retained; see AUDIO-REMASTER.md.

November 2 audio pilot: [Windows sound processing](Docs/RunePort/AUDIO-REMASTER.md). Native offline exporter, 1,810 sounds inventoried without source/save changes; 20-sound DSP comparison pilot `outputs/audio-remaster-20261102/pilot-v3`. Five Windows tests and actual pack checks pass. Original rates/channels/timing/loop metadata retained, final previews level matched. This is offline EQ/transient processing, not generative AI; listening approval and runtime loader/toggle remain pending. No sound replacements installed, public release, commit or push. Larger Windows shadow-light budgets are recorded separately in IDEAS.md.

November 1 first-run setup: [game-file import and Steam purchase link](Docs/RunePort/FIRST-RUN.md). New desktop setup and Android launcher gate operate before game/map loading, validate and stage a separate game-data copy, and preserve original files/saves. Existing valid Android installs skip setup. Mac/Windows/Android builds and laptop import/runtime checks pass; actual picker/device UI review remains unverified. Evidence `outputs/first-run-20261101`. No install, server launch, commit, push or publication for this change.

RELEASE STATUS — unreleased v1, private until the owner explicitly approves release. The user revoked immediate public availability after the November 1 source publication: Mokomis/open-rune has been made private again, and Mokomis/rune-classic-android remains private. Do not publish, change visibility to public, or advertise a public release based on the earlier approval below; it is superseded. Preview notices omit a public source link and retain delivery of matching LGPL materials. See outputs/private-v1-20261101 for actual privacy checks and notice updates.

November 1 public-source publication: https://github.com/Mokomis/open-rune is a clean, publicly cloneable source snapshot (initial commit eb7fa1b7665f2f02c26c634c93a44caa42d99b74). This checkout's origin, Mokomis/rune-classic-android, remains private and contains 3,015 recovered original-game scripts in its history. Never change that repository's visibility or push its history to the public repository. Public updates must export a reviewed source-only snapshot, excluding Tools/RuneRecovery, private evidence/captures, game data, credentials and build artifacts. The public snapshot includes the current menu/HUD fixes; its README/overview describe the public snapshot rather than this private research checkout. Public access and notice verification: outputs/public-source-review-20261101. The app/Windows notices now use the public URL; keep matching LGPL source archives with binary distributions.

November 1 menu cleanup: [new hierarchy and scope](Docs/RunePort/MENU-CLEANUP.md). Enhancements is removed; settings have one parent under Video, Audio, Controls, Interface or Gameplay, with diagnostics/developer tools under Support and smoothing under Multiplayer → Connection. Both clients have grouped sections, scoped resets, contextual help, dependency/WIP labels, original-visual comparison and return navigation. Hosting separates Match rules from setup; map rotation can be reordered. Existing setting keys, layouts and protocol 22 are retained. Evidence and deployment status: outputs/menu-cleanup-20261101/checkpoint.json. Old UI probes that reference Enhancements are historical.

November 1 deployment follow-up: matching protocol/ALPN 22 builds are now installed on the OPPO and built/deployed to the default Windows executable and its versioned server-browser launcher. Windows network 15/15, local discovery 5/5 and native movement/combat checks pass. The tablet joined an isolated Windows TDM host with a normal bot at native 2520×1680/4× AA; short 120-frame profile 106.59 engine FPS, not sustained/displayed FPS. Adaptive was active, with the actual Android Network settings page checked. All pre-existing tablet save/preferences bytes match; optional Turnip payload/signing key retained. Android discovery cache rebuilt to 22. Temporary Windows host/bot exited; no public match remains. Details/evidence in Docs/RunePort/NETWORK-PREDICTION-SMOOTHING.md and outputs/movement-deploy-20261101. No commit/push.

November 1 movement follow-up: [falling prediction and adaptive remote smoothing](Docs/RunePort/NETWORK-PREDICTION-SMOOTHING.md). Protocol/ALPN 22, native rules 20, snapshot schema 6. Release and sanitizer suites pass 15/15, native falling matches 192 cases, rendered impaired movement/outage and rejoin/map checks pass. Original/Adaptive setting defaults Adaptive; actual Android Network page is now wired, Java/ARM64 network compile only. Rebuild the cached Android discovery runtime before any APK: it still contains protocol 21. The movement fixture no longer uses scripted stress kicks; normal bot no-target/range checks pass without AI policy changes. No Windows/tablet deployment, commits or pushes.

November 1 multiplayer follow-up: [tags, optional diagnostics and bounded snapshot reassembly](Docs/RunePort/MULTIPLAYER-DIAGNOSTICS.md). Current-pawn team tags are fixed in source; Video/Enhancements gain Network diagnostics (default Off). Reordering regression fixed without a protocol/rules change (21). Mac validation and Android compile checks are separate from deployment. The Windows host remains stopped and the tablet is untouched. The October 31 tag limitation below is historical.

October 31 source consolidation: the canonical Mac checkout is now `work/SurrealEngine`, with Windows desktop menus/discovery/socket adapter, protocol 21 combat responsiveness, Android bot hosting, original character/skin selection and the latest team-traffic fix. See [current sync and open issues](Docs/RunePort/SYNC-2026-10-31.md). The Windows server, seven bots and discovery are stopped at the user's request. Name/team tags still need the `PlayerScore.pawn` lookup correction; investigation only, no fix installed. The Mac's muted blood colors are retained; the last tested Windows binary used the earlier brighter colors. Old copied build trees are not authoritative source.

October 30 AI checkpoint: [multiplayer bots and campaign tactics](Docs/RunePort/AI-OVERHAUL.md). Normal bots now perceive, navigate, fight and play objectives with randomized installed characters/skins. Four-player DM/TDM/Arena/HeadBall tests pass (one map each), including impaired DM; six campaign humanoid cases, native specials and save/guard checks pass. Final Windows and signed Android builds are ready; tablet not updated. Public server remains stopped. Its saved launcher now uses the versioned AI executable and normal bots, not stress inputs. See the checkpoint for exact hashes, evidence and specialist-creature limits.

October 29 character selection: [36 characters / 37 skin combinations](Docs/RunePort/CHARACTER-SELECTION.md), separate multiplayer/campaign choices, Android horizontal carousel and protocol 20. Mac validation and an Android build are documented there; no tablet installation is implied.

Latest multiplayer validation: [Mac follow-up](Docs/RunePort/PRIVATE-MULTIPLAYER-STATUS.md#october-28-mac-validation-follow-up). Four rendered clients pass DM/TDM/Arena/HeadBall, one map each, native window pixels/4x AA, 150-ms simulated RTT plus jitter/loss. Native combat/food/corpse/gibs and 12 late-block cases pass; network 12/12, local discovery 4/4. A three-minute outage/abrupt-rejoin/travel stress passes recovery, not smoothness or long-term endurance. Three stale test-fixture assumptions fixed and rerun; production protocol/rules stay 19. Evidence outputs/multiplayer-validation-20261028-next. Tablet/public host untouched. Human review, four-hour soak and broader NAT coverage remain.

Latest snow stress test: `--snow=2 --snow-blizzard` adds 12x Heavy density, stronger gusts and elongated flakes without changing menu choices. Mac native 2816x1762/4x: 76–83 FPS, about 3,100 quads, weather CPU 1.9–2.4 ms and worse frame-time tails than Heavy. Raw FPS variation is not a speedup claim. See Docs/RunePort/SNOW.md and outputs/snow-20261028/blizzard-final. No tablet use or new APK installation.

Latest weather work: [outdoor snow](Docs/RunePort/SNOW.md). Shared Video/Enhancements Off, Light and Heavy; Off preserves original authored weather. Batched local particles, cached sky/roof shelter, bounded coverage. Mac native 2816x1762/4x repeated comparisons show no consistent FPS regression; snow CPU 0.20–0.38 ms in the tested views. Geometry and menu tests pass. Signed APK ready at outputs/snow-20261028/open-rune-snow.apk, not installed. Continue to leave the tablet and existing public host alone.

Latest stair follow-up: [local pawn presentation](Docs/RunePort/PRIVATE-MULTIPLAYER-STATUS.md#october-28-local-pawn-stair-presentation). Mac-only work per user request: fixed stale replica origins causing backward collision projection; smooth prediction handoff and shared mesh/camera stair height. Two real DM-Hildir flights and impaired 20-FPS runs pass with zero reverse steps; equipment/collision invariants pass. Signed Android APK ready in outputs/stair-pawn-20261028/open-rune-stair-presentation.apk; not installed. Do not use the tablet or restart its live match while the user needs it. Protocol/native rules 19 unchanged. Evidence: outputs/stair-pawn-20261028.

Latest camera follow-up: the October 28 smoothing experiment was rejected by human playtest (stair jerk more pronounced; Ragnar jerks against a relatively steady background). Its height/arm/pivot changes have been reverted and the signed rollback installed. Original camera unit checks pass. Prior movement/collision fixes and protocol/native rules 19 remain. Do not cite the experiment's 26,464 placement checks or 93.61 FPS as proof of stair feel. Evidence and rejected source are in outputs/stair-camera-20261028; further work must inspect pawn presentation/reconciliation, not merely add camera lag.

Latest installed follow-up: [lift lighting, limb release and automatic doors](Docs/RunePort/PRIVATE-MULTIPLAYER-STATUS.md#installed-follow-up-and-automatic-door-response). Protocol/native rules 19. Severed limbs no longer retain the amputee as a physics base; moving-face lighting fixes Polyobj2. Zero-delay TriggerControl doors open linearly, retaining their half-second duration. Android native 4x lift and bash checks pass (short combat sample 93.91 FPS). Gong hatch stationary BSP darkness remains unresolved. Public host and three scripted bots use outputs/public-bot-game-doors-20261028-210658/SurrealEngine. Tablet joined through Find games as player 4 / pawn 44; control handed back. Do not automate controls or restart the live match without checking. [Future concepts](Docs/RunePort/IDEAS.md): Climb Anywhere and Limb Rebellion.

Latest live combat follow-up: [protocol 19 presentation and food fix](Docs/RunePort/PRIVATE-MULTIPLAYER-STATUS.md#october-28-combat-playtest-follow-up-protocol-19). Signed Android build and public Mac host updated; food appearance rejection, stair reconciliation, original blood emitters and bash sounds addressed. Both rendered clients and Android show the target stagger. Native 4x Android short sample: 107 FPS, not sustained/display timing. Three bots plus human player 4 joined the new public match; user has control. Black moving platform/trapdoor lighting remains unresolved and needs the exact affected view. Preserve the live host executable in outputs/public-bot-game-combat-20261028-201634/SurrealEngine.

Latest discovery checkpoint: [HyperDHT hosting and Find games](Docs/RunePort/HYPERDHT-DISCOVERY.md). Android embeds its own runtime; public admission and unordered game datagrams now pass both directions between laptop Wi-Fi and the OPPO on a cellular hotspot with distinct public internet addresses. Broader NAT coverage and human internet combat remain. Build the pinned runtime with Tools/RuneDiscovery/build_android.py before packaging.


Latest multiplayer follow-up: [Android connection recovery](Docs/RunePort/ANDROID-CONNECTION-RECOVERY.md). Short Wi-Fi loss resumes the same session with released input; expired connections return to Multiplayer with rejoin, and bounded initial handshake retries handle a temporarily occupied slot. Background/resume, tablet host survival, cancellation and host-loss/restart checks pass. Protocol 17 is unchanged; internet routing and human combat remain separate work.

Final bounded optimization pass: [material and post-processing audit](Docs/RunePort/MATERIAL-POST-PERFORMANCE.md). Two image-preserving experiments saved less than 1% in repeated native 4× checks and were removed. Optimization is closed at the user's request; move on to their next task.

Latest device timing: [120 Hz follow-up](Docs/RunePort/REFRESH-120-PERFORMANCE.md). The user now wants 120 FPS / 120 Hz / pacing on. The old OPPO forced-144 rule caused a measured 72 FPS ceiling; package policy 3 now matches 120 Hz, giving 101–102 displayed FPS in the same native 4× hall sample. This is a short timing result, not a sustained GPU optimization. Preserve the new 120 choice.

Latest renderer checkpoint: [frame-wide lighting buffer optimization](Docs/RunePort/UNIFORM-LIGHTING-PERFORMANCE.md). Native 4× fixed-scene GPU savings are 3–7% with effects retained; read its sustained-test limits before quoting gameplay FPS.

Latest Android multiplayer UI checkpoint: [hosting, joining, map/mode selection and invitations](Docs/RunePort/MULTIPLAYER-UI.md). The signed protocol 17 APK is installed on the OPPO. Real touchscreen host/join/import/export/rejoin/stop flows and one-map-per-mode LAN smoke checks passed. Hosting uses a separate foreground process with isolated saves/configuration. The [native hosting performance follow-up](Docs/RunePort/NATIVE-HOST-PERFORMANCE.md) identifies thermal throttling, reduces hidden menu rendering and measures about 7% controlled rendering improvement; sustained native 4x combat still drops under thermal limits; saved Hardware Scaling 50% and 144 Hz preferences are preserved. See the checkpoint for scope and remaining limits.

Current bloodlust checkpoint: [giant leap and shield charge](Docs/RunePort/BLOODLUST-MOVES.md). Local play and private multiplayer, 50% meter cost, shared four-second cooldown, amber touch cues. Selected Dark Vikings can use both moves; original inventory and campaign saves remain intact.

Current combat checkpoint: [dual wield](Docs/RunePort/DUAL-WIELD.md), including weaker crossed defense, corpse loot settling, automatic spare draw after throw/drop, and synchronized full-body spin mirroring. Multiplayer offhand identity, attacks and pose replication are implemented in the private protocol.

Current AI checkpoint: [tactical humanoid combat](Docs/RunePort/TACTICAL-AI.md). Gameplay and Enhancements share Original/Tactical behavior, including the existing kicks and shield bashes. Installed on OPPO October 27: six ARM64 runtime cases pass; native 2520×1680/4× MSAA rendered samples measured about 93 FPS for a Viking and 86 FPS for goblin/dwarf encounters. These are bounded local tests, not locked 120/144 FPS or campaign-wide proof. See the checkpoint for saved-state preservation and test limits.

Current multiplayer checkpoint: [44 maps and 157 supported map/variant combinations](Docs/RunePort/PRIVATE-MULTIPLAYER-STATUS.md), protocol/ALPN 17, native rules 17 and invitation format 4. Laptop hosting, direct join, headless host, leave/reconnect and 16-player loops have automated coverage. The installed Android client now matches protocol 17; cross-device menu/connection smoke checks pass. Human fairness, audio and endurance tests remain. Older checkpoints below are historical.

Latest mode checkpoint: [Team Deathmatch](Docs/RunePort/NETWORK-TEAM-DEATHMATCH.md), protocol/ALPN 12 and native rules 12. Earlier versions below are historical.

Latest Deathmatch checkpoint: [four players, scoring, match limits and map rotation](Docs/RunePort/NETWORK-DEATHMATCH.md). Protocol/ALPN 11 and native rules 11 supersede earlier checkpoints below.

Latest responsiveness checkpoint: [grounded prediction and the 33 ms defense window](Docs/RunePort/NETWORK-RESPONSIVENESS.md). Protocol/ALPN 10, snapshot 5 and native rules 10 supersede earlier versions below. Preserve the documented movement limits and distinguish automated fairness checks from human duels.

Latest October 26 checkpoint: [interactive private multiplayer](Docs/RunePort/NETWORK-INTERACTIVE.md)
adds rendered clients, Android join/leave/respawn menus and protocol 10. Earlier
non-playable/protocol-version statements below describe historical milestones.
See that checkpoint for exact runtime validation and remaining limits.
The follow-up native 4x audit measured about 81 FPS in both single-player and
multiplayer in comparable character-visible views, and 143.58 multiplayer FPS
at the saved Hardware Scaling 50% setting. Do not call the latter native FPS.
Network receive/install work was about 0.08 ms/frame. Experimental shadow pass
grouping remains OFF by default; other unsuccessful shader experiments were removed.

The next renderer pass is now installed: [native 4x lighting optimization](Docs/RunePort/RENDER-LIGHTING-PERFORMANCE.md).
Remastered lighting was the largest effect cost. Separating opaque early-depth
from camera discard and relaxing bounded lighting arithmetic improved displayed
FPS about 80→89 in the hall/multiplayer and 50→62 in the water-wheel view.
All effects stay on; this is not 120 FPS throughout the game. Android pixel
regressions pass, and matching fixed-step combat trajectories are preserved.
The full Mac GPU fixture has a reference-path integer-MSAA-resolve limitation;
do not report that fixture as passing. See the checkpoint for exact scope.

Updated October 26, 2026. Read this before continuing. The user wants a native Android version of Rune Classic and needs another agent to continue when Codex usage runs out.

## Offline texture pack detour (October 26)

The user selected a faithful local AI upscaler for the owned Rune artwork.
Read [UPSCALED-TEXTURES.md](Docs/RunePort/UPSCALED-TEXTURES.md) and the external
`../../outputs/texture-pack/` manifests. Tools live in `Tools/RuneTextures/`;
the headless exporter uses the engine's existing package decoder. Original assets
are preserved. Generated PNGs and model weights stay outside Git. The asset pack
now has a separate four-asset generative pilot and replacement loader. Read
[TEXTURE-PIPELINE.md](Docs/RunePort/TEXTURE-PIPELINE.md) for the current renderer,
color calibration, material maps, complete mip chains, compression and test
boundary. The earlier full faithful pack is still offline. Do not imply full-pack
or FPS validation from offline image tests. Multiplayer was paused at this
checkpoint; the user has since resumed planning around Open Rune's own server.

## Multiplayer checkpoint and resumed direction (October 26)

The user paused multiplayer development, then explicitly resumed it and chose
the Open Rune protocol/server path so custom combat moves work. The networking
core and an experimental engine adapter are included in this checkpoint.
`OPENRUNE_ENABLE_NETWORK` defaults to **OFF**;
the opt-in desktop probe is not playable multiplayer and was not installed on
the tablet. Read [NETWORK-ENGINE-CHECKPOINT.md](Docs/RunePort/NETWORK-ENGINE-CHECKPOINT.md)
for the exact boundary, saved test evidence and unfinished work. The milestone
notes below describe their earlier checkpoints, not the latest integration state.
The current direction and next combat-result slice are in
[MULTIPLAYER-PLAN.md](Docs/RunePort/MULTIPLAYER-PLAN.md). Original-protocol
research is retained in [the binary assessment](Docs/RunePort/ORIGINAL-MULTIPLAYER-PORT-ASSESSMENT.md)
for a possible later classic-rules mode.

## Client combat results and two-process duel (October 26)

**Later checkpoint:** Experimental protocol and DTLS ALPN are now **8**. The
two-process fixture exchanges a match contract, creates Ragnar and equipment
actors from server lifecycle records, runs natural animation impacts and
movement, and passed one deterministic run with 50 ms one-way delay and 3%
loss. Engine action decisions use the reliable control lane; combat and actor
queues retain records until relevant peers accept them. Read
[NETWORK-JOIN-LIFECYCLE.md](Docs/RunePort/NETWORK-JOIN-LIFECYCLE.md) for the exact
test boundary and remaining playable-match work. Body and upper-body animation
phase now interpolate independently on replicas, including signed tween-in
phases; the desktop probe exercises Ragnar and GoblinWarrior. Android multiplayer is still
disabled and no network APK has been installed. The interactive client render
loop still needs to drive replica presentation each frame.

At the earlier checkpoint, network protocol and DTLS ALPN were **version 4**. Snapshot entities now
carry a life generation, and client replicas apply confirmed health without
rerunning damage scripts or allowing older snapshots to revert it. A test-only
two-process loopback duel produced real kick/bash damage of 100 -> 93 -> 90 and
matched client health. Read
[NETWORK-CLIENT-DUEL.md](Docs/RunePort/NETWORK-CLIENT-DUEL.md) for evidence and
limits. Normal Android networking remains off; no playable multiplayer mode.

## First committed combat-result slice (earlier October 26 checkpoint)

At that checkpoint, network protocol and DTLS ALPN were **version 3**. A bounded reliable
kick/bash result record is emitted by the opt-in authority's impact observer and
received once by each authenticated client in the desktop two-client fixture.
Read [NETWORK-COMBAT-OUTCOMES.md](Docs/RunePort/NETWORK-COMBAT-OUTCOMES.md)
for exactly what was tested and what remains. There is still no client gameplay
application of results, real network duel or Android runtime multiplayer.

## Networking replication (October 26, earlier milestone)

`Network/Replication` now implements input/action admission and full/delta world
snapshots over authenticated `SecureSession`. Read
`Docs/RunePort/NETWORK-REPLICATION.md` before extending it. Protocol/ALPN are now
version 2. Snapshot parts have a fourth, unordered expiring lane. Packet receipt,
action admission and world installation are distinct; call `commit(id)` only
after applying a candidate, and `drainActions(now)` with current server time.
The standalone harness exercises 512 entities, loss/reordering, expiry and
independent clocks. Android cross-build is not a device runtime test. At this milestone the engine
and APK did not link networking. The later opt-in engine boundary is described
above; committed action outcomes and prediction remain unfinished. Keep all work private.

## Networking authentication and clocks (October 26)

`Network/SecureSession` now wraps the delivery core in Mbed TLS 3.6.7 DTLS 1.2
(ECDHE-PSK / ChaCha20-Poly1305) with cookies, ALPN, fresh session IDs and bounded
clock mapping. Read [NETWORK-AUTH-CLOCKS.md](Docs/RunePort/NETWORK-AUTH-CLOCKS.md)
for tested behavior and remaining integration limits. Use `receiveDatagram` for
untrusted bytes; never connect `Transport::receiveTrusted` directly to UDP.
The pinned dependency and copied notices are standalone only; the APK still
does not link networking. No account system, invitation UI or public listener
exists yet. Keep fixture PSKs restricted to tests. Android is cross-built, not
device-validated for this milestone; no ADB device was connected.

## Networking foundation (October 25, historical)

The user authorized implementation after the multiplayer research. `Network/`
is a standalone C++20 protocol/delivery library and test harness, not linked to
the game. Read [NETWORK-PROTOCOL.md](Docs/RunePort/NETWORK-PROTOCOL.md),
[NETWORK-VALIDATION.md](Docs/RunePort/NETWORK-VALIDATION.md) and
[the plan](Docs/RunePort/MULTIPLAYER-PLAN.md). Tests include an independent Python
wire oracle, seeded impairments, fuzzing, mutation checks and two-process UDP
loopback. Android ARM64 cross-build is separate from runtime validation.
Only authenticated plaintext may enter `receiveTrusted`; the October 26 adapter
now provides that boundary. The test socket executable accepts loopback only. Do not
expose it publicly or claim multiplayer/32-player readiness. Campaign, APK,
saves and device settings were untouched by this milestone.

## Project identity: Open Rune

The fork is now **Open Rune**. Use that name in user-facing UI and documentation.
The original game remains Rune Classic; preserve its attribution and original
assets/scripts. Android installs as Open Rune with the O/R emblem; the release
APK is `build-android/apk/open-rune.apk`. Package ID `org.runeclassic.port`, the
existing signing key, native library/target names, saves and OPPO refresh rule
remain stable for in-place upgrades. See [branding](Docs/Brand/README.md).

## Latest timing controls: FPS target and display refresh

Camera framing: Video and Enhancements now share Camera & field of view,
70–120° at a 4:3 reference and automatic aspect correction. Scripted cameras
bypass user framing; zoom retains its magnification. Read
[WIDESCREEN.md](Docs/RunePort/WIDESCREEN.md) for scope and app-only wide previews.

See [FRAME-RATE-REFRESH.md](Docs/RunePort/FRAME-RATE-REFRESH.md). Video and
Enhancements share Frame rate & refresh. FPS targets now include 144/165 and
custom 30–1000; refresh requests are separate and validate supported modes.
The user requested Open Rune's OPPO exception at 144 Hz; policy 4 is verified
on the panel. Preserve that rule and unrelated app policies. Historical tests
that assert 120 Hz need an explicit appropriate setup; do not silently undo
this user-requested policy to run them.

## Latest display controls: resolution and scaling

Video and Enhancements open a shared Resolution & scaling page with Native,
75% and 50%, plus Hardware Scaling or Snapdragon GSR. Both lower percentages work
with either method. Actual renderer dimensions and active path appear in the
menu and FPS HUD. See [SYSTEM-SCALING.md](Docs/RunePort/SYSTEM-SCALING.md).
Keep the SurfaceView MATCH_PARENT layout separate from fixed buffer sizing;
otherwise live scaling can shrink the layout twice. Preserve native defaults,
legacy GSR choices and per-app refresh rules. Android decides composition; do
not label an unverified device unsupported or promise hardware for every frame.

## Latest playability fix: death recovery

Android now opens a themed death screen with Retry checkpoint, Load game and
Return to title. See [DEATH-RECOVERY.md](Docs/RunePort/DEATH-RECOVERY.md). Preserve
campaign saves; the focused test uses copied checkpoints in an isolated folder.
Minor crab sliding was reported, but attacks work; no crab AI changes were made.

## Materials, water and multiple shadows

Video and Enhancements share an additional Materials, water & shadows page.
See [feature scope and validation](Docs/RunePort/MATERIALS-WATER-SHADOWS.md) for generated normal/roughness
maps, planar water reflections and up to three nearby shadow-casting lights.

## Latest renderer feature: Remastered lighting

Video and Enhancements share Lighting mode: Original / Per-pixel / Remastered.
Remastered adds a focused nearby dynamic shadow, stronger direct light, material
highlights, and actual-light response for generated relief. Read
[REMASTERED-LIGHTING.md](Docs/RunePort/REMASTERED-LIGHTING.md) for scope and limits;
[PIXEL-LIGHTING.md](Docs/RunePort/PIXEL-LIGHTING.md) covers the retained base path.
Keep native 4× testing and verify displayed FPS; the setting is optional and
Original remains available. Preserve saves and unrelated settings.

## Latest UI change: themed editable touch controls

Read [TOUCH-LAYOUT.md](Docs/RunePort/TOUCH-LAYOUT.md): two analog sticks,
independent move/resize/opacity for every control and Menu, downward-swimming
Dive icon, paused layout editing and existing controller-aware hiding.

## Previous UI change: controller-aware touch controls

Android hides movement/action buttons and the look area whenever any gamepad is
connected, restoring the saved Touch controls preference after disconnect. The
themed Menu button and gameplay HUD remain available. See
[CONTROLLERS.md](Docs/RunePort/CONTROLLERS.md). Disconnect physical controllers
before running the real touch pickup regression.

## Latest feature: portable game feedback / Android rumble

See [RUMBLE.md](Docs/RunePort/RUMBLE.md). GameFeedback is a platform-neutral
transient event mailbox; RuneFeedback observes actual game outcomes. Android
uses capability-based controller/device vibrators with no vendor identifiers or
root dependency. Controls and Enhancements share the rumble settings page.
Windows/Linux/iOS output adapters remain future work. Preserve the tablet's
existing controller bridge; reconnect resolved the user's silent initial preview.

## Latest fix: controller menu focus

Menu navigation now bypasses SDL's background rendering-surface focus and stays
within the visible page/modal. D-pad/left-stick navigation, A selection and B
return share this route; transparent controls have a gold focus outline. Gameplay
controller routing is unchanged. Read [CONTROLLERS.md](Docs/RunePort/CONTROLLERS.md)
for the startup reproduction and focused device checks.

## Latest fix: thrown weapons and L3 Use

See [THROWN-WEAPONS.md](Docs/RunePort/THROWN-WEAPONS.md). A stale physics Base
could survive joint pickup/throw and make a landed weapon follow Ragnar. Joint
attach/detach now clears that separate link while preserving the release pose.
Android left-stick click shares Use with Y; HUD editor L3 dragging is unchanged.
Read the ledger for the pre-fix reproduction and final device test results.

## Latest fix: physical controller routing

See [CONTROLLERS.md](Docs/RunePort/CONTROLLERS.md). Android now explicitly routes
both sticks, triggers and gameplay buttons, handles reconnect, and separates
touch/controller key ownership. The Kishi's active rumble bridge must be accepted;
the first enumerated physical interface was silent in the hardware recording.
Do not disable or alter the tablet's existing controller services. Read the ledger
for current device validation and limits.

## Latest feature: shield bash

See [SHIELD-BASH.md](Docs/RunePort/SHIELD-BASH.md). Double-tap Block within
0.3 seconds with an intact shield. The first press blocks normally. Compatible
shield-bearing enemies can bash too. Unblocked hits have small knockback and a
roughly0.35s stagger; facing raised shields prevent damage/stagger. Four-second
cooldown, two-second stagger protection, boss/heavy resistance and shared
Gameplay/Enhancements toggle are implemented. Original defend-attack and pain
animations provide the moves; no original packages were changed. See the ledger
for final installed-build tests, performance and preservation results. Seven
controlled bash cases, autonomous enemy bashes, menu persistence, existing combat,
real touch pickup, kicks and isolated save/load pass. The short native4x AI sample
measured118.67 displayed FPS. All10 normal/campaign save hashes and original
preferences are preserved; final title menu uses campaign-village-ledge.

## Latest feature: combat kick

See [KICK.md](Docs/RunePort/KICK.md). Touch Kick, keyboard F and Android
right-stick click use the original kick animation. Compatible enemies can kick
autonomously. Raised, facing shields absorb damage and replace the full shove
with small recoil. Gameplay/Enhancements share the default-on Combat kicks
toggle. Controlled player/enemy impacts pass in both directions; use the kick
ledger for validation limits and final performance evidence. Final native4x
encounter measured119.59 displayed FPS over14.28s; real pickup and isolated
save/load pass. All10 saved-file hashes and original preferences are preserved.

## Latest investigation: gib physics

See [GIB-PHYSICS.md](Docs/RunePort/GIB-PHYSICS.md). Two identical Android runs of 24
controlled 30/60/120 timestep cases cover red gibs and goblin heads/arms. All settle;
all limbs reach Pickup. Modest timestep dependence remains (head-drop settling
1.733/1.717/1.608s); no major failure in this fixture. Production physics was not
changed. The diagnostic flag is `--ez gibProbe true` with isolated saves. This is
not a display-FPS benchmark or proof of all terrain/actor contacts. Do not replace
shared physics based on these findings; severed limbs have weapon/pickup roles.

## Current milestone: skeletal interpolation

Rune now samples fractional local skeletal poses with shortest-arc rotation
blending, independent body/AnimProxy clocks and captured transition source poses.
Weapons and live joint queries share the rendered pose. TickAnimation, authored
rates, notify dispatch and exact-frame combat sweeps are unchanged. See
[ANIMATION-NEXT.md](Docs/RunePort/ANIMATION-NEXT.md) and evidence/animation.

Desktop and ARM64 probes pass for Ragnar/GoblinWarrior/SnowBeast, loop boundaries,
interrupted transitions, proxy isolation, attachment agreement and identical
30/60/120 timing/event counts with smoothing on/off. Installed native4x combat
presentation measured30.00/60.04/119.05FPS; legacy120 comparison118.72FPS. These
short samples show no material regression, not full-campaign120FPS proof.
Attack, shield block, actual touch weapon/food pickup and isolated save/load pass.
All10 normal/campaign save hashes and preferences are unchanged; final title menu
uses campaign-village-ledge, native4x, smoothing enabled. Mid-transition
save restoration has a safe first-pose fallback because tween sources are
transient. Keep changes in the private fork; no upstream submission.

## Previous milestone: compact HUD and layout editor

The approved HUD is implemented on Android. Read [HUD.md](Docs/RunePort/HUD.md).
Compact vertical/horizontal meter presets, independent position/size/orientation,
paused touch/controller drag editing, Save/Cancel and Original HUD comparison are
available. Movement/combat controls remain unchanged. See the HUD ledger for
current checks and limitations; original world-positioned/cinematic text remains
in the engine renderer. No upstream submission is authorized.

The final installed HUD passed touch/controller-event editing, persistence,
Original comparison, pause and real pickup checks. Native4x short presentation
samples measured119.40FPScombat/106.18FPSunderwater with existing detail settings.
Save hashes and unrelated preferences are unchanged. Final title menu uses the
original campaign-village-ledge saves. Animation sampling gaps found in that
release are addressed by the newer interpolation milestone above.

## Previous milestone: Rune menu redesign

The user approved the four menu mockups and requested an implementation matching
them, with real High levels for formerly capped effects. The Android title/pause,
settings and save/load menus are implemented; see Android/README.md (Rune menu
system), Android/RuneMenuView.java and Android/RuneSettings.java. Approved mockups
are in Docs/RunePort/menu-design; actual device evidence is in evidence/menus.
Video/Audio and Enhancements share values. High extends sharpening, shadow lift,
normal relief and parallax (16 steps). Existing choices are preserved.

Core device checks passed: UI/settings persistence, original-effects comparison,
volume, runtime pacing/MSAA, world pause, manual/quick save and load, actual touch
weapon/food pickup, and Vulkan synchronization validation. Native4x SinkingShip2
baseline displayed119.43FPS; live30/60/120 targets measured30.04/60.01/119.39FPS.
Medium versus High surface detail/depth with High clarity/enhanced bloom measured
95.95/72.69FPS in short samples. High is optional and has a real GPU cost.

The user explicitly said not to test every combination of settings. Core checks
are sufficient; do not start a broad settings matrix. Keep this work in our fork.
Normal saves were hash-verified unchanged. Final title-menu launch uses the prior
campaign-village-ledge save directory, so its existing SinkingShip2 saves remain
available without moving or overwriting them. Campaign progression after the
previous user-triggered flood is still unverified.

## Latest playability checkpoint

Distribution notices: [DISTRIBUTION.md](Docs/RunePort/DISTRIBUTION.md).
Android packaging now includes 47 notice/manifest files and produces companion
notices, corresponding LGPL sources and release hashes. The standalone archive
builds both ARM64 LGPL libraries; replacement/re-signing with a separate key
passes packaging checks. Runtime code is unchanged, and this packaging update
has not been installed on the tablet. Distribute the APK with its companions;
do not treat the private repository URL as public source access. No upstream
submission is authorized. The tablet remains paused for charging/cooling.

User priority: broad campaign playability; defer cosmetic work and speculative
physics fixes.

Latest control addition: [UNDERWATER-CONTROLS.md](Docs/RunePort/UNDERWATER-CONTROLS.md).
Dive now exposes the original C/Duck swim-down input; real touch descent and
Jump ascent pass on the installed update. A short native4x underwater sample
measured119.11 displayed FPS. Ordinary wreck traversal now reaches the original
SinkingShip exit cinematic and loads SinkingShip2 with player control. No world
collision/script fix was needed. Lower-wreck/transition samples were85.67/107.89FPS.
Next: SinkingShip2 actual ruins progression; the isolated test session is paused
at its entry, native4x, health50.

Latest village result: [JOINT-BLOCKING.md](Docs/RunePort/JOINT-BLOCKING.md).
The skinrack incorrectly blocked the hall approach with its whole cylinder.
Rune joint blocking now allows ordinary movement through the passage. Actual
Android pickup, inner-door opening, Ulf training and defeat/alarm naturally
reached SailingShip. Isolated mid-fight save/load and desktop/ARM checks pass.
Native4x samples measured92.65FPS in the weapon room and90.05FPS across
defeat/alarm/transition;120FPS is not sustained. Continue the underwater route.

 See the October24 follow-up in CAMPAIGN-ROUTE.md: nine original
exit/save pairs passed across chapters; Loki2 and actual village hall traversal
were unvalidated at that checkpoint. These are exit fixtures, not solved levels. The floating
EyeCon marker is fixed by using Rune Sprite for runtime drawing. The proposed
two-wall movement change was not deployed after the user cleared the position
with ordinary input.

Campaign traversal in progress: [LEDGE-TRAVERSAL.md](Docs/RunePort/LEDGE-TRAVERSAL.md).
Falling/swimming now call the recovered ledge helper and original GrabEdge
script. A real Android touch route previously stuck at the village water bank
now climbs out and returns to dry walking at native4x. Manual traversal reached
the longhouse approach; the later joint-blocking fix above completes the training fight/alarm and
SailingShip transition. Use the ledger and isolated touch replay to continue.

Latest requested additions: [WORLD-FEATURES.md](Docs/RunePort/WORLD-FEATURES.md).
Environmental audio, optional headphone HRTF, generated normal relief and optional
parallax are available under Clarity → World detail / sound. All new integration
and shaders are our own code; no mod code or mod assets were imported. Existing
OpenAL handles the audio DSP. Maps are generated in memory from the user's game
textures, limited to static Wood/Rock/Brckston surfaces. The ledger records
provenance, comparison controls, performance, evidence and limitations. Parallax
showed a material cost in DeepUnder3 and should remain optional/off. Continue
campaign work with native4x FPS checks; these effects do not establish full
campaign parity or sustained120FPS.

Latest fix: [CAMERA-OCCLUSION.md](Docs/RunePort/CAMERA-OCCLUSION.md). Close-camera
fading now preserves surface depth, hides the body when the camera enters it,
and respects hidden attachment parents. Actual wall movement and native4x GPU
checks pass; a short displayed sample measured119.80FPS. The INI save crash on
bracketed metadata is also fixed; isolated save/load and ARM regressions pass.
Normal saves/preferences are preserved. v0.7.2-camera-fix supersedes the earlier
visual release below. The user's current saved clarity is Medium/16x/Medium,
with Enhanced and upscaling enabled; native4x tests use intent overrides.

Latest visual addition: [CLARITY.md](Docs/RunePort/CLARITY.md). Android now defaults
to Low adaptive sharpening, 16x texture filtering and Low shadow/midtone lift,
with independent controls and an Original comparison in the Clarity menu. These
are separate from bloom/color and preserve native resolution / 4x MSAA. Native
GPU pixel and synchronization checks pass. See the clarity ledger for device
comparison results and the installed build; v0.7.0 below is the earlier release.

Read [PLAYABILITY.md](Docs/RunePort/PLAYABILITY.md). Ordinary Rune skeletons now
use the original world-space PositionOffset; this fixes displaced dwarf mech
geometry and restores damage in both directions. Mech, SnowBeast and goblin
encounters, real touch weapon/food pickup, rope release and isolated save/load
regressions pass. Desktop/ARM placement and mechanics fixtures pass. Short
native4x encounter samples measured119.97FPS, including death/idle states.
SailingShip naturally reaches SinkingShip and releases the player to swimming;
the later UNDERWATER-CONTROLS.md follow-up also verifies SinkingShip → SinkingShip2. Twenty-four later map entries through Asgard
load without script exceptions; most short samples were117–120FPS, with the
waterwheel entry104.09FPS and DwarfMap2 at115.11FPS. TrialPit/THORmap5B longer
opening checks return player control. Full campaign traversal remains incomplete.
Rune also now accepts nearby pawn targets using the original melee-reach rule,
with desktop/ARM VM tests preserving wall/pain/water/distance guards. Further
reachability differences and visual warnings remain documented in PLAYABILITY.md.

## Campaign expansion checkpoint (October 24)

The current source adds original Polyobj rendering/collision/keyed motion, camera
path/event corrections, WaitForRelease/Release, waterline queries, effects-only
StopAllSound, nearest navigation lookup, canvas projection, and native particle/
beam rendering and lifecycle. HelLift falling and brush-surface crashes are fixed.
Read [CAMPAIGN-EXPANSION.md](Docs/RunePort/CAMPAIGN-EXPANSION.md),
[PARTICLES.md](Docs/RunePort/PARTICLES.md), [CAMPAIGN-GAPS.md](Docs/RunePort/CAMPAIGN-GAPS.md)
and [CAMPAIGN-ROUTE.md](Docs/RunePort/CAMPAIGN-ROUTE.md) before continuing.

Desktop and ARM headless fixtures pass. The corrected opening naturally reaches
RagnarVillage2 and restores player control; DeepUnder3 original vine climbing,
stopping and jumping off pass at 60/120 simulation steps. Save/load and original
SinkingShip2 → DeepUnder1Odin → DeepUnder3 exit fixtures still pass. These are bounded
checks, not a complete campaign traversal. HelLift has no suitable clear interval
for the current rope fixture, so that rope case is not validated.

**Latest priority: get the game working.** Further graphics/heat tuning is deferred.
The renderer now omits its unused selection output on Android, fixes dynamic
viewport restoration and depth barriers, and recovers a lost Android Vulkan
surface after HOME/resume. Three resume cycles and native 4x pixel/hit/bloom
validation pass. Read [RENDERER-FIXES.md](Docs/RunePort/RENDERER-FIXES.md).
Short optimized samples reached118FPS, but a longer sample fell to101.59FPS as
available GPU clocks changed. This does not establish sustained120FPS or a
controlled speedup. In-pass resolve and store-discard experiments default off.
Continue campaign progression, enemy mechanics and blockers with native4x checks.

No new game assets or saves belong in Git. [v0.7.0-playability](https://github.com/Mokomis/rune-classic-android/releases/tag/v0.7.0-playability)
is published as a private prerelease, with the installed APK and checksum. Its
source target is `9ae1180b96f0363c0f542eb8533e5b7c2fa9860f`; the package and local
signing key are preserved. GitHub's uploaded-asset digest matches the installed
APK. See `Docs/RunePort/evidence/playability/installed-build.json`.
The tablet is left in a normal icon-launch session, outside isolated test saves.
Latest playability logs are under `Docs/RunePort/evidence/playability/`.

## Current outcome

This is a SurrealEngine adaptation, not decompilation into a complete original C++ source project. It uses Rune's original packages, compiled UnrealScript, textures, sounds, maps and models. The new engine is native ARM64 Android code. It uses SDL2 and Vulkan, without Wine, Box64 or PC emulation.

The signed **Open Rune** APK updates package `org.runeclassic.port` on the rooted **OPPO Pad Mini OPD2515**, Adreno 829. Its files remain independent of DroidDeck. Normal icon launch opens the Open Rune title menu: Continue, New campaign, Load game, Settings and Quit. The pause menu adds Save game; quick save is slot 9 and checkpoint load is slot 10. The combat arena is under Settings → Gameplay → Developer tools. Touch Use/Throw and physical controller input are available; Y or L3 uses items. New campaign/load warns before replacing unsaved progress.

Verified:

- Real GoblinWarrior encounter on Android: original AI acquires/chases/attacks; normal attack input kills it (70→40→10→-20 health), with Ragnar surviving at 60 health. Raised Viking shield protects at 100 health while durability falls 70→7 and breaks; further hits damage/kill Ragnar. Lowered-shield control reaches the Dying state. Read `Docs/RunePort/COMBAT.md` for fixtures, native recovery and limits.

- Native Android headless probe parses Ragnar: 25 mesh variants, 38 joints, 612 sequences, 15,594 frame entries, and SailingShip: 1,904 actors.
- Vulkan rendering on the device: textured world, animated Ragnar and HUD; captured frame inspected.
- VillageRuin enters PlayerWalking and moves about 470 horizontal units with normal W input in a bounded test.
- DM-Hildir gives a hand axe through original game startup. A spawned stool survives the no-attack control and is destroyed after attack input. These tests pass on desktop and Android. The stool uses capsule collision fallback. New direct-script severing fixtures pass; natural melee joint-mask parity remains unverified.
- On-screen Attack registers the same stool hit; before/after screen captures show removal. Movement button and right-side drag look visibly change player/view position. Jump/menu buttons and simultaneous multi-touch are not validated. The Block button is now tested with an equipped shield; see the combat evidence.
- Original DroidDeck configuration/save hashes matched before/after initial device tests.
- Android app relaunch originally failed due to process-global native registrations. The Activity now calls its superclass destruction (which joins the SDL engine thread), then kills only its own process. Multiple launches passed afterward. This is a prototype lifecycle workaround.
- Android display now fills the 2520x1680 landscape surface with upright world/HUD/controls. The renderer pre-rotates its final image into the native swapchain orientation. Actual 90-degree transform is verified; forcing reverse landscape was ignored by this firmware, so the 270-degree branch remains unverified.
- Native-resolution performance improved through corrected BSP span merging, cached class-property lookup, CPU/GPU overlap and mailbox presentation. Short uncapped engine runs reached 164.8 and 165.5 FPS with 4x MSAA. Independently measured presentation reached 120.05 FPS after applying the Rune-only OPPO refresh rule. See `Docs/RunePort/PERFORMANCE.md` for the final release measurement and limitations.
- Original 60-69 FPS results used a broken 1024x768 drawable and are not comparable to native-resolution results.
- Vulkan core and synchronization validation completed 1800-frame runs without reported graphics warnings/errors after fixing the unsupported composite-alpha setting. Android and desktop headless probes pass, plus the 100000-operation BSP coverage oracle and sanitizer checks.
- Stool control survives and attack destroys it with the new renderer. On-screen attack, movement and drag-look were checked again with screenshots.
- Latest desktop build and headless SailingShip regression pass.

## Touch pickup correction

The user found that Use could not pick up weapons/items. SDL emits LControl, but Rune binds Ctrl=Use and leaves LControl empty. Rune now falls back to Ctrl only for an unbound LControl; Right Control/Block and explicit assignments are preserved. Earlier weapon fixtures injected Ctrl directly and missed the Android mismatch. Read `Docs/RunePort/TOUCH-PICKUP.md`; Android interaction checks must tap actual UI buttons.

## Latest user decision and next work

The user requested subtle bloom/color tuning, then a quality upscaler and proper 120 FPS pacing with live comparison. Both are implemented. The first top-right button switches Original/Enhanced; the second switches Native/75% Snapdragon GSR v1. Both persist. The overlay shows engine FPS, target FPS and battery temperature. Read `Docs/RunePort/UPSCALING.md` for the current implementation, measured presentation/thermal results, and validation. `VISUAL-COMPARISON.md` is the previous uncapped release and remains historical evidence. The game HUD is still part of the lower-resolution scene; Android controls are native. The user then asked to continue enemy combat autonomously; the first goblin encounter is now validated. Camera crowding, wider combat, save/load and transitions are now implemented and tested; read `Docs/RunePort/CAMPAIGN.md` and `DYNAMIC-JOINTS.md`. The latest user direction is to prioritize correct displayed FPS at every tested stage using native resolution only; extended heat and dual-resolution testing are not needed.

The user prioritized low FPS and expected 120 FPS. There were two separate bottlenecks: synchronous rendering/presentation and an OPPO hardware refresh restriction. Android reported 120 Hz and no UID override while SurfaceFlinger presentation timestamps and the SDM hardware dump showed 60 Hz. The earlier conclusion that a refresh exception was unnecessary was incorrect.

The existing OppoPilot/Refresh Manager mechanism now holds **only Rune** at 120 Hz: `persist.opdrr.42800e61=3`, applied through `oplusscreenmode` transaction 12 for `org.runeclassic.port`. The property was previously absent/empty. Other refresh properties were compared and unchanged. Original DroidDeck configuration hashes also match. No global refresh, GPU clocks, audio, Wi-Fi or firmware settings were changed. The hook was already installed; no reboot was needed.

Current Android defaults: saved Native/75% GSR quality (Native initially), 4x MSAA, CPU/GPU overlap, AndroidX Swappy 2.1.3 targeting 120 FPS, mailbox presentation when supported, and 120 Hz window/surface requests. Android UI Views request the high refresh category. The manifest identifies the same package as a game; UID 10300, signing identity and Rune's existing refresh entry were preserved. A paced-mailbox short control measured 119.993 displayed FPS with an 8.334 ms p95. Do not infer sustained performance from this alone; the longer results and limitations are in UPSCALING.md. Native measured 119.870 displayed FPS over 185 seconds, and GSR measured 119.878 then 119.891 FPS in consecutive three-minute samples. Native battery rose 38.0→39.5°C; GSR stayed near 38°C over more than six minutes, but its starting PhoneTemp was cooler, so heat savings remain preliminary. `--ei pacing 0` remains an uncapped control, and `--ei mailbox 0` selects FIFO while pacing is on. Do not combine the old sleep-based `fps` cap with Swappy.

Swappy integration details matter: configure auto interval mode *after* initialization; calling before init is a no-op. Its internal semaphore reuse failed modern synchronization validation, so a function-provider presentation bridge consumes its semaphore on the queue and supplies WSI with a per-image semaphore. Preserve this fix and validate swapchain changes. A FIFO+Swappy experiment underperformed on this OPPO even though uncapped FIFO reached 120; mailbox+Swappy is the selected path.

Next work:

1. Continue campaign compatibility beyond the tested opening and SinkingShip2 → DeepUnder1Odin → DeepUnder3 exits. These exits were invoked through original Touch scripts, not reached by a full playthrough.
2. Expand enemy and natural melee limb-hit coverage. Goblin direct limb-damage fixtures, thrown/dropped weapon recovery, and DarkViking damage in both directions pass; this does not establish exact collision parity.
3. Keep measuring actual displayed FPS when adding heavier scenes, enemies or effects. The user explicitly deprioritized heat testing. See CAMPAIGN.md for the latest stage measurements; do not extrapolate them to the entire game.
4. Fractional proxy interpolation/tween continuity, opposite landscape orientation, controllers and wider lifecycle coverage remain.

## Important remaining limitations

- Full campaign compatibility is not established; see CAMPAIGN.md for the tested enemy, save and transition subset. Offline stat/achievement callbacks are functional **session-only** counters; they do not persist or sync with Steam.
- GetJointRot and ApplyJointForce now work, with transient spring/accelerative skeleton dynamics validated numerically on desktop and ARM. Exact original physics parity, moving-platform collision and joint momentum continuity across save/load are not established. Other missing natives must fail by name/stack.
- AnimProxy upper-body pose currently selects integer frames; fractional proxy interpolation and tween continuity remain incomplete. Apparent animation stutter may differ from engine FPS.
- SweepActors is an initial implementation: animated flagged joint boxes, capsule fallback, world occlusion, low/high hit masks and sample cap. Exact native sample/end-point behavior and collision parity remain unverified. Direct script severing tests pass but are not proof of every natural melee hit mask.
- Attachment following and detachment pass transform probes. Throw/drop detachment, settling and normal Use reacquisition pass on Android; complete original scale/orientation and collision parity are not proven.
- Audio initializes, but audible output has not been independently verified.
- Interruptions, controllers, jump/menu and multi-touch need tests. Raised-shield combat and the Block touch button are verified; a bare hand has no shield protection.
- Native gameplay samples measure 118.98–119.68 displayed FPS in combat, the village opening and underwater. The combined save/load/exit fixture has pauses up to 266.72 ms; full-game performance is unproven. End-to-end input latency is unmeasured.

## Source map

- `SurrealEngine/Packages/Engine/Resources/Mesh/USkelModel.*`: Rune resource parser, compressed animation reader, CPU skinning, layered pose and attachment transforms.
- `SurrealEngine/Native/NRune.*`: Rune native bindings, joint queries/look, attach/detach, FrameSweep/SweepActors (including carried shields), ballistic CalcArcVelocity and offline session stats.
- `SurrealEngine/Packages/Engine/Actors/Pawn/UPawn_ReachWalking.cpp`: blocking goal contact counts as reachable; obstacle and vertical checks remain.
- `SurrealEngine/RuneCombat.h`: atomic UI requests for arena/campaign/save/load actions; Engine.cpp consumes it between frames.
- `SurrealEngine/Packages/Engine/Actors/UActor_Animation.cpp`: proxy mesh resolution and FrameNotify dispatch.
- `SurrealEngine/Packages/Engine/Actors/UActor.cpp`: attachment updates after physics.
- `SurrealEngine/Render/VisibleMesh.cpp`, `VisibleActor.cpp`, actor render bounds: Rune display mesh/transforms.
- `SurrealEngine/GameApp.cpp`: headless regression suite, direct launch.
- `SurrealEngine/Engine.cpp`: bounded frame capture, movement/attack/target probes and benchmark timing.
- `SurrealEngine/Render/RenderSubsystem.cpp`: opt-in broad renderer timing.
- `SurrealEngine/RenderDevice/Vulkan/CommandBufferManager.*`: one pending GPU submission, retained command/resource lifetimes, CPU/GPU timing and safe completion before shared descriptor updates.
- `SurrealEngine/RenderDevice/Vulkan/VulkanRenderDevice.*`: alternate vertex/index/upload buffers, presentation pre-rotation and explicit waits before cache/resource destruction.
- `SurrealEngine/RenderDevice/RenderDevice.cpp`: render-scale and MSAA/vsync diagnostics.
- `Tools/RuneValidation/`: BSP coverage oracle and Android presentation-timestamp reader.
- `Android/MainActivity.java`: SDL Activity, asset preparation, touch overlay, persistent quality/effects toggles, battery/FPS display, per-app refresh requests and lifecycle workaround.
- `SurrealGPU/src/androidframepacing.*`: Swappy extension/lifecycle integration and per-image presentation semaphore bridge. `Android/FramePacing.cmake` pins the official library.
- `Thirdparty/sgsr/`: licensed spatial upscaler source and presentation-shader adaptation.
- `Android/MainAndroid.cpp`: SDL_main, private log and resource/config paths.
- `Android/build_apk.py`: manual SDK/JDK packaging and local debug signing; no Gradle required.
- CMake/SurrealWidgets changes: Android SDL2 backend, resource/fonts/file/error portability and shared entry library.

Other compatibility changes include UTF-16 INI loading, case-insensitive package extensions, grouped DynamicLoadObject texture lookup, VM struct temporary initialization and struct-array loading, Rune decal return signature, Canvas lines and Rune TraceTexture index/signature.

## Build, deploy and test

See `Android/README.md` for commands. The repo includes engine dependencies already tracked by upstream, but SDL2 is fetched separately at the pinned commit and Android configure downloads the hash-pinned official Swappy AAR. No game download is provided.

Local continuation workspace (same Mac): `/Users/rwillmore/Documents/Codex/2026-10-23/rune`.

- Engine checkout: `work/SurrealEngine`.
- Local game copy: `work/rune-classic` (System, Meshes, Maps, Textures, Sounds, Music).
- SDL2 checkout: `work/SDL2`.
- Build dirs: `work/SurrealEngine/build` and `build-android`.
- NDK: `/opt/homebrew/share/android-commandlinetools/ndk/27.0.12077973`.
- SDK: `/opt/homebrew/share/android-commandlinetools`.
- JDK: `/opt/homebrew/opt/openjdk@21`.
- Device USB serial: `99cc517a`. Wireless was `192.168.68.51:37547`; rediscover if stale.
- Open Rune assets: `/data/user/0/org.runeclassic.port/files/game`.
- Open Rune log: `/data/user/0/org.runeclassic.port/files/native-run.log`.
- Original installation: `/data/user/0/com.droiddeck.launcher/files/linuxfs/root/.local/share/Steam/steamapps/common/Rune Classic`.

The APK signing key remains local at `build-android/apk/debug.keystore` and is deliberately excluded from GitHub. A fresh build elsewhere generates a different key and cannot update the installed APK using `install -r`. Preserve app data and use the existing key for same-device updates. Do not uninstall the app to work around this without backing up its private data and discussing that step with the user.

## Evidence and recovered scripts

`Docs/RunePort/INVESTIGATION.md` is the longer chronological investigation. Its later sections supersede earlier intermediate milestones. `Docs/RunePort/evidence/` contains retained native pseudocode, REA evidence JSON, package inventories, model/native probes, build/runtime logs and before/after configuration hashes. Failed intermediate logs are retained intentionally; use the final/control logs to assess validated behavior.

Latest performance/validation evidence is listed in `Docs/RunePort/PERFORMANCE.md`. Historical logs below cover earlier milestones:

- `android-device-probe.log`, `android-render-first.log`, `android-walking.log`.
- `android-combat-control.log`, `android-combat-attack.log`, `android-touch-attack.log`.
- `android-fps-walking-baseline.log`, `android-fps-baseline-repeat.log`, `android-fps-refresh120.log`, `android-fps-final.log`.
- `probe-desktop-profile.log`, `probe-desktop-final.log`.

Recovered script text lives in `Tools/RuneRecovery/recovered-scripts/`: 3,015 embedded TextBuffers, 1,265 unique contents, including compatibility-package duplicates. Original defaults remain in compiled package data; recovered text alone is not a rebuildable game project and has not been fully matched to bytecode.

Native pseudocode was obtained with REA and existing Ghidra 12.1.4/Java 21. Evidence IDs and hashes are in the report and retained JSON. Pseudocode is not original compilable source. Recovery scripts use pinned `rea-agents@6.3.0` and a temporary stdio server; they do not edit agent integration configuration.

## Working constraints

Preserve original DroidDeck installation, saves, Punktfunk and OppoPilot settings. Use only the separate prototype for experiments. Prefer per-app changes; do not modify global refresh/root/firmware settings based on guesses. Keep snapshot/rollback/readback for device policy experiments. No reboot/flash/OTA is part of this task.

Keep this repository private and preserve third-party licenses. Do not push AI-authored changes to SurrealEngine upstream; its NO-AI rule requests a separate fork. Do not force-push or commit signing keys, original game assets, local SDKs/toolchains or build outputs. The private release contains the development APK and investigation artifacts.

When reporting progress, distinguish source support, headless probes, actual Android rendered behavior and unverified gameplay. The original game's campaign is not complete merely because a map renders.

### Sequential repeat caveat

After the no-MSAA diagnostic, restoring native 4x MSAA measured 54.375 displayed
FPS in another stationary Hel3a sample. CPU tick increased to 5.923 ms and the
combined GPU scene/resolve/postprocessing interval to 13.958 ms. The earlier
92.250 FPS sample is therefore not a stable sustained result. These sequential
runs do not isolate device state, and the source of this variation is unresolved.
Do not attribute the full difference to antialiasing or advertise a fixed gain.
The latest ARM headless suite passes, including SystemCoords, Core.VSize2D and
hidden-particle assertions.


### 2026-11-07 dual-wield pose correction (deployment pending)
Standing/spinning attacks now sample one coherent full-body clock; recovery mirrors torso and hips together, and a new right strike clears the preceding left-spin mirror recovery. Added regression tests reproduce separate-clock waist/leg mismatch and right-hand mirror carryover. Mac and Windows dual/native combat tests pass; Mac encrypted two-client dual fixture passes with 50ms each-way impairment. ARM64 APK compiled, packaged and signed; live tablet/host not yet restarted (approval pending). Source is in primary; evidence `C:/OpenRune/outputs/dual-pose-20261107/` and controller `OpenRuneArtifacts/DualPoseCoherence-20261107`. Attack wind-ups/damage/block-window/protocol unchanged.
The separate articulated contact-shadow prototype is Mac-only and NOT in this APK. Visible character shadows/courtyard performance remain open. Render-only pose caching was rejected: no meaningful ABBA gain; prototype removed before this APK.

**Deployment hold:** user correctly spotted residual calf skin collapse in the corrected Mac dual animation. `dual-pose-20261107/dual-pose.apk` is WITHHELD; do not install it as a complete fix. Leg joint axes differ between sides; a neutral-reference calibration prototype fixes visible mesh collapse, under qualification in controller `OpenRuneArtifacts/DualPoseResidual-20261107`. No live match has been restarted.

### 2026-11-07 residual dual leg skin fix qualified; deployment pending
User caught remaining distortion in the MAC scene. Calibrated opposite-leg reflection through neutral reference skinning axes; immutable model-owned reference bases replace raw opposite-leg rotations for leg subtrees. New mesh regression fails before (max edge stretch44.5845) and passes after (3.21547;27720 edges). Reviewed full-motion captures of both directions/recovery; prior thin leg strips are absent. Final Mac and Windows dual/native combat tests pass; full encrypted two-client Mac fixture with50ms each-way impairment passes expected state mask7. Test-only loot placement now approaches away from competing drop so real360-degree Use selects the intended item; no pickup gameplay code changed. Matching signed Android `dual-skin.apk` is ready but NOT installed; Windows host/bots/live score unchanged pending restart approval. The earlier `dual-pose.apk` remains WITHHELD/superseded. Evidence: controller `OpenRuneArtifacts/DualPoseResidual-20261107`, Windows `C:/OpenRune/outputs/dual-skin-20261107/`. Shadows and courtyard FPS work remain open; no Android FPS/visual validation claimed from Mac captures.

### 2026-11-07 dual-skin deployed with user approval
Installed `dual-skin.apk` on USB OPPO99cc517a, verified installed base.apk SHA274708c9d78f069e8c938c003217dd4e54e3752bba6dd3d8f03dba5018aaf806; nine saved-game/settings files match byte-for-byte before/after installation. Stopped previous controlled match/recovery tasks, linked main Windows SurrealEngine.exe from qualified source and restarted main scheduled launcher. New live session `C:/OpenRune/outputs/private-botmatch-20261107-1794105273`, hostPID25048: DM-Thorstadt DM, ten live/joined/recent bots, no time/frag limit, Chaos. New private player1 invite copied without logging credentials; tablet joined owned174,actors76 with fresh scores/contact updates and visually verified game screen. Left user controls free; Hardware50%,4xAA preferences preserved. Scenery/character shadow prototype and exact courtyard50FPS diagnosis remain open; no performance improvement claimed from this pose fix. Deployment receipt/controller evidence: `OpenRuneArtifacts/DualPoseResidual-20261107/deployment`.

### 2026-11-08 Windows uncached lighting-buffer bottleneck fixed
Read Docs/RunePort/WINDOWS-LIGHTING-BUFFER-PERFORMANCE.md. CPU triangle preparation was reading uncached host-visible/coherent light buffers (flags6). Windows now prefers HOST_CACHED too (actualflags14); other platforms default unchanged. Same4K/4×AA deterministic walking ABBA19.51→115.77FPS with Crest; waterwheel12.97→33.56FPS. Both optimized repeats in both scenes are pixel-identical to their reference. Clean main Windows build123.84FPS, clean Crest117.59FPS; native4×AA GPU readback/overlap probe passes. Temporary fine profiling removed; only BufferManager.cpp changed in renderer. Flag --render-cached-lighting=0 restores old allocation preference. Evidence C:/OpenRune/outputs/windows-walk-optimization-20261108. Main and isolated Crest builds updated; Crest itself still not merged, no Android/Mac deployment or Git push. Normal user saves/settings preserved.


## November 9: native Crest Android checkpoint and new physics direction

Crest source is now integrated in the primary checkout, including the experimental Android Water rendering choice (restart required). The final signed tablet build is `CrestAndroid-20261108/crest-android-refraction.apk`; installed bytes and original certificate match. See `Docs/RunePort/CREST-NATIVE.md` for the accepted skybox/underwater/refraction fixes and measured native/50% results. Protected normal data/settings remain byte-identical. Do not revert this to an older Crest prototype or retry the rejected packed-foam experiment. No commit/push was requested. Ocean foam improvements are deferred; living-creature breath clouds (not undead) are also recorded as an idea.

The user next requested an overnight character IK/active-ragdoll replacement and explicitly approved **native equivalents in the existing C++/Jolt engine**, not integration/copying of the commercial Unity Final IK/PuppetMaster packages. Preserve prior source and use an isolated worktree for this new work.


## 2026-11-09 - native character IK and active physics

User approved native C++/Jolt equivalents of Final IK/PuppetMaster, not Unity or
commercial RootMotion code. Implemented grounded two-bone foot/ankle IK with
bounded pelvis correction; existing shield/corpse hand IK shares that solver.
Cinematic/Chaos add on-demand upper-body muscles after committed health loss,
and motored full-knockdown recovery. Original physics/fallback retained. Cosmetic
rigs cannot move gameplay bodies, change hit sweeps, damage or the 33 ms block
window. Both original bots and players use the shared paths. Client committed-hit
presentation is life/tick fenced, server grounded flags gate foot IK, and the
interactive client explicitly ticks visual muscles and uses a presentation scope.
No network wire/save format changed. Teleport/model/death/save/level cleanup is
bounded; twelve simultaneous reactions maximum.

Docs: Docs/RunePort/CHARACTER-IK-ACTIVE-PHYSICS.md. Validation entrypoints and
fallback flags are there. Math tests cover 40,000 cases; all 37 roster/skin variants
pass runtime IK and muscles on Windows, Mac and ARM Android, with 12-rig stress.
Existing physics, save/load, corpse and native combat checks pass. Real encrypted
Windows clients at 30 ms each-way latency and a Mac-host/Android-client match
verify actual rendered muscle reactions; Android playground runs at 2520x1680,
100% scale, 4x AA through knockdown/recovery/death/pickup/throw. Normal Android
saves/settings are preserved. See artifact reports for exact hashes and scope;
this is not every-map human playtest or full commercial-package feature parity.

Evidence and current builds: C:/OpenRune/outputs/character-physics-20261109 and
/Users/rwillmore/OpenRuneArtifacts/CharacterPhysics-20261109. Safe isolated source:
C:/OpenRune/work/OpenRune-character-physics-20261109; independent Mac build:
/Users/rwillmore/Developer/OpenRune-character-physics-20261109. Android original
signing certificate is retained. No commits/pushes made for this task. Prior Crest
source and dirty user work preserved. Ocean foam is explicitly deferred in IDEAS;
do not implement it as part of character physics.


## November 9: ceiling recovery and visible hit stagger

Guarded-merged from `OpenRune-ceiling-stagger-20261109`. See `Docs/RunePort/CEILING-RECOVERY-STAGGER.md` for exact behavior, tests and limits. Stalled multiplayer pull-ups now admit ordinary Jump and release into swept falling only when body/torso playback have stopped. Cinematic/Chaos heavy committed hits add a bounded directional pain stagger, two-second shared bash immunity, no damage/wind-up/block-window change. Mac/Windows regressions and 37 character/skin recovery variants pass; Android update installed after approval; ARM ledge/stagger/37-variant checks and installed-APK native 2520x1680/4x combat checks passed. DM-Hildir seven-bot Chaos host was restored via the UI, with all laws and ordinary render preferences preserved; controls handed back. See updated ceiling/stagger document for evidence and limitations. Preserve this restored tablet host. No commit/push. Artifact roots: `/Users/rwillmore/OpenRuneArtifacts/CeilingStagger-20261109`, `C:/OpenRune/outputs/ceiling-stagger-20261109`.


## November 9: deterministic sword counter to kicking leg

See Docs/RunePort/KICK-COUNTER.md. A real committed sword contact with an exposed
kicking leg can sever it; eligible surviving campaign players/NPCs and multiplayer
players/bots hop and bleed, cannot kick, and keep fighting without a forced
knockdown. No RNG, kick slowdown or added damage. Existing Kick law includes the
risk; tactical and multiplayer planners share its injury eligibility. Original
33 ms/two-tick defense window stays intact; original swept exposure is retained
through deferral. All36 roster geometries, real sword timings, campaign player/NPC,
movement, network appearance, save/load and corpse transfer pass on Windows/Mac.
The 3 successes in33 controlled cases are not a probability. Native4x Mac replay
reviewed at2816x1762; this is not every-map human playtesting. RulesRevision35,
dev15/build15 requires matching hosts and clients. Deployment receipts, including
Android if completed, are under OpenRuneArtifacts/KickCounter-20261109. Preserve
Crest/physics/breath changes and normal data. No commit/push authorized.


## November9: Spider Monkeys wall climbing

See Docs/RunePort/SPIDER-MONKEYS.md. New13th Law, bit4096/mask8191; fresh
campaign default4079 leaves it off and still excludes giant leap. Preserve old
saved masks. Original Use on the ground is unchanged: Jump toward a solid visible
BSP wall, then Use to grab; move up/down/sideways; Jump away; Use/Crouch drop.
All travel is swept and tops require a clear safe route. Campaign humanoids and
MP bots plan valid higher exits; bots use ordinary Jump/Use/input, obey the law.
Custom wall IK/gaits were rejected by the user. Retained visuals use original
full-body intropullupA/pullupTest; no new limb posing. Existing global IK restored
unchanged. Rebase authored pelvis travel at Base so the new collider supplies
world travel. RulesRevision36/dev16/build16; matching host/client required.
Climb state uses NativeCombat.flags16, NOT Entity.flags64 (wire extension marker).
Test serialized snapshots, not just direct in-memory installs. Native probes
cover all36 models' clips,432original poses, real BSP movement/top traversal,
network/bot rule behavior and a real campaignNPC completing a climb. Macnative4x
visual evidence and current build/deployment receipts are under controller
OpenRuneArtifacts/SpiderMonkeys-20261109. No commits/pushes or public hosting.


### 2026-11-09 player identity and undead idle follow-up (dev18)

Windows primary now includes persistent human player names with first-join prompts,
64 random Nordic bot names assigned without replacement, overhead names in all
modes and colored team markers that remain when the local Names toggle is Off.
`[BOT]` is scoreboard-only. Small authenticated profile/label Control records keep
names out of snapshot/MatchStatus limits. Native rules38 requires matching hosts
and clients. See Docs/RunePort/PLAYER-NAMES.md and BOT-NAMES.md.

The old chest-only undead correction left authored pelvis/shoulder breathing.
Undead now hold that idle stance and occasionally perform a crooked head turn,
hand twitch or head-back/open-jaw silent scream, staggered by actor/model identity.
Only head/jaw/wrist rotations change; living and non-idle clips stay authored.
Movement/combat/guard yield immediately. Class defaults contain script properties,
not live UPawn native fields: preview eligibility must test UClass first.
See Docs/RunePort/OUTDOOR-BREATH.md and the external UndeadGestures-20261109 report.

Names: Mac native2816x1762/4x TDM names-on/off and DM visuals reviewed; wire/library
checks and Windows real-input first-use/edit/persistence checks pass. Undead: all37
roster/skin choices,702 undead idle samples, living/non-idle exact preservation,
world-space chest stability, proxy/model-swap/corpse/tween checks and all-nine undead
preview gestures pass on Mac. Current final Windows/Android qualification and any
deployment status are recorded in external PlayerNames-20261109 and
UndeadGestures-20261109 receipts. No tablet install, public host, commit or push
was requested/performed for this follow-up. All tests use isolated saves/config.
