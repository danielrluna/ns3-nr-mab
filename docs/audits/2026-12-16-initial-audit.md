# Initial technical audit — 2026-12-16

Static inspection on develop at 7c74228a3a21be8949b1317235e1d202e83ba978.
No build or simulation was performed. This records the original findings.
See the [risk register](../project/RISKS.md) for R01–R14 and the
[environment record](../legacy/ENVIRONMENT.md) for subsequent availability checks.

## Verified repository evidence

Four local commits (1ad05842, 2ca0267c, e2e58c52, 7c74228a) do not establish
complete upstream ancestry. Of 16,134 tracked paths, 12,069 belong to
ScriptsCampaign, 3,697 to src, 148 to examples, 112 to doc and eight to scratch.
The main scenario and its -local variant share a Git blob. Historical material
includes nine build files, 20 Python cache files and two notebook checkpoints.
PlotGraphs and its checkpoint share a blob. The campaign checkpoint may be unique.
All archived nr-energy files matched their counterparts. In nr_plus_mab.tar.gz,
27 entries differed or lacked counterparts, including bwp-manager-algorithm.h.
Preserve archives, ray-tracing inputs, caches and generated jobs pending provenance review.

README.md identifies June 2021 ns-3-dev and mmwave-energy ancestry. VERSION
says 3-dev and RELEASE_NOTES lists 3.34 below development. NR release notes
identify v1.2 dated June 4, 2021. A full upstream diff remains outstanding.
The only CMakeLists.txt, under src/nr-energy, declares LIBNAME nr and links
LTE and internet-apps. Its Waf counterpart declares nr-energy with core,
energy and nr. This is an incomplete migration.

## Scientific implementation

Line references below refer to L0. In scratch/NrMmtc-M3_v7.cc:2349–2397,
BasicEnergySource starts at 1,000,000 J. Uplink UE currents are 45 mA idle
(SleepA), 300 mA data RX, 100 mA control RX and 700 mA TX. The gNB has a
separate model. src/nr/model/nr-spectrum-phy.cc:1010 emits StateWithBwp.
src/nr-energy/helper/nr-energy-helper.cc:114–120 connects multiple PHYs.
src/nr-energy/model/nr-energy.cc:224–245 integrates the prior state as
duration × current × voltage. One state and timestamp serve the model.
The equation has no explicit bandwidth term. IDLE is not evidence of DRX
or distinct sleep modes. Dedicated Waf test sources are absent.

The scenario selects static, random, local MAB, central V1/V2 or Q-learning
paths around lines 1966–1992. LTE eps-bearer.h/.cc and NR BWP policies
include additional NGBR_NRT_METERING identifiers. The 1-4 option constructs
per-UE alternatives. An action index can map to different physical IDs.
bwp-manager-ue.cc:70 and bwp-manager-gnb.cc:96,112 consult bearer mapping.
Traffic selection alone does not establish full NR active-BWP switching.

src/nr/model/bwp-manager-algorithm.cc:608 implements incremental sample
means Q ← Q + (cost − Q)/N and epsilon-greedy minimization. Exploration
uses rand() and divides epsilon by 1.025. Scenario callbacks at lines 431
and 606 compute metrics. V1 averages UE costs, updates a shared table and
broadcasts an index. V2 counts local proposals and selects the largest vote
count. Central V1 reloads epsilon from a global value at callback entry.
No external E2 or xApp operation was demonstrated.

PC stores window energy. EE minimizes energy divided by Mbps. FlowMonitor
matching assumes FlowId = i + 1. Reception duration uses successive last-RX
timestamps. Division precedes the zero-duration check. Zero metrics can skip
learning. Nonstationary traffic may make full-history averages slow to adapt.

## Campaign evidence

Eight identical Python generators, 12 YAML files, eight pickle files,
12,040 shell scripts and one checkpoint were tracked. Each group had 100
distinct RngRun values. Counts below are command occurrences, not verified
completed runs or independent samples.

| Policy | 336 UEs, DScenario1 | 84 UEs, DScenario2 |
|---|---:|---:|
| Fixed | 200 | 200 |
| Local MAB | 3,200 | — |
| Central V1 | 4,800 | 2,400 |
| Central random | 400 | 200 |
| Local random | 400 | — |

The 11,800 commands include Slurm-specific paths and environment modules.
For example, 336-UE central V1 JOB63 Sim_18 uses RngRun 1656998901585964,
30 s, 2.35 GHz, 100 MHz, BwpBand 72 MHz, UmaLos, shadowing off, gNB/UE
26/23 dBm, numerology 0, UL TriggeredReport, 125-byte packets, offered
rates 50000 and 400000, change interval 15 s, ShannonModel, two arms
and epsilon 0.1. Both 0.1 and 0.2 s windows and both PC and EE appear.
Effective values require runtime confirmation.

ScriptsPlot/PlotCampaignScript.py:747–749 uses Student t with n degrees
of freedom and SEM. Absolute paths occur in analysis and jobs. PlotGraphs.ipynb
and SinrStudy.ipynb remain evidence. Python analysis uses PyYAML, NumPy,
SciPy, pandas, Matplotlib, Plotly and Jupyter without a verified version lock.

## Hypotheses and recommendations

Energy attribution, epsilon persistence, central synchronization, missing
traffic, switching overhead and random-stream independence could bias
comparisons. No measured effect size is available. Recover the isolated
baseline before corrections. Follow the [validation plan](../project/ROADMAP.md).
For migration assess QoS/QFI changes from NR-v4.2 onward, separate policies
from scenario callbacks and verify a supported pair against the
[CTTC timeline](https://5g-lena.cttc.es/features/roadmap/). External control
and actual BWP action support remain optional M2 research.
