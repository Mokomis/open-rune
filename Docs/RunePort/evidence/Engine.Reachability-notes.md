# Original Rune pawn reachability dispatch

Read-only static recovery, October 24, 2026. Engine.dll SHA-256 `41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0`. REA 6.3.0 / Ghidra 12.1.4. Owned session closed; no engine source or tablet changes. Reproducer: `Tools/RuneRecovery/reachability_native.py` with `RUNE_GAME_ROOT` and `RUNE_ANALYSIS_DIR` environment variables.

| Function | Export | Body | Evidence |
| --- | --- | --- | --- |
| actorReachable | 0x10301f1e | 0x103b5bb0 | ev_9b1e2cc876e4caf0fac93c391a23127e18f9c396bc8282ed2fc06c8138b4fb5b |
| Reachable | 0x10302d4c | 0x103b59c0 | ev_4f789fd021e81f82805de119688212c314040e582ff1e14ce6bc7cc8a5f7765c |
| pointReachable | 0x10302185 | 0x103b6220 | ev_343d72b4c851a4ab24ac117c01f3470fe9c8d3953c2c064df7595063412dce55 |
| walkReachable | 0x103043db | 0x103b3f30 | ev_e9f95feeff1c20ab0371507c018c2d363d7f3d1ed60be43325c17f79cbf536a0 |

## Reachable dispatch

The caller's current Region.Zone water flag takes priority over Physics: in water, call swimReachable with initial reach flags zero. Outside water, Walking(1) and Swimming(3) try walkReachable; if that returns zero, try jumpReachable. Flying(4) calls flyReachable. Every other mode returns zero, including None(0), Falling(2), Interpolating(8), and Spider(10). This is not evidence for treating None as Walking. Physics numbers are independently confirmed by recovered Engine/Actor.uc EPhysics.

## actorReachable checks and nearby-pawn shortcut

Order in retained pseudocode:

1. Null target returns zero. Compute full 3D squared distance.
2. For pawn targets, reject their FootRegion pain zone if its DamageType differs from the caller's ReducedDamageType. For non-pawn targets outside the editor, reject distance greater than 800 and mismatching target Region pain zone. The editor bypass only surrounds the non-pawn branch.
3. Reject a target in water if the caller lacks bCanSwim. This check is independent of the caller's current zone or Physics.
4. If the second native argument is zero, trace from caller Location plus BaseEyeHeight to target Location. Reject unless the trace is unobstructed or its hit actor is the target. The argument controls skipping this trace; no navigation-reachspec scan appears in this original function.
5. If the target is a pawn, return one when full 3D distance is at most `self.CollisionRadius + min(self.MeleeRange, 1.5*self.CollisionRadius) + target.CollisionRadius`. This happens before destination placement and Reachable dispatch. There is no Physics or bCanWalk requirement in this shortcut.
6. Otherwise prepare the destination and call Reachable. The placement virtual call can adjust the destination if successful and then restores the caller; its failure does not directly return zero here.

Field identification for the shortcut: radii are actor+0x1f0. Pawn+0x468 is MeleeRange, consistent with the recovered Pawn.uc sequence after FootRegion(+0x424), HeadRegion(+0x430), MoveTimer(+0x43c), MoveTarget(+0x440), FaceTarget(+0x444), Destination(+0x448), Focus(+0x454), DesiredSpeed(+0x460), MaxDesiredSpeed(+0x464). Native pseudocode has decompiler pointer/float type artifacts; these are numerical float operations.

The current port lacks the nearby-pawn shortcut; its unsupported-physics log therefore can occur where the original returned success before dispatch. Conversely, for a distant or non-pawn target, a dry PHYS_None rejection agrees with the original. In-water dispatch also differs from the port's Physics-only switch.

## Script consequence and limits

Recovered RuneI/ScriptPawn.uc:2320 and RuneI/RunePlayer.uc:5635 ContinueScripting gate MoveToward(OrderObject) and ExecuteScriptPoint on actorReachable. False tries FindBestPathToward; failure there enters a one-second sleep/retry loop. Therefore a wrong reachability result can block progression. However, None itself is unsupported on dry ground in the original, so campaign log messages alone do not establish an engine defect. Runtime caller state, target type, distance, zone, and fallback outcome remain needed. MoveTo/MoveToward native implementations themselves do not call ActorReachable.

This investigation establishes static dispatch and early-return behavior, not complete movement parity or the root cause of TrialPit/THORmap5B logs. No original-game runtime comparison was performed.
