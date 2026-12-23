# Research decisions

1. L0 is the immutable historical tag legacy-v1.0. Use its resolved commit for exports. Never repair historical code in place. Historical build metadata is evidence only.
2. L1 contains individually validated scientific corrections on the legacy stack. M1 migrates to modern ns-3 and 5G-LENA. Compare L1 with L0 to isolate corrections and M1 with L1 to isolate migration effects. Report all three separately.
3. Reserve M2 for a possible external O-RAN Near-RT RIC. The in-process controller alone does not establish E2 interoperability.
4. Prefer rootless Podman for local recovery. Keep the host toolchain intact. Use Focal as a candidate based on compiler availability. The original OS is unknown. Restrict obsolete software to isolated reproduction.
5. Preserve all original campaign scripts, seeds, notebooks, archives and caches until provenance and regeneration are established. Never infer completed runs from commands.
6. Set acceptance tolerances before definitive comparisons, informed by baseline variability. Record failed and excluded runs with reasons. No automatic acceptance from successful compilation.

## Approved branch and tag strategy — 2026-12-23

Keep stable releases on `main` and use `develop` for integration. Work on
dedicated branches. Integration requires separate authorization. Preserve
published history and never move a scientific tag.

| Version | Branch purpose | Scientific reference |
|---|---|---|
| L0 | `legacy/reproduction` holds recovery instructions and tooling | Export only `legacy-v1.0` at `7c74228a3a21be8949b1317235e1d202e83ba978` |
| L1 | Isolate legacy corrections on dedicated branches | Tag the validated corrections after comparison with L0 |
| M1 | Port the validated L1 behavior on a separate migration branch | Tag the validated modern implementation after comparison with L1 |
| M2 (optional) | Isolate external Near-RT RIC integration from M1 | Tag separately if implemented and validated against M1 |

Record the immutable tag and full commit in each campaign manifest.
Future branch and tag names remain open. This review creates no new tags.

## L0 validation and computational cost — 2026-12-23

Use the successful configuration E build for staged validation. Preserve
the 21-cell topology for historical reproduction. M3_v7 and its variants
require explicit authorization even for short runs or few UEs. Authorize
campaigns separately. Follow AGENTS.md for resource checks and monitoring.
Prefer separate small functional cases. Plan large workloads only after
measuring costs and confirming infrastructure availability.
