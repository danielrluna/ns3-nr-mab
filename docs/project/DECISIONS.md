# Research decisions

1. L0 is the immutable historical tag legacy-v1.0. Use its resolved commit for exports. Never repair historical code in place. Historical build metadata is evidence only.
2. Complete L1 before M1. Investigate scientific limitations on the historical stack and justify each correction against the immutable L0 control.
3. Keep each version's results separate. The in-process controller provides no evidence of external E2 interoperability.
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
| L1 (required) | Isolate justified legacy corrections on `legacy/scientific-validation` | Compare each correction with L0 |
| M1 | Port reviewed L1 to modern ns-3 and 5G-LENA | Document compatibility changes and upstream drift |
| M1.1 | Isolate modern scientific corrections | Evaluate each against M1 |
| M2 | Develop contributions agreed with the researcher | Evaluate against M1.1 |
| M3 (optional) | Investigate external O-RAN integration | Evaluate against M2 where applicable |

Record the immutable tag and full commit in each campaign manifest.
Future branch and tag names remain open. This review creates no new tags.

## L0 validation and computational cost — 2026-12-23

Use the successful configuration E build for staged validation. Preserve
the 21-cell topology for historical reproduction. M3_v7 and its variants
require explicit authorization even for short runs or few UEs. Authorize
campaigns separately. Follow AGENTS.md for resource checks and monitoring.
Prefer separate small functional cases. Plan large workloads only after
measuring costs and confirming infrastructure availability.

## Scientific attribution and L0 closure — 2026-12-23

Preserving the source, pinned runtime evidence and build procedure makes it
possible to generate a historical behavioral reference on demand. Controlled
algorithm runs are intended to detect migration regressions. Defer them until
a comparison requires them. They are not a condition of L0 closure. No measured
historical baseline, working policy or numerical equivalence is implied.

Maintain separate change records for compatibility adaptations, upstream
evolution, methodological corrections and new contributions. Channel and
propagation changes, schedulers, energy accounting, the MAB port, RNG stream
assignment and BWP/QoS evolution can all change performance. Document any
unavoidable behavioral change in M1 and avoid silent fixes. Isolate each
M1.1 correction with a rationale, test, before/after comparison and uncertainty.
Do not select M2 proposals before discussion with the researcher.

| Contrast | Intended attribution |
|---|---|
| L0 vs L1 | Isolated historical scientific corrections |
| L1 vs M1 | Modernization and porting effects at matched scientific behavior |
| L0 vs M1 | Combined correction and migration effects, with L1 as the intermediate control |
| M1 vs M1.1 | Scientific and methodological corrections |
| M1.1 vs M2 | New scientific contributions |
| M2 vs M3, if applicable | External control integration |

Hold other experimental variables fixed or explicitly control them by design.
Record traffic, topology, radio resources, policy parameters, channel, seeds,
streams, observation windows, builds and runtime conditions. Identical seeds
do not guarantee matched draws across versions. Use component comparisons,
replications and predeclared tolerances. Report residual confounding before
making causal claims. A combined version contrast cannot identify which of
several simultaneous changes caused a difference.

Energy validation remains a paper priority. Develop analytical oracles and
unit tests in M1 and use them for analytical and experimental validation in
M1.1. Check PHY state power, transitions, elapsed and final intervals,
multiple BWPs and simultaneous states, residual versus cumulative energy,
bandwidth dependence, switching delay and energy, dimensional consistency
and justified legacy comparisons. Keep R12 and the other scientific risks open.

## L0 release and required L1 planning

The annotated legacy-v1.1 tag marks the L0 tooling release at 6dbf3528.
develop advanced to that commit and legacy/scientific-validation branched
from it. This decision supersedes the optional L1 path. Preserve the
legacy-v1.0 source and L0 evidence. Keep the historical container helpers
pinned to L0. Record the future L1 revision separately for every comparison.
The current change covers planning only. No scientific work was started.
