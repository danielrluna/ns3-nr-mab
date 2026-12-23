# Recovery and validation roadmap

| Stage | Work | Evidence required to advance |
|---|---|---|
| 0 Preservation | Verify L0 tag and inventory historical inputs | Full commit, unchanged tracked inputs, archive inventory and provenance gaps recorded |
| 1 Recovery | Provision storage and rootless engine, build image and configure a clean export offline | Image ID, package manifest, compiler and Python versions, Waf configuration, clean build, tests and one small scenario with expected traces |
| 2 L0 baseline | Repeat deterministic tests, then historical subsets | Repeated run manifests and outputs, documented disagreements with any recovered historical data |
| 3 Upstream comparison | Locate June 2021 ns-3-dev and NR-v1.2 source revisions | Per-module differences, patches, confidence in upstream identity and unresolved differences |
| 4 L1 | Isolate one correction at a time | Regression tests, paired L0 comparisons, uncertainty and rationale for every change |
| 5 M1 | Verify an official compatible pair, then port energy, metrics, policies, BWP management and mMTC incrementally | Upstream tests, module tests and L1 comparisons separating PHY, QoS and scheduler changes |
| 6 Paper | Run approved campaigns and regenerate figures | Archived raw data, analysis environment, independent replications, confidence intervals and provenance |
| Optional M2 | Assess LORI, E2 telemetry, control and xApp support | Demonstrated external control, measured latency, overhead and explicit control semantics |

## Validation design

Start with one UE and one BWP. Check energy against the analytical sum of
voltage × state current × duration, including the last interval. Repeat with
two BWPs, prescribed switches, overlapping states and no traffic. Verify
application bytes, flow mapping, actual PHY use and transition timing.
Then use a few UEs with fixed, random, local MAB, central V1 and V2 policies.
Replay known costs and check action counts, ties, epsilon history and window
membership. Repeat identical seeds and vary runs independently. Only then
consider historical 84 and 336 UE cases. Full campaigns require separate approval.

Record commit, image digest, package versions, flags, exact command and resolved
parameters, seed, run, streams, UE count, traffic, BWP list, policy, epsilon,
windows, energy settings, duration, exit status and output checksums per run.
Compare joules, watts, bit/J, J/bit, throughput, delivery, loss, latency,
switch counts, dwell time, action frequencies, cumulative cost, convergence
and Jain fairness. Use paired differences where pairing is justified. Use
independent runs for inference and document sample size, exclusions and
predeclared tolerances. Retain legacy metrics alongside conventional units.

## Recovery checkpoint — 2026-12-23

Phases 1.1–1.3 completed the environment, configuration comparison and
full L0 build. Next inventory tests (1.4.1), then review a small subset
for separately authorized execution (1.4.2). R12 remains open. Reduced
cases are functional checks only. Preserve all 21 cells for historical
reproduction. Neither the scenario nor its variants may run automatically.
