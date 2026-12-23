# L0 scientific risk register

All sixteen risks remain open. Observations describe source or repository evidence.
Potential consequences require measurement. Priorities guide investigation.

| ID | Priority | Evidence and uncertainty | Recommended closure test |
|---|---|---|---|
| R01 | High | VERSION says 3-dev. Exact upstream commit unknown. | Compare candidate trees and archive reproducible diffs. |
| R02 | High | Trial E matches 2022 global flags and modules. Python probes differ. Original OS and cluster packages remain unknown. | Phase 1.3 flags and loader checks passed. Compare controlled runs after regression tests. |
| R03 | Critical | Policies use C rand(), outside ns-3 RngRun control. Replication dependence is possible. | Trace exploration across repeated and varied runs, then evaluate assigned streams in M1.1. |
| R04 | Critical | V1 rereads epsilon locally. Local agents retain state. Persistent decay may differ. | Trace epsilon before and after forced exploration across callbacks. |
| R05 | Critical | Several PHYs feed one state and clock. Energy attribution may mix BWPs. | Replay staggered and simultaneous transitions, check totals and attribution. |
| R06 | Critical | PC uses joules and EE cost uses energy divided by throughput. | Compare equal and unequal windows against W and bit/J. |
| R07 | High | FlowId is compared with UE index plus one. | Reorder flows and match classifier tuples to UEs. |
| R08 | High | Central counters depend on valid metrics. Windows may mix or stall. | Log unique participants and timestamps under intermittent traffic. |
| R09 | High | Repeated command options include PC and EE in one invocation. | Compare ordered arguments with runtime values and YAML. |
| R10 | Medium | Slurm scripts and plotting paths reference historical home directories. | Replay one job in independent directories and compare inputs. |
| R11 | Medium | Plotting passes n degrees of freedom to Student t. | Compare with n−1 for independent samples and document exclusions. |
| R12 | High | Phase 1.3 linked nr-energy-test without test objects or defined dynamic symbols. Phase 1.4.1 found zero registered nr-energy suites. | Develop analytical checks in M1 and validate the model in M1.1. |
| R13 | High | No explicit switch cost found in the examined energy path. Other effects remain uncertain. | Inspect RF, signaling, PHY activation, delay, HARQ and RLC traces. |
| R14 | High | A complete raw dataset was not located in the checkout. | Recover external outputs and verify checksums, successful jobs and figure provenance. |
| R15 | High | The 21-cell M3_v7 topology carries high computational cost even for short runs. Wall time and memory are unmeasured. | Require explicit authorization and resource limits. Characterize cost before planning campaigns. |
| R16 | High | M3_v7 learning candidates 1 and 2 share a center frequency expression despite different lower edges (lines 1644–1656). Physical impact unknown. | Record actual PHY mapping and frequency bounds in M1 fixtures. Evaluate any correction separately in M1.1. |

All entries remain open after the L0 handoff. L1 must assess scientific limitations on the historical stack before migration. Document residual risks and distinguish later modern validation from the L1 evidence. The inventory also found
no dedicated FlowMonitor suite. Address measurement gaps with M1 fixtures
and M1.1 validation. Operational closure does not certify scientific results.
