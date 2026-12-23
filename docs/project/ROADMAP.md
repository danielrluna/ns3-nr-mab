# Scientific roadmap

| Version | Scope | Evidence and boundaries |
|---|---|---|
| L0 — Historical Legacy Implementation | Preserve June 2021 ns-3-dev, 5G-LENA NR-v1.2 and original science with a reconstructed container | Source tag, E build, inventory and documented usage. Behavioral reference runs may follow on demand. |
| L1 — Corrected Legacy Implementation (Required) | Investigate scientific limitations on the historical stack and correct confirmed issues before migration | Document evidence, isolate each correction and compare against L0. Review L1 before starting M1. |
| M1 — Modernized Historical Implementation | Select a compatible modern ns-3/5G-LENA pair. Port reviewed L1 to CMake and adapt APIs for energy, BWP management, MAB, reference policies and M3_v7 | Preserve reviewed behavior and retain L0 as the original control. Build analytical and unit test infrastructure. Track upstream changes and identify migration regressions. |
| M1.1 — Scientifically Corrected Modern Implementation | Address audit findings, validate energy analytically and experimentally, review randomness, metrics, controller synchronization and BWP selection | Document and evaluate each correction separately |
| M2 — New Scientific Contributions | Agree on proposals with the researcher for the final article | Compare with earlier versions, run authorized campaigns and produce statistical analyses and reproducible results |
| M3 — External O-RAN Integration (Optional) | Investigate external Near-RT RIC, E2 and potential xApps | Evaluate technical and experimental feasibility, latency and overhead |

The primary path is L0 → L1 → M1 → M1.1 → M2. Follow the
[controlled contrasts](DECISIONS.md) and preserve dated audits. No
migration or experimental campaign is part of L0 closure.

## Validation design

For future authorized validation in separate functional fixtures, start with one UE and one BWP. Check energy against the analytical sum of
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

## L0 preservation checkpoint — 2026-12-23

The E build and Phase 1.4.1 inventory are complete. Preserve the proposed
1.4.2 checks for a future need. No execution is required for closure.
The expensive 21-cell topology must remain intact for historical runs.
Every such scenario or variant requires explicit authorization.
