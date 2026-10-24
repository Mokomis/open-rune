# Campaign playability checkpoint — October 24, 2026

## Skeleton placement and dwarf mech combat

The original `USkelModel::SetAnimFrame` adds the serialized PositionOffset to
actor Location and PrePivot before applying actor/model rotations and DrawScale.
See `evidence/Engine.SetAnimFrame.cpp:114–138` and
`evidence/Engine.SkelModelSerialize.cpp:28–33`. The retained REA evidence IDs are
`ev_304592576f3bf480a9e7918feb99a4ed47b908ce9e28210f310e29553d8ee540` and
`ev_f1b299bb1ebb695ff453426f0e19c73a9b4e43aba3ab29d467b7aee775a7df90`.
These identify the original placement independently of the internal FCoords
sign convention, because PositionOffset and Location are in the same sum.

The adapter previously used UEViewer's rotated, negated mesh-origin convention
for ordinary actors. MechaDwarf's (0,0,-50) offset consequently displaced its
body sideways and left its hands too high. Its AI and attack callbacks ran,
but repeated arena encounters produced no damage in either direction.

`GetRuneMeshToWorld` now applies the original world-space offset consistently
for rendering, joint queries, attached-child placement, joint collision and
exact-frame weapon sweeps. Carried items retain their existing local conversion
inside the corrected parent joint frame. Generic meshes retain their transform.
Root conjugation and joint decoding are unchanged; this does not establish
complete original skeleton or carried-item parity.

The mech's Idle geometry changed from Z=1.353..93.702 to -48.647..43.702
relative to its actor; its collision half-height is47. The torso's erroneous
~50-unit sideways displacement is also removed. Stored frame bounds are
reported for diagnosis, not used as an exact animation oracle.

Device encounters use DM-Hildir PlayerStart2, seed1, 180 frames of ordinary
forward input and repeated ordinary axe attacks, without health restoration:

| Enemy | Enemy health | Player minimum health | Short displayed FPS |
| --- | --- | --- | --- |
| DwarfMech | 150 →120 | -5 | 119.97 |
| SnowBeast | 300 →60 | -5 | 119.97 |
| GoblinWarrior | 70 →-20 | 60 | 119.97 |

All completed1800 frames at2520×1680 and4x MSAA, Original mode, with no script or
native errors. The SurfaceFlinger samples include the end of attacks and the
resulting death/idle states; they do not prove sustained combat120FPS. Hardware
refresh was120Hz. The tablet was plugged in. These are spawned encounter
fixtures, not campaign encounter completion. StoneGuard's9999health and refusal
to take body damage are original script behavior; its lack of attacks in the
initial arena still needs a suitable encounter before drawing conclusions.

Desktop and ARM headless integration checks pass, including model-placement
invariance under three actor rotations/two scales, joint attachment/detachment,
springs/accelerators, original camera/wait/water helpers, Polyobj motion and
particle callbacks. Android DeepUnder3 rope climbing/release and isolated
save/exit/reload fixtures also pass after the change. Actual Android screen taps
recover a thrown axe and consume food; those tests also use native4x.

Evidence: `evidence/playability/enemy-transform-fixed/`,
`transform-touch-pickup/`, `transform-campaign-regression/`,
`combat-transform-headless.log`, and `combat-transform-arm.log`.
`mech-before-results.json` records the same seed/start/approach before correction.

## Natural ship progression

The original SailingShip camera/boat sequence reaches SinkingShip without
skipping, triggering an exit manually, or teleporting the player. Each map loads
once; SinkingShip enters PlayerSwimming and releases its cinematic camera.
Real Forward/Jump touch input visibly changes the player's position afterward.
The timed observer initially expired shortly before the exit; continuing the
same process recorded the natural transition. That first timeout was not a game
crash or a successful complete run.

Native4x displayed samples were116.91FPS at the ship entry and118.80FPS around
the transition/swimming. Full surfacing and the SinkingShip →SinkingShip2 exit
remain unverified. See `evidence/playability/ship-progression.json` and its
retained logs/screenshots. Previously verified RagnarVillage →RagnarVillage2
also remains a natural cinematic transition; the intervening village alarm
sequence has not been demonstrated end to end.

## Remaining campaign scope

Short entry checks load maps, execute their opening scripts and measure displayed
frames. They do not prove enemy encounters, puzzles, exits, save/load in each
level, or completion of the full campaign. The route checklist remains the
source of those outstanding traversal requirements. Continue gameplay blockers
before further graphics tuning, keeping native4x for device tests.
