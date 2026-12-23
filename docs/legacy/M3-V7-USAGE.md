# NrMmtc-M3_v7 reference for L0

**High cost even with few UEs or a short simulated duration.** One hexagonal
ring around a central site gives seven sites with three sectors each, or
21 cells. Do not use this executable or its variants for routine checks.
The [quickstart](QUICKSTART.md) describes authorization, monitoring and
the isolated output directory. No scenario commands were executed for
this guide. All parameters, outputs and examples below are source evidence,
not experimental results.

## Reading the interface

See [the scenario](../../scratch/NrMmtc-M3_v7.cc) at legacy-v1.0.
GlobalValue declarations are at lines 144–195, main defaults at 1057–1138,
command bindings at 1140–1250, and parsing and ConfigStore at 1252–1284.
Names are case sensitive. Use one quoted shell word per `--name=value`.
Boolean examples use 0 and 1. u16 and u32 denote unsigned 16- and 32-bit
integers. Type limits alone do not establish viable model configurations.
Unless a checker is noted, ranges below are intended inputs or observed
branches. Do not infer support for arbitrary combinations.

### Topology, channel and radio

| Argument | Type and default | Units, choices and behavior |
|---|---|---|
| `ueNumScenario` | unsigned int 4 | Total terminals passed to SetUtNumber despite per-gNB help text. Use positive counts. Campaigns use 84 or 336. |
| `Isd` | double 0 | m. Positive overrides scenario spacing. UMa/UMi/RMa defaults are 1732/500/7000 m in scenario-parameters.cc. |
| `scenario` | string UmaLos | Uma, UmaLos, UmaNlos, Umi, UmiLos, UmiNlos, Rma, RmaLos, RmaNlos. UMi uses street canyon. Unsupported names abort. |
| `CellCenterPos` | bool 0 | 0 uses CreateScenarioGnbCenter, 1 uses CreateScenario. |
| `Shadowing` | bool 0 | Channel shadowing switch. |
| `ChannelUpdate` | bool 0 | 0 disables periodic channel updates, 1 sets 100 ms. |
| `centralFrequencyBand` | double 2350000000 | Hz, center of the operation band. |
| `bandwidthBand` | double 100000000 | Hz, positive total band and carrier width. Also used for gNB power scaling. |
| `BwpConfiguration` | u16 1 | Static layout branches 1, 2, 3 or 4. No generic fallback. |
| `BwpBand` | double 72000000 | Hz. Per-part width for static layouts, full candidate span for learning. Check occupied width against the carrier. |
| `numerology` | u16 0 | Applied to gNB PHY per BWP. Spacing is 15000 × 2^μ Hz. Only 0 observed in the reviewed campaign commands. |
| `pattern` | string, 14 flexible slots | Literal `F\|F\|F\|F\|F\|F\|F\|F\|F\|F\|F\|F\|F\|F\|`. TDD slot tokens DL, UL, S, F. Invalid tokens abort. Campaigns use ten F slots. |
| `totalTxPower` | double 26 | dBm, gNB total. Per-BWP setting adds 10 log10(BWP width / band width). |
| `totalUePower` | double 23 | dBm setting per UE PHY. UL power control is enabled. |
| `DowntiltAngleDegree` | double 0 | Degrees, converted to radians for gNB array downtilt. |
| `BearingAngleTilt` | double −30 | Degrees added to the sector bearing. |
| `NumElementsAntennaGnb` | u16 2 | Positive row and column count, giving a 2 × 2 default. UE array is 1 × 1. |
| `AmcModel` | string ShannonModel | ErrorModel selects error-based AMC for both directions. Other values follow ShannonModel. |
| `errorModel` | string ns3::NrEesmCcT1 | Registered NR error model TypeId for both directions. |
| `useFixedMcs` | bool 0 | 1 fixes UL and DL MCS at 0. Scheduler is NrMacSchedulerTdmaPF. |
| `UlpcTs` | string TS38.213 | TS38.213 or TS36.213 in NrUePowerControl. |
| `UlpcP0` | int −70 | Nominal PUSCH power in dBm, checker −126 to 24. Campaigns use −80. |
| `UlpcAlpha` | double 0.7 | Fractional compensation. Intended values 0, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1. SetAlpha switches on the integer conversion of ten times the value. |

### Timing, traffic and randomness

| Argument | Type and default | Units, choices and behavior |
|---|---|---|
| `simTime` | double 1 | Seconds. Applications start at 0.4 s and stop at simTime. Simulator stop is simTime + 0.4 s. Use more than 0.4 s for a positive application interval. |
| `UlMode` | bool 1 | 1 uplink to remote host, 0 downlink to UEs. |
| `TrafficModel` | string TriggeredReport | UL TriggeredReport uses OnOff UDP. RegularReport uses a periodic UDP client. DL has a separate OnOff path. |
| `PacketSize` | u32 125 | Bytes. Regular UDP client checker 12–65507. The per-cell window calculation still uses 125 bytes. |
| `interval` | double 60 | Positive seconds between regular UL reports. |
| `TxOffered` | string `50000\|400000\|` | Nominal bit/s labels. Include the final pipe and quote the whole word. Parser consumes only terminated fields and indexes element zero unconditionally. |
| `RandomDataRate` | bool 1 | Schedule OffTime changes. Disable for RegularReport because its UDP client lacks the OnOff attribute. |
| `Interval2ChangeRate` | double 15 | Seconds. Must be positive when enabled or the scheduling loop may never terminate. |
| `window` | double 0.1 | Positive seconds for receive binning, separate from control and measurement intervals. |
| `RngSeed` | u32 1 | ns-3 global seed. Use a legal nonzero stream seed. |
| `RngRun` | uint64 1 | ns-3 run/substream number. Record both RNG values and stream assignments. |

The [seed manager](../../src/core/model/rng-seed-manager.cc) defines the
RNG globals. Traffic changes and learning also call C rand(), outside this
control. Different RngRun values alone do not prove independent replications.

Triggered UL uses a 500 kb/s OnOff setting with 1 ms on periods. The
first rate label selects the initial exponential off-time mean. Labels
50000, 100000, 200000, 300000, 400000 and 500000 map to 0.012, 0.005,
0.002, 0.001, 0.0005 and 0.00025 seconds respectively. Other labels fall
back to 0.00025 with a tuning message. With two entries the change callback
selects the second. Otherwise it picks a random index for the clients.
These labels do not establish achieved throughput. The DL branch sets an
individual start of 0.5 s before the common container start call at 0.4 s.
Inspect actual events when comparing directions.

### BWP control and cost functions

| Argument | Type and default | Meaning and constraints |
|---|---|---|
| `RlOn` | bool 0 | Master selector for learning managers. Keep algorithm flags off for static mode. |
| `RlCentral` | bool 0 | 0 local, 1 centralized in-process coordination. |
| `MabOn` | bool 0 | Local MAB or central V1. Also required for the random comparison. |
| `MabOnV2` | bool 0 | Central V2 voting path. Set RlOn and RlCentral and clear MabOn. |
| `QlOn` | bool 0 | Separate local Q-learning branch. Do not mix with MAB flags. |
| `RandomSwitch` | bool 0 | Choose random actions on local or central V1 paths. |
| `SwitchBwpIds` | string 1-4 | Special two-action layout. Other strings take the four-group branch, not a literal arbitrary ID list. Static mode replaces it internally. |
| `Na` | u16 2 | Action count. Match the generated choices, 2 or 4. Zero is unsafe. |
| `Epsilon` | double 0.01 | Exploration probability, intended 0–1. No scenario range guard. |
| `RlWindow` | double 0.1 | Positive seconds between eligible learning updates. |
| `MetricWindow` | double 0.2 | Positive seconds between eligible metric updates. Energy callbacks drive both windows. |
| `kpi` | string EE | Exact EE selects reciprocal throughput per energy. PC selects window energy. Other strings also fall through to PC. |

The layout branch uses MabOn, MabOnV2 or QlOn independently of RlOn.
In static mode one to four parts are assigned through bearer groups by
UE index. Use one BWP for a single fixed part. The learning layout creates
ten candidate IDs across four alternatives spanning BwpBand, split into
groups {0}, {1,2}, {3,4,5}, {6,7,8,9}. With 1-4 each UE chooses between
0 and one ID in the last group. The other branch assigns one choice from
each group. An action index can denote different physical IDs at different
UEs. Bearer mapping does not prove an exclusive active PHY switch.

One historical inconsistency matters for migration. Lines 1644 and 1653
compute identical center frequencies for candidates 1 and 2 although
candidate 2 starts at candidate 1's upper edge. This observation is specific
to the learning layout. Its physical impact has not been measured. Preserve
the original input in L0 and track any correction separately.

| Policy | RlOn | RlCentral | MabOn | MabOnV2 | RandomSwitch | QlOn |
|---|---|---|---|---|---|---|
| Static | 0 | 0 | 0 | 0 | 0 | 0 |
| Local random | 1 | 0 | 1 | 0 | 1 | 0 |
| Central random | 1 | 1 | 1 | 0 | 1 | 0 |
| Local MAB | 1 | 0 | 1 | 0 | 0 | 0 |
| Central V1 | 1 | 1 | 1 | 0 | 0 | 0 |
| Central V2 | 1 | 1 | 0 | 1 | 0 | 0 |
| Local Q-learning branch | 1 | 0 | 0 | 0 | 0 | 1 |

The [BWP policies](../../src/nr/model/bwp-manager-algorithm.cc) and
scenario callbacks implement incremental mean costs and epsilon-greedy
minimization. V1 aggregates costs and broadcasts an action. V2 counts local
proposals. V1 rereads epsilon, so decay persistence differs from local
state. Guard against stale metrics and incomplete participation in analysis.

The scenario configures 1,000,000 J sources at 1 V. UL UE overrides set
SleepA, RxCurrentA, RxCTRLCurrentA and TxCurrentA to 0.045, 0.300, 0.100
and 0.700 A. PC stores joules per window, not watts. EE minimizes energy
divided by throughput in Mbps, not conventional bit/J. Flow matching assumes
FlowId = UE index + 1. Check zero duration, missing packets, window lengths
and overlapping PHY states before interpreting a trace. See the
[risk register](../project/RISKS.md).

### Output and diagnostics

| Argument | Type and default | Use |
|---|---|---|
| `logging` | bool 0 | Enables extra component logging. Availability of all historical names is untested. |
| `RemMode` | bool 0 | Additional radio environment map work. Keep disabled for ordinary traffic runs. |
| `remBwpId` | u16 0 | Valid zero-based BWP index for the map. |
| `simTag` | string default | Prefix component for the REM tag. Does not rename the two flow reports. |
| `outputDir` | string ./ | Primary flow report directory. Use a relative path in the wrapper. |
| `outputDir2` | string Results/ | Secondary copies. Use a distinct relative directory. |

Within a new run's data directory, the following are expected from source
inspection. Stream creation may depend on traffic, direction or callbacks.

- DL_Results.txt and UL_Results.txt contain comma-separated FlowMonitor
  statistics. Copies are attempted under Results/ by default. Check both
  copies and exit status before analysis.
- TxSentTrace.txt tracks the first UL terminal's OnOff transmissions.
  RxPacketTraceWindowed.txt and RxPacketPerCellTrace.txt use remote-host
  delivery callbacks. UeSnrPerProcessedChunk.txt records PHY observations.
- UeEnergyPerBwpTrace.txt records time, IMSI, cumulative and added energy,
  state, BWP and chosen index. GnbEnergyPerBwpTrace.txt is wired in static
  and local paths. The central callback branch lacks that gNB connection.
- NrHelper enables UL/DL PHY traces. Possible names include SinrTrace,
  UeRxPacketTrace and GnbRxPacketTrace with a helper tag and .txt suffix.
  The grid helper can emit hexagonal-topology.gnuplot.
- REM may emit `nr-rem-<tag>.out`, -ues.txt, -gnbs.txt, -buildings.txt and
  -plot-rem.gnuplot using simTag plus _bwp_ and the ID. Plot instructions
  do not guarantee rendered images.

## Campaign evidence and safe previews

A static scan of [ScriptsCampaign](../../ScriptsCampaign) found 11,800
non-comment shell command lines containing the scenario name. 10,400
contained repeated --kpi assignments. A command is not proof of execution.
Check ordered values against resolved parameters. Never replay Slurm paths
or infer the effective KPI from a folder name. The following previews
avoid repeated options and replace host paths with isolated output.

The fixed 84-UE DScenario2 JOB41 Sim_1 script supplies these values before
its output paths. Its directory mentions EE but this argument selects PC.

```bash
./containers/legacy/run-simulation.sh --dry-run \
  --RngRun=1802483116679888 --window=0.1 --simTime=60 --Isd=0 \
  --ueNumScenario=84 --centralFrequencyBand=2350000000 --bandwidthBand=100000000 \
  --BwpConfiguration=1 --BwpBand=72000000 --remBwpId=0 --scenario=UmaLos \
  --Shadowing=0 --ChannelUpdate=0 --totalTxPower=26 --totalUePower=23 \
  --DowntiltAngleDegree=0 --BearingAngleTilt=-30 --NumElementsAntennaGnb=2 \
  --UlMode=1 --CellCenterPos=0 --TrafficModel=TriggeredReport --numerology=0 \
  --PacketSize=125 --interval=60 '--TxOffered=50000|100000|200000|400000|' \
  --Interval2ChangeRate=10 --RandomDataRate=1 '--pattern=F|F|F|F|F|F|F|F|F|F|' \
  --AmcModel=ShannonModel --useFixedMcs=0 --UlpcTs=TS38.213 --UlpcAlpha=0.7 \
  --UlpcP0=-80 --RlOn=0 --RlCentral=0 --MabOn=0 --MabOnV2=0 --RandomSwitch=0 \
  --SwitchBwpIds=1-4 --Epsilon=0.01 --Na=2 --RlWindow=0.1 --MetricWindow=0.1 --kpi=PC
```

This second preview is a normalized central V1 illustration based on
336-UE DScenario1 JOB63 Sim_18. It selects one KPI and one window pair
explicitly. It does not reconstruct the effective choices of that job.

```bash
./containers/legacy/run-simulation.sh --dry-run \
  --RngRun=1656998901585964 --ueNumScenario=336 --simTime=30 \
  --UlMode=1 --TrafficModel=TriggeredReport '--TxOffered=50000|400000|' \
  --Interval2ChangeRate=15 --UlpcP0=-80 '--pattern=F|F|F|F|F|F|F|F|F|F|' \
  --RlOn=1 --RlCentral=1 --MabOn=1 --MabOnV2=0 --RandomSwitch=0 \
  --SwitchBwpIds=1-4 --Na=2 --Epsilon=0.1 --RlWindow=0.1 --MetricWindow=0.1 --kpi=EE
```

These are input examples only. No duration or result has been measured.
