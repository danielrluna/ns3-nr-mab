# L0 test inventory — Phase 1.4.1, 2026-12-23

**Discovery only.** The existing [E build](L0-BUILD.md) exposed 337 unique
suites in 31 registering modules. No test case, example, simulation or
campaign ran. No runtime, memory or numerical result is inferred from
registration. R12 and the 21-cell execution restriction remain open.

## Reproducible discovery

The runner SHA-256 matched the build manifest
`0825acf09d8bffdb319c0f0b579a3d3c5beb6acf0a03a3fa1df4b4bded399f80`.
The source is legacy-v1.0 at `7c74228a3a21be8949b1317235e1d202e83ba978`.
The following is the listing procedure. Use private temporary files for
loader diagnostics. They contain process-specific addresses.

```bash
set -eu
e=$HOME/l0.XHt810GZ
out=$(mktemp -d)
image=$(cat "$e/results/image-id.txt")
test "$image" = b8cca92d2416d1ed3af4c928e988e83f856a567002dc32e3e27f8f4b3259c43b
podman run --rm --read-only --pull=never --network=none --userns=keep-id \
  --user 1001:1001 -v "$e/work:/work:ro" -w /work \
  -e LD_LIBRARY_PATH=/work/build/lib "$image" bash -ec '
  runner=build/utils/ns3-dev-test-runner-debug
  "$runner" --help >/tmp/help 2>&1
  cat /tmp/help >&2
  NS_LOG=Test=level_function LD_DEBUG=libs "$runner" \
    --list --print-test-types --fullness=TAKES_FOREVER
' >"$out/list" 2>"$out/trace"
sha256sum "$out/list"
```

The typed stdout digest was
`f4d602a091bdfe924aa755bb5e5b2d791dc74d25a009d514c28d61e37e6b4e5f`.
The index below preserves the names and types. In src/core/model/test.cc,
the list path returns at PrintTestNameList before test->Run. The two
Run entries observed were the runner entry points. No TestCase::Run
entry was observed. Static registration constructs objects even in list
mode. Never omit --list from the second command.

### Historical option audit

| Purpose | Options and limitations |
|---|---|
| Discovery | `--help`, `--list` or `--print-test-name-list`, `--print-test-type-list`. Pair `--print-test-types` with `--list`. The former alone does not prevent execution. |
| Selection | `--suite=NAME` or `--test-name=NAME` matches a suite exactly. `--test-type=unit/system/example/performance` selects one type. The value `core` means ALL types, not the core module. |
| Case ceiling | `--fullness=QUICK` (default), `EXTENSIVE` (includes QUICK), `TAKES_FOREVER` (includes both). No stand-alone case selector was found. |
| Execution controls | `--assert-on-failure`, `--stop-on-failure`, `--verbose`, `--xml`. |
| Output | `--print-temp-dir`, `--tempdir=DIR`, `--out=FILE`. Parser accepts bare `--append` with separate output, despite the help text. |
| Cautions | Help advertises `--datadir=DIR` but the parser has no matching branch. Unrecognized arguments may print help and return 0. Check actual output. The parser also recognizes `--update-data`, which must remain off to preserve references. |

## Duration and resource interpretation

| Type | Suites |
|---|---:|
| UNIT | 234 |
| SYSTEM | 97 |
| EXAMPLE | 2 |
| PERFORMANCE | 4 |

The runner filters children and still lists the parent even if empty.
Comparing lists at different ceilings cannot identify duration classes.
The Test log supplied 11,058 AddTestCase registrations. TestDuration
in src/core/model/test.h maps 1/2/3 to Q/E/F. For each registration the
index uses the preceding TestSuite constructor and the active library
initialization marker. Constructor names matched all 337 typed names in
order and the corresponding compiled registration source literals. This
is registration evidence. Nested or deferred additions could affect
per-suite attribution because the log omits the parent pointer.

| Class | Registrations | Suites containing the class |
|---|---:|---:|
| QUICK | 9,721 | 335 |
| EXTENSIVE | 753 | 29 |
| TAKES_FOREVER | 584 | 8 |

308 suites have Q alone, 19 mix Q/E, 8 mix Q/E/F. Only tcp-loss-test
and ipv4-deduplication-performance have E alone. The eight F groups are
three-gpp-http-client-server-test, lte-rlc-am-e2e, lte-phy-error-model,
lte-x2-handover-measures, lte-ue-measurements-piecewise-1 and -2,
lte-ue-measurements-handover and wifi-primary-channels.

**Estimated review priority for full suite scope.** L (16) is a short list
of bounded component checks. M (210) is moderate or uncertain pending
individual review. H (111) is expensive or requires extra safeguards
because of scenario scope, multiple runs, duration, external resources or
performance work. These estimates are qualitative. No wall-clock times
were measured. For example tv-spectrum-transmitter alone registers 5,577
QUICK cases and geo-to-cartesian registers 1,296. A quick label is not a budget.

### Review markers and execution boundaries

- SIM marks a direct Simulator::Run reference in the registration source
  after comment removal. Shared files can overstate scope and helper calls
  can hide event loops. NET marks network/system candidates requiring
  review, including end-to-end tests, scheduling and integration.
- MC marks multi-cell or variable-cell candidates. Examples include LTE
  interference (two eNBs), X2 handover, UE measurements, cell selection
  and RRC (four eNBs), and handover target grids. LTE RLC end-to-end tests
  use one eNB. NR system configurations use one gNB and one UE. The NR
  scheduler helper uses one gNB with users per beam times beams. FDM
  tests use one gNB and two BWPs. These still exercise PHY and traffic.
- LOAD marks larger case sets, high-duration cases, statistical work,
  performance tests or costly radio sweeps. Defer all performance suites.
- IO marks potential reference vectors, topology or trace files, PCAP
  comparisons and temporary output. Check source-relative paths, working
  directory and writable isolated results before any execution.
- NSC marks ns3-tcp-interoperability and nsc-tcp-loss. Their source refers
  to liblinux2.6.26.so. E disabled NSC. Treat these as blocked pending
  dependency review even though their names appear.
- EX means a program launcher. src/core/model/example-as-test.cc invokes
  Bash and Waf --run-no-build and compares reference logs. The UNIT suite
  examples-as-tests-test-suite names sample-simulator, sample-random-variable
  and command-line-example. The EXAMPLE suites target sample-simulator
  and example-ping-lr-wpan. Exclude all three from routine checks.
- The registration list, test sources, wrapper targets, examples-to-run
  files and build links yielded no direct or indirect path to NrMmtc-M3_v7,
  its local copy or a known 21-cell derivative. Scratch binaries are separate
  targets. This static finding cannot rule out arbitrary renamed derivatives
  or external wrappers. Do not run blanket selectors, test.py or scratch
  programs. No multicellular run is authorized by this inventory.

## Scientific coverage

Direct means registered checks of some component behavior. Indirect
means exercised through another path without dedicated assertions on the
research outcome. None means no dedicated coverage identified here.
No rating implies a passing result.

| Component | Suites in module | Scope and gap |
|---|---:|---|
| core | 32 | Direct. Profile, callbacks, time, scheduler and RNG primitives. Does not validate MAB randomness. |
| network | 13 | Direct. Packets, headers, queues and serialization. |
| internet | 71 | Direct. IPv4/IPv6, UDP and TCP. Several unit cases run networks. |
| spectrum | 8 | Direct. Values, conversion, interference and channel behavior. |
| propagation | 8 | Direct. Loss models and channel conditions. |
| mobility | 8 | Direct. Geometry, movement and trace handling. |
| energy | 2 | Direct for Li-ion voltage and basic harvesting only. The former uses 2.33 A for 1,701 simulated seconds, the latter about 15 s. Both run the simulator. |
| lte | 55 | Direct. EARFCN, MAC, RLC, EPC, mobility management and multi-cell behavior. |
| nr | 29 | Direct. 436 registrations across PHY, scheduling, HARQ, CC/BWP structure and timing. |
| nr-energy | 0 | No dedicated tests. R12 stays open. The two demo binaries offer indirect future observation only. |
| flow-monitor | 0 | No registered module tests. Generic histogram checks do not establish per-flow delivery or delay accounting. Indirect use in the two NR demos. |
| BWP Manager | — | Direct CC/BWP structure checks in nr-lte-cc-bwp-configuration. Indirect static bearer mapping in FDM, antenna and scheduler tests. No observed test of MAB-driven switches, switch cost or actual PHY use after a decision. |
| MAB algorithms | — | None identified for decentralized or centralized V1/V2 decisions, rewards, counters, exploration, windows or reproducibility. |

Both nr-energy and flow-monitor have empty test source lists in their
wscript files. A linked library or an installed helper is insufficient
evidence of an assertion. Future independent checks should cover energy
integration by state and final interval, controlled switch traces,
analytical per-flow byte/time accounting and fixed reward sequences.

## Energy example inspection

Defaults below are read from the tagged sources. Durations are simulated
time or stop limits. CPU and wall time are unknown. For noncellular rows
cells, UEs and BWPs do not apply. None is an automatic test recommendation.

| Source relative to the checkout | Topology and time | Energy, traffic and dependencies | Estimated cost |
|---|---|---|---|
| examples/energy/energy-model-example.cc | Two Wi-Fi nodes, 10 s | BasicEnergySource and WifiRadioEnergyModel. UDP broadcast, 200 B every second from 0, 10,000 packet cap. Wi-Fi and internet stack. | Low |
| examples/energy/energy-model-with-harvesting-example.cc | Two Wi-Fi nodes, 10 s | Same traffic and radio, BasicEnergyHarvester with 1 s update. | Low |
| src/energy/examples/basic-energy-model-test.cc | State tests about 31 s each, ten nodes for depletion checks over 0–4.5 s | BasicEnergySource and Wi-Fi radio state/current changes, repeated interval grid, no application stream. | Moderate |
| src/energy/examples/li-ion-energy-source.cc | One node, 2,301 s stop | LiIonEnergySource and SimpleDeviceEnergyModel, 2.33 A for 1,701 s then 4.66 A for 600 s. No packets. Uses code values over inconsistent comments. | Low to moderate |
| src/energy/examples/rv-battery-model-test.cc | Repeated runs with 70,000 s stop per run | RV battery with Wi-Fi idle current and load profiles, no application traffic. | High |
| src/nr-energy/examples/gppcom-nr-energy-demo.cc | One single-sector gNB, 2 UEs, 2 BWPs, 1 s | NR profile below. Module example. | High relative to unit checks |
| scratch/gppcom-nr-energy-demo.cc | One single-sector gNB, 2 UEs, 2 BWPs, 1 s | Same key defaults, separately built scratch source. | High relative to unit checks |

Both NR sources enable dual bands by default (100 MHz each, numerologies
4 and 2). Downlink UDP starts at 0.4 s with configured 100 B and 1,252 B
flows at 10,000 packets/s each. They use NR/EPC, point-to-point backhaul,
FlowMonitor, BasicEnergySource (1,000,000 J), NrRadioEnergyModelHelper
and NrRadioEnergyModelEnbHelper. Sources are installed on terminal 0
and the base station. Do not infer energy instrumentation of both UEs.
Isolate trace output directories. A single-cell demo cannot reproduce
the original 21-cell experiment.

## Proposed Phase 1.4.2 order

After separate authorization, use one exact suite at a time with QUICK,
verbose output and stop-on-failure. Check actual case counts and exit
status, capture elapsed time and resource usage, and review failures
before continuing. Do not automate the whole list.

1. build-profile, callback and drop-tail-queue for the build and basic primitives.
2. ipv4-address-generator, spectrum-value, spectrum-converter,
   propagation-loss-model and box-line-intersection for bounded data and geometry checks.
3. lte-earfcn, nr-mac-short-bsr-ce-test and nr-test-sfnsf for radio primitives.
4. nr-lte-cc-bwp-configuration for component carriers and BWP structure.

None of these registration sources contained a direct Simulator::Run
call. Inspect transitive helpers before execution. Review the two energy
suites separately before any event-driven step. Defer NR scheduler,
EPC, mobility scenarios, example wrappers and all high-cost cases.

## Suite index by registering module

Each suite name identifies the subject under test. The source column is relative to src/. Link inputs come from the Phase 1.3 test-library commands with ns3 prefixes and debug suffixes removed. These are module-level link dependencies, not a claim that every case needs every library. Q/E/F are the registration counts described above.

### core (32)

Build identity, object system, callbacks, time, event scheduling and random streams.

Link inputs include core, rt, gsl, gslcblas, m.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `attributes` | unit | 14/0/0 | M | — | `core/test/attribute-test-suite.cc` |
| `attribute-container-test-suite` | unit | 3/0/0 | M | — | `core/test/attribute-container-test-suite.cc` |
| `build-profile` | unit | 1/0/0 | L | — | `core/test/build-profile-test-suite.cc` |
| `callback` | unit | 5/0/0 | L | — | `core/test/callback-test-suite.cc` |
| `command-line` | unit | 8/0/0 | M | — | `core/test/command-line-test-suite.cc` |
| `config` | unit | 4/0/0 | M | — | `core/test/config-test-suite.cc` |
| `global-value` | unit | 1/0/0 | M | — | `core/test/global-value-test-suite.cc` |
| `int64x64` | unit | 12/0/0 | M | — | `core/test/int64x64-test-suite.cc` |
| `object-name-service` | unit | 14/0/0 | M | — | `core/test/names-test-suite.cc` |
| `object` | unit | 3/0/0 | M | — | `core/test/object-test-suite.cc` |
| `ptr` | unit | 1/0/0 | L | — | `core/test/ptr-test-suite.cc` |
| `event-garbage-collector` | unit | 1/0/0 | M | SIM | `core/test/event-garbage-collector-test-suite.cc` |
| `many-uniform-random-variables-one-get-value-call` | performance | 1/0/0 | H | LOAD | `core/test/many-uniform-random-variables-one-get-value-call-test-suite.cc` |
| `one-uniform-random-variable-many-get-value-calls` | performance | 1/0/0 | H | LOAD | `core/test/one-uniform-random-variable-many-get-value-calls-test-suite.cc` |
| `pair-value-test-suite` | unit | 2/0/0 | M | — | `core/test/pair-value-test-suite.cc` |
| `sample` | unit | 1/0/0 | M | — | `core/test/sample-test-suite.cc` |
| `simulator` | unit | 5/0/0 | M | SIM | `core/test/simulator-test-suite.cc` |
| `time` | unit | 3/0/0 | M | — | `core/test/time-test-suite.cc` |
| `timer` | unit | 2/0/0 | M | SIM | `core/test/timer-test-suite.cc` |
| `traced-callback` | unit | 1/0/0 | L | — | `core/test/traced-callback-test-suite.cc` |
| `type-traits` | unit | 1/0/0 | L | — | `core/test/type-traits-test-suite.cc` |
| `watchdog` | unit | 1/0/0 | M | SIM | `core/test/watchdog-test-suite.cc` |
| `hash` | unit | 6/0/0 | M | — | `core/test/hash-test-suite.cc` |
| `type-id` | unit | 3/0/0 | M | — | `core/test/type-id-test-suite.cc` |
| `type-id-perf` | performance | 1/0/0 | H | LOAD | `core/test/type-id-test-suite.cc` |
| `length` | unit | 2/0/0 | M | — | `core/test/length-test-suite.cc` |
| `trickle-timer` | unit | 1/0/0 | M | SIM | `core/test/trickle-timer-test-suite.cc` |
| `examples-as-tests-test-suite` | unit | 3/0/0 | H | EX | `core/test/examples-as-tests-test-suite.cc` |
| `core-example-simulator` | example | 1/0/0 | H | EX | `core/test/examples-as-tests-test-suite.cc` |
| `threaded-simulator` | unit | 32/0/0 | M | SIM | `core/test/threaded-test-suite.cc` |
| `random-number-generators` | unit | 4/0/0 | H | LOAD | `core/test/rng-test-suite.cc` |
| `random-variable-stream-generators` | unit | 24/0/0 | H | LOAD | `core/test/random-variable-stream-test-suite.cc` |

### stats (4)

Statistical aggregation, histograms and probes.

Link inputs include stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `basic-data-calculators` | unit | 3/0/0 | M | — | `stats/test/basic-data-calculators-test-suite.cc` |
| `average` | unit | 3/0/0 | M | — | `stats/test/average-test-suite.cc` |
| `double-probe` | unit | 1/0/0 | M | SIM | `stats/test/double-probe-test-suite.cc` |
| `histogram` | unit | 1/0/0 | L | — | `stats/test/histogram-test-suite.cc` |

### network (13)

Packet handling, addresses, sockets and queues.

Link inputs include network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `bit-serializer` | unit | 2/0/0 | M | — | `network/test/bit-serializer-test.cc` |
| `buffer` | unit | 1/0/0 | M | — | `network/test/buffer-test.cc` |
| `drop-tail-queue` | unit | 1/0/0 | L | — | `network/test/drop-tail-queue-test-suite.cc` |
| `error-model` | unit | 2/0/0 | M | SIM | `network/test/error-model-test-suite.cc` |
| `ipv6-address` | unit | 1/0/0 | M | — | `network/test/ipv6-address-test-suite.cc` |
| `packetbb-test-suite` | unit | 36/0/0 | M | — | `network/test/packetbb-test-suite.cc` |
| `packet` | unit | 2/0/0 | M | — | `network/test/packet-test-suite.cc` |
| `packet-metadata` | unit | 1/0/0 | M | — | `network/test/packet-metadata-test.cc` |
| `pcap-file` | unit | 6/0/0 | M | IO | `network/test/pcap-file-test-suite.cc` |
| `sequence-number` | unit | 1/0/0 | M | — | `network/test/sequence-number-test-suite.cc` |
| `packet-socket-apps` | unit | 1/0/0 | M | SIM | `network/test/packet-socket-apps-test-suite.cc` |
| `lollipop-counter` | unit | 1/0/0 | M | — | `network/test/lollipop-counter-test.cc` |
| `data-rate` | unit | 2/0/0 | M | — | `network/test/test-data-rate.cc` |

### topology-read (1)

Topology import and graph construction.

Link inputs include topology-read, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `rocketfuel-topology-reader` | unit | 1/0/0 | M | IO | `topology-read/test/rocketfuel-topology-reader-test-suite.cc` |

### point-to-point (1)

Point-to-point device behavior.

Link inputs include point-to-point, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `devices-point-to-point` | unit | 1/0/0 | M | SIM | `point-to-point/test/point-to-point-test.cc` |

### energy (2)

Battery discharge and harvesting against expected values.

Link inputs include energy, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `li-ion-energy-source` | unit | 1/0/0 | M | SIM | `energy/test/li-ion-energy-source-test.cc` |
| `basic-energy-harvester` | unit | 1/0/0 | M | SIM | `energy/test/basic-energy-harvester-test.cc` |

### mobility (8)

Positions, trajectory changes and coordinate transforms.

Link inputs include mobility, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `mobility` | unit | 4/0/0 | M | SIM | `mobility/test/mobility-test-suite.cc` |
| `mobility-trace` | unit | 1/0/0 | M | IO, SIM | `mobility/test/mobility-trace-test-suite.cc` |
| `mobility-ns2-trace-helper` | unit | 16/0/0 | M | IO | `mobility/test/ns2-mobility-helper-test-suite.cc` |
| `steady-state-rwp-mobility-model` | unit | 1/0/0 | H | LOAD, SIM | `mobility/test/steady-state-random-waypoint-mobility-model-test.cc` |
| `waypoint-mobility-model` | unit | 3/0/0 | M | SIM | `mobility/test/waypoint-mobility-model-test.cc` |
| `geo-to-cartesian` | unit | 1296/0/0 | H | LOAD | `mobility/test/geo-to-cartesian-test.cc` |
| `rand-cart-around-geo` | unit | 144/0/0 | H | LOAD | `mobility/test/rand-cart-around-geo-test.cc` |
| `box-line-intersection` | unit | 4/0/0 | L | — | `mobility/test/box-line-intersection-test.cc` |

### uan (2)

Underwater acoustic networking and radio energy.

Link inputs include uan, energy, mobility, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `devices-uan` | unit | 1/0/0 | M | SIM | `uan/test/uan-test.cc` |
| `uan-energy-model` | unit | 2/0/0 | M | SIM | `uan/test/uan-energy-model-test.cc` |

### propagation (8)

Loss and channel-condition calculations.

Link inputs include propagation, mobility, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `propagation-loss-model` | unit | 5/0/0 | L | — | `propagation/test/propagation-loss-model-test-suite.cc` |
| `okumura-hata` | system | 6/0/0 | M | — | `propagation/test/okumura-hata-test-suite.cc` |
| `itu-r-1411-los` | system | 2/0/0 | M | — | `propagation/test/itu-r-1411-los-test-suite.cc` |
| `kun-2600-mhz` | system | 1/0/0 | M | — | `propagation/test/kun-2600-mhz-test-suite.cc` |
| `itu-r-1411-nlos-over-rooftop` | system | 2/0/0 | M | — | `propagation/test/itu-r-1411-nlos-over-rooftop-test-suite.cc` |
| `propagation-channel-condition-model` | unit | 1/0/0 | H | LOAD, SIM | `propagation/test/channel-condition-model-test-suite.cc` |
| `three-gpp-propagation-loss-model` | unit | 7/0/0 | M | SIM | `propagation/test/three-gpp-propagation-loss-model-test-suite.cc` |
| `probabilistic-v2v-channel-condition-model` | system | 2/0/0 | H | LOAD, SIM | `propagation/test/probabilistic-v2v-channel-condition-model-test.cc` |

### buildings (7)

Indoor/outdoor geometry, attenuation and shadowing.

Link inputs include buildings, propagation, mobility, config-store, network, stats, core, rt, gsl, gslcblas, m, sqlite3, xml2.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `buildings-helper` | unit | 16/0/0 | M | — | `buildings/test/buildings-helper-test.cc` |
| `building-position-allocator` | unit | 2/0/0 | M | — | `buildings/test/building-position-allocator-test.cc` |
| `buildings-pathloss-test` | system | 14/0/0 | M | — | `buildings/test/buildings-pathloss-test.cc` |
| `buildings-shadowing-test` | system | 3/0/0 | M | — | `buildings/test/buildings-shadowing-test.cc` |
| `buildings-channel-condition-model` | unit | 1/0/0 | H | LOAD | `buildings/test/buildings-channel-condition-model-test.cc` |
| `outdoor-random-walk-model` | unit | 1/0/0 | M | SIM | `buildings/test/outdoor-random-walk-test.cc` |
| `three-gpp-v2v-channel-condition-model` | system | 3/0/0 | H | LOAD, SIM | `buildings/test/three-gpp-v2v-channel-condition-model-test.cc` |

### traffic-control (10)

Queue disciplines, flow control and congestion signals.

Link inputs include traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `red-queue-disc` | unit | 1/0/0 | M | — | `traffic-control/test/red-queue-disc-test-suite.cc` |
| `codel-queue-disc` | unit | 10/0/0 | M | SIM | `traffic-control/test/codel-queue-disc-test-suite.cc` |
| `adaptive-red-queue-disc` | unit | 1/0/0 | M | SIM | `traffic-control/test/adaptive-red-queue-disc-test-suite.cc` |
| `pie-queue-disc` | unit | 1/0/0 | M | SIM | `traffic-control/test/pie-queue-disc-test-suite.cc` |
| `fifo-queue-disc` | unit | 1/0/0 | M | — | `traffic-control/test/fifo-queue-disc-test-suite.cc` |
| `prio-queue-disc` | unit | 1/0/0 | M | — | `traffic-control/test/prio-queue-disc-test-suite.cc` |
| `queue-disc-traces` | unit | 1/0/0 | M | — | `traffic-control/test/queue-disc-traces-test-suite.cc` |
| `tbf-queue-disc` | unit | 1/0/0 | M | SIM | `traffic-control/test/tbf-queue-disc-test-suite.cc` |
| `tc-flow-control` | unit | 10/0/0 | M | SIM | `traffic-control/test/tc-flow-control-test-suite.cc` |
| `cobalt-queue-disc` | unit | 9/0/0 | M | SIM | `traffic-control/test/cobalt-queue-disc-test-suite.cc` |

### internet (71)

Routing, addressing, transport state and congestion algorithms.

Link inputs include internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `global-route-manager-impl` | unit | 1/0/0 | M | SIM | `internet/test/global-route-manager-impl-test-suite.cc` |
| `ipv4-address-generator` | unit | 5/0/0 | L | — | `internet/test/ipv4-address-generator-test-suite.cc` |
| `ipv4-address-helper` | unit | 4/0/0 | M | — | `internet/test/ipv4-address-helper-test-suite.cc` |
| `ipv4-list-routing` | unit | 2/0/0 | M | — | `internet/test/ipv4-list-routing-test-suite.cc` |
| `ipv4-packet-info-tag` | unit | 1/0/0 | M | SIM | `internet/test/ipv4-packet-info-tag-test-suite.cc` |
| `ipv4-raw` | unit | 1/0/0 | M | SIM | `internet/test/ipv4-raw-test.cc` |
| `ipv4-header` | unit | 1/0/0 | M | SIM | `internet/test/ipv4-header-test.cc` |
| `ipv4-fragmentation` | unit | 2/0/0 | M | SIM | `internet/test/ipv4-fragmentation-test.cc` |
| `ipv4-forwarding` | unit | 1/0/0 | M | SIM | `internet/test/ipv4-forwarding-test.cc` |
| `ipv4-protocol` | unit | 1/0/0 | M | — | `internet/test/ipv4-test.cc` |
| `ipv4-static-routing` | unit | 1/0/0 | M | SIM | `internet/test/ipv4-static-routing-test-suite.cc` |
| `ipv4-global-routing` | unit | 8/0/0 | M | SIM | `internet/test/ipv4-global-routing-test-suite.cc` |
| `ipv6-extension-header` | unit | 4/0/0 | M | — | `internet/test/ipv6-extension-header-test-suite.cc` |
| `ipv6-list-routing` | unit | 2/0/0 | M | — | `internet/test/ipv6-list-routing-test-suite.cc` |
| `ipv6-packet-info-tag` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-packet-info-tag-test-suite.cc` |
| `ipv6-protocol` | unit | 1/0/0 | M | — | `internet/test/ipv6-test.cc` |
| `ipv6-raw` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-raw-test.cc` |
| `ipv6-duplicate-address-detection` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-address-duplication-test.cc` |
| `tcp` | unit | 6/0/0 | M | SIM | `internet/test/tcp-test.cc` |
| `tcp-timestamp` | unit | 9/0/0 | M | SIM | `internet/test/tcp-timestamp-test.cc` |
| `tcp-sack-permitted` | unit | 4/0/0 | M | — | `internet/test/tcp-sack-permitted-test.cc` |
| `tcp-wscaling` | unit | 10/0/0 | M | — | `internet/test/tcp-wscaling-test.cc` |
| `tcp-option` | unit | 16/0/0 | M | — | `internet/test/tcp-option-test.cc` |
| `tcp-header` | unit | 3/0/0 | M | — | `internet/test/tcp-header-test.cc` |
| `tcp-ecn-test` | unit | 6/0/0 | M | — | `internet/test/tcp-ecn-test.cc` |
| `tcp-slow-start-test` | unit | 10/0/0 | M | — | `internet/test/tcp-slow-start-test.cc` |
| `tcp-cong-avoid-test` | unit | 20/0/0 | M | — | `internet/test/tcp-cong-avoid-test.cc` |
| `tcp-fast-retr-test` | unit | 2/0/0 | M | — | `internet/test/tcp-fast-retr-test.cc` |
| `tcp-rto-test` | unit | 8/0/0 | M | — | `internet/test/tcp-rto-test.cc` |
| `tcp-highspeed-test` | unit | 426/0/0 | H | LOAD | `internet/test/tcp-highspeed-test.cc` |
| `tcp-hybla-test` | unit | 6/0/0 | M | — | `internet/test/tcp-hybla-test.cc` |
| `tcp-vegas-test` | unit | 5/0/0 | M | — | `internet/test/tcp-vegas-test.cc` |
| `tcp-scalable-test` | unit | 6/0/0 | M | — | `internet/test/tcp-scalable-test.cc` |
| `tcp-veno-test` | unit | 3/0/0 | M | — | `internet/test/tcp-veno-test.cc` |
| `tcp-bic-test` | unit | 11/0/0 | M | SIM | `internet/test/tcp-bic-test.cc` |
| `tcp-yeah-test` | unit | 6/0/0 | M | — | `internet/test/tcp-yeah-test.cc` |
| `tcp-illinois-test` | unit | 4/0/0 | M | — | `internet/test/tcp-illinois-test.cc` |
| `tcp-htcp-test` | unit | 3/0/0 | M | SIM | `internet/test/tcp-htcp-test.cc` |
| `tcp-lp-test` | unit | 3/0/0 | M | SIM | `internet/test/tcp-lp-test.cc` |
| `tcp-ledbat-test` | unit | 4/0/0 | M | SIM | `internet/test/tcp-ledbat-test.cc` |
| `tcp-zero-window-test` | unit | 1/0/0 | M | — | `internet/test/tcp-zero-window-test.cc` |
| `tcp-pkts-acked-test` | unit | 1/0/0 | M | — | `internet/test/tcp-pkts-acked-test.cc` |
| `tcp-rtt-estimation-test` | unit | 10/0/0 | M | — | `internet/test/tcp-rtt-estimation.cc` |
| `tcp-bytes-in-flight-test` | unit | 4/0/0 | M | — | `internet/test/tcp-bytes-in-flight-test.cc` |
| `tcp-advertised-window-test` | unit | 7/0/0 | M | — | `internet/test/tcp-advertised-window-test.cc` |
| `tcp-classic-recovery-test` | unit | 6/0/0 | M | — | `internet/test/tcp-classic-recovery-test.cc` |
| `tcp-prr-recovery-test` | unit | 4/0/0 | M | — | `internet/test/tcp-prr-recovery-test.cc` |
| `tcp-loss-test` | unit | 0/2/0 | H | — | `internet/test/tcp-loss-test.cc` |
| `tcp-linux-reno-test` | unit | 8/0/0 | M | — | `internet/test/tcp-linux-reno-test.cc` |
| `udp` | unit | 4/0/0 | M | SIM | `internet/test/udp-test.cc` |
| `ipv6-address-generator` | unit | 5/0/0 | M | — | `internet/test/ipv6-address-generator-test-suite.cc` |
| `ipv6-dual-stack` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-dual-stack-test-suite.cc` |
| `ipv6-fragmentation` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-fragmentation-test.cc` |
| `ipv6-forwarding` | unit | 1/0/0 | M | SIM | `internet/test/ipv6-forwarding-test.cc` |
| `ipv6-ripng` | unit | 5/0/0 | M | SIM | `internet/test/ipv6-ripng-test.cc` |
| `ipv6-address-helper` | unit | 1/0/0 | M | — | `internet/test/ipv6-address-helper-test-suite.cc` |
| `rtt-estimator` | unit | 1/0/0 | M | — | `internet/test/rtt-test.cc` |
| `tcp-tx-buffer` | unit | 1/0/0 | M | SIM | `internet/test/tcp-tx-buffer-test.cc` |
| `tcp-rx-buffer` | unit | 1/0/0 | M | — | `internet/test/tcp-rx-buffer-test.cc` |
| `tcp-endpoint-bug2211-test` | unit | 2/0/0 | M | SIM | `internet/test/tcp-endpoint-bug2211.cc` |
| `tcp-datasentcb` | unit | 5/0/0 | M | — | `internet/test/tcp-datasentcb-test.cc` |
| `tcp-rate-ops` | unit | 8/0/0 | M | SIM | `internet/test/tcp-rate-ops-test.cc` |
| `ipv4-rip` | unit | 5/0/0 | M | SIM | `internet/test/ipv4-rip-test.cc` |
| `tcp-close` | unit | 2/0/0 | M | — | `internet/test/tcp-close-test.cc` |
| `icmp` | unit | 4/0/0 | M | SIM | `internet/test/icmp-test.cc` |
| `ipv4-deduplication` | unit | 3/0/0 | M | SIM | `internet/test/ipv4-deduplication-test.cc` |
| `ipv4-deduplication-performance` | performance | 0/1/0 | H | LOAD, SIM | `internet/test/ipv4-deduplication-test.cc` |
| `tcp-dctcp-test` | unit | 4/0/0 | M | SIM | `internet/test/tcp-dctcp-test.cc` |
| `tcp-syn-connection-failed-test` | unit | 2/0/0 | M | SIM | `internet/test/tcp-syn-connection-failed-test.cc` |
| `tcp-pacing-test` | unit | 6/0/0 | M | — | `internet/test/tcp-pacing-test.cc` |
| `tcp-bbr-test` | unit | 6/0/0 | M | SIM | `internet/test/tcp-bbr-test.cc` |

### sixlowpan (5)

Low-power IPv6 adaptation and packet exchange.

Link inputs include sixlowpan, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `sixlowpan-hc1` | unit | 1/0/0 | M | SIM | `sixlowpan/test/sixlowpan-hc1-test.cc` |
| `sixlowpan-iphc` | unit | 1/0/0 | M | SIM | `sixlowpan/test/sixlowpan-iphc-test.cc` |
| `sixlowpan-iphc-stateful` | unit | 1/0/0 | M | SIM | `sixlowpan/test/sixlowpan-iphc-stateful-test.cc` |
| `sixlowpan-fragmentation` | unit | 1/0/0 | M | SIM | `sixlowpan/test/sixlowpan-fragmentation-test.cc` |
| `example-ping-lr-wpan` | example | 1/0/0 | H | EX | `sixlowpan/test/sixlowpan-examples-test-suite.cc` |

### olsr (3)

Link-state routing, headers and regression topologies.

Link inputs include olsr, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `routing-olsr-header` | unit | 5/0/0 | M | — | `olsr/test/olsr-header-test-suite.cc` |
| `routing-olsr-regression` | system | 3/0/0 | H | IO, NET | `olsr/test/regression-test-suite.cc` |
| `routing-olsr` | unit | 1/0/0 | M | — | `olsr/test/olsr-routing-protocol-test-suite.cc` |

### nix-vector-routing (1)

Path encoding and route selection.

Link inputs include nix-vector-routing, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `nix-vector-routing` | unit | 1/0/0 | M | SIM | `nix-vector-routing/test/nix-test.cc` |

### wimax (7)

WiMAX service flows, device behavior and QoS.

Link inputs include wimax, internet, bridge, traffic-control, propagation, mobility, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `wimax-tlv` | unit | 2/0/0 | M | — | `wimax/test/wimax-tlv-test.cc` |
| `wimax-mac-messages` | unit | 1/0/0 | M | — | `wimax/test/mac-messages-test.cc` |
| `wimax-service-flow` | unit | 1/0/0 | M | SIM | `wimax/test/wimax-service-flow-test.cc` |
| `wimax-ss-mac-layer` | unit | 2/0/0 | M | SIM | `wimax/test/ss-mac-test.cc` |
| `wimax-phy-layer` | unit | 2/0/0 | M | SIM | `wimax/test/phy-test.cc` |
| `wimax-qos` | system | 2/0/0 | H | NET, SIM | `wimax/test/qos-test.cc` |
| `wimax-fragmentation` | unit | 1/0/0 | M | — | `wimax/test/wimax-fragmentation-test.cc` |

### internet-apps (2)

IP application behavior.

Link inputs include internet-apps, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `dhcp` | unit | 1/0/0 | M | SIM | `internet-apps/test/dhcp-test.cc` |
| `radvd` | unit | 1/0/0 | M | SIM | `internet-apps/test/ipv6-radvd-test.cc` |

### dsdv (1)

Distance-vector routing and packet formats.

Link inputs include dsdv, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `routing-dsdv` | unit | 2/0/0 | M | — | `dsdv/test/dsdv-testcase.cc` |

### applications (3)

Application protocols and client/server workloads.

Link inputs include applications, internet, bridge, traffic-control, network, stats, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `three-gpp-http-client-server-test` | system | 20/30/70 | H | NET, LOAD, SIM | `applications/test/three-gpp-http-client-server-test.cc` |
| `bulk-send-application` | unit | 2/0/0 | M | SIM | `applications/test/bulk-send-application-test-suite.cc` |
| `udp-client-server` | unit | 4/0/0 | M | SIM | `applications/test/udp-client-server-test.cc` |

### antenna (6)

Angles, array patterns and directional gain.

Link inputs include antenna, core, rt, gsl, gslcblas, m.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `angles` | unit | 69/0/0 | M | — | `antenna/test/test-angles.cc` |
| `degrees-radians` | unit | 14/0/0 | M | — | `antenna/test/test-degrees-radians.cc` |
| `isotropic-antenna-model` | unit | 9/0/0 | M | — | `antenna/test/test-isotropic-antenna.cc` |
| `cosine-antenna-model` | unit | 77/0/0 | M | — | `antenna/test/test-cosine-antenna.cc` |
| `parabolic-antenna-model` | unit | 53/0/0 | M | — | `antenna/test/test-parabolic-antenna.cc` |
| `uniform-planar-array-test` | unit | 16/0/0 | M | — | `antenna/test/test-uniform-planar-array.cc` |

### spectrum (8)

Spectral arithmetic, channel models and PHY behavior.

Link inputs include spectrum, propagation, mobility, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `spectrum-interference` | unit | 12/0/0 | M | SIM | `spectrum/test/spectrum-interference-test.cc` |
| `spectrum-value` | unit | 18/0/0 | L | — | `spectrum/test/spectrum-value-test.cc` |
| `spectrum-converter` | unit | 3/0/0 | L | — | `spectrum/test/spectrum-value-test.cc` |
| `spectrum-ideal-phy` | system | 84/0/0 | H | NET, SIM | `spectrum/test/spectrum-ideal-phy-test.cc` |
| `waveform-generator` | system | 2/0/0 | H | NET, SIM | `spectrum/test/spectrum-waveform-generator-test.cc` |
| `tv-helper-distribution` | unit | 21/0/0 | M | — | `spectrum/test/tv-helper-distribution-test.cc` |
| `tv-spectrum-transmitter` | unit | 5577/0/0 | H | LOAD | `spectrum/test/tv-spectrum-transmitter-test.cc` |
| `three-gpp-channel` | unit | 3/0/0 | M | SIM | `spectrum/test/three-gpp-channel-test-suite.cc` |

### lte (55)

Cellular PHY/MAC, EPC transport, interference and mobility control.

Link inputs include lte, spectrum, buildings, propagation, mobility, config-store, virtual-net-device, point-to-point, applications, internet, bridge, traffic-control, csma, fd-net-device, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3, xml2.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `lte-downlink-sinr` | system | 4/0/0 | H | NET, SIM | `lte/test/lte-test-downlink-sinr.cc` |
| `lte-uplink-sinr` | system | 4/0/0 | H | NET, SIM | `lte/test/lte-test-uplink-sinr.cc` |
| `lte-link-adaptation` | system | 36/0/0 | H | NET | `lte/test/lte-test-link-adaptation.cc` |
| `lte-interference` | system | 11/0/0 | H | MC, NET, SIM | `lte/test/lte-test-interference.cc` |
| `lte-rr-ff-mac-scheduler` | system | 2/23/0 | H | NET, LOAD, SIM | `lte/test/lte-test-rr-ff-mac-scheduler.cc` |
| `lte-pf-ff-mac-scheduler` | system | 2/25/0 | H | NET, LOAD, SIM | `lte/test/lte-test-pf-ff-mac-scheduler.cc` |
| `lte-fdmt-ff-mac-scheduler` | system | 2/19/0 | H | NET, LOAD, SIM | `lte/test/lte-test-fdmt-ff-mac-scheduler.cc` |
| `lte-tdmt-ff-mac-scheduler` | system | 2/19/0 | H | NET, LOAD, SIM | `lte/test/lte-test-tdmt-ff-mac-scheduler.cc` |
| `lte-tta-ff-mac-scheduler` | system | 2/20/0 | H | NET, LOAD, SIM | `lte/test/lte-test-tta-ff-mac-scheduler.cc` |
| `lte-fdbet-ff-mac-scheduler` | system | 2/20/0 | H | NET, LOAD, SIM | `lte/test/lte-test-fdbet-ff-mac-scheduler.cc` |
| `lte-tdbet-ff-mac-scheduler` | system | 2/20/0 | H | NET, LOAD, SIM | `lte/test/lte-test-tdbet-ff-mac-scheduler.cc` |
| `lte-fdtbfq-ff-mac-scheduler` | system | 2/14/0 | H | NET, LOAD, SIM | `lte/test/lte-test-fdtbfq-ff-mac-scheduler.cc` |
| `lte-tdtbfq-ff-mac-scheduler` | system | 2/14/0 | H | NET, LOAD, SIM | `lte/test/lte-test-tdtbfq-ff-mac-scheduler.cc` |
| `lte-pss-ff-mac-scheduler` | system | 4/12/0 | H | NET, LOAD, SIM | `lte/test/lte-test-pss-ff-mac-scheduler.cc` |
| `lte-cqa-ff-mac-scheduler` | system | 4/12/0 | H | NET, LOAD, SIM | `lte/test/lte-test-cqa-ff-mac-scheduler.cc` |
| `lte-earfcn` | unit | 21/0/0 | L | — | `lte/test/lte-test-earfcn.cc` |
| `lte-spectrum-value-helper` | unit | 29/0/0 | M | — | `lte/test/lte-test-spectrum-value-helper.cc` |
| `lte-pathloss-model` | system | 3/0/0 | H | NET, SIM | `lte/test/lte-test-pathloss-model.cc` |
| `lte-rlc-header` | unit | 6/0/0 | M | — | `lte/test/test-lte-rlc-header.cc` |
| `lte-rlc-um-transmitter` | system | 4/0/0 | H | NET, SIM | `lte/test/lte-test-rlc-um-transmitter.cc` |
| `lte-rlc-am-transmitter` | system | 4/0/0 | H | NET, SIM | `lte/test/lte-test-rlc-am-transmitter.cc` |
| `lte-rlc-um-e2e` | system | 1/69/0 | H | NET, SIM | `lte/test/lte-test-rlc-um-e2e.cc` |
| `lte-rlc-am-e2e` | system | 2/88/450 | H | NET, LOAD, SIM | `lte/test/lte-test-rlc-am-e2e.cc` |
| `epc-gtpu` | system | 1/0/0 | H | NET | `lte/test/epc-test-gtpu.cc` |
| `eps-tft-classifier` | unit | 132/0/0 | H | LOAD | `lte/test/test-epc-tft-classifier.cc` |
| `epc-s1u-downlink` | system | 8/0/0 | H | NET, SIM | `lte/test/epc-test-s1u-downlink.cc` |
| `epc-s1u-uplink` | system | 8/0/0 | H | NET, SIM | `lte/test/epc-test-s1u-uplink.cc` |
| `lte-epc-e2e-data` | system | 1/8/0 | H | MC, NET | `lte/test/test-lte-epc-e2e-data.cc` |
| `lte-antenna` | system | 25/0/0 | H | NET, SIM | `lte/test/test-lte-antenna.cc` |
| `lte-phy-error-model` | system | 2/8/20 | H | MC, NET, LOAD, SIM | `lte/test/lte-test-phy-error-model.cc` |
| `lte-mimo` | system | 4/0/0 | H | NET, SIM | `lte/test/lte-test-mimo.cc` |
| `lte-harq` | system | 2/0/0 | H | NET, SIM | `lte/test/lte-test-harq.cc` |
| `lte-rrc` | system | 7/46/0 | H | MC, NET, SIM | `lte/test/test-lte-rrc.cc` |
| `lte-x2-handover` | system | 8/152/0 | H | MC, NET, LOAD, SIM | `lte/test/test-lte-x2-handover.cc` |
| `lte-x2-handover-measures` | system | 4/10/22 | H | MC, NET, LOAD, SIM | `lte/test/test-lte-x2-handover-measures.cc` |
| `test-asn1-encoding` | unit | 11/0/0 | M | — | `lte/test/test-asn1-encoding.cc` |
| `lte-ue-measurements` | system | 1/17/0 | H | MC, NET, SIM | `lte/test/lte-test-ue-measurements.cc` |
| `lte-ue-measurements-piecewise-1` | system | 4/10/3 | H | NET, LOAD, SIM | `lte/test/lte-test-ue-measurements.cc` |
| `lte-ue-measurements-piecewise-2` | system | 8/12/12 | H | MC, NET, LOAD, SIM | `lte/test/lte-test-ue-measurements.cc` |
| `lte-ue-measurements-piecewise-3` | system | 1/0/0 | H | MC, NET, SIM | `lte/test/lte-test-ue-measurements.cc` |
| `lte-ue-measurements-handover` | system | 5/7/5 | H | MC, NET, LOAD, SIM | `lte/test/lte-test-ue-measurements.cc` |
| `lte-cell-selection` | system | 2/0/0 | H | MC, NET, SIM | `lte/test/lte-test-cell-selection.cc` |
| `lte-handover-delay` | system | 20/0/0 | H | MC, NET, SIM | `lte/test/test-lte-handover-delay.cc` |
| `lte-handover-target` | system | 2/2/0 | H | MC, NET, SIM | `lte/test/test-lte-handover-target.cc` |
| `lte-test-deactivate-bearer` | system | 1/0/0 | H | NET, SIM | `lte/test/lte-test-deactivate-bearer.cc` |
| `lte-downlink-power-control` | system | 15/0/0 | H | NET, SIM | `lte/test/lte-test-downlink-power-control.cc` |
| `lte-uplink-power-control` | system | 3/0/0 | H | NET, SIM | `lte/test/lte-test-uplink-power-control.cc` |
| `lte-frequency-reuse` | system | 45/0/0 | H | MC, NET, SIM | `lte/test/lte-test-frequency-reuse.cc` |
| `lte-interference-fr` | system | 8/0/0 | H | MC, NET, SIM | `lte/test/lte-test-interference-fr.cc` |
| `lte-cqi-generation` | system | 9/0/0 | H | MC, NET, SIM | `lte/test/lte-test-cqi-generation.cc` |
| `lte-carrier-aggregation` | system | 6/90/0 | H | NET, SIM | `lte/test/lte-test-carrier-aggregation.cc` |
| `lte-aggregation-throughput-scale` | system | 1/0/0 | H | NET, SIM | `lte/test/lte-test-aggregation-throughput-scale.cc` |
| `lte-ipv6-routing-test` | unit | 1/0/0 | H | MC, SIM | `lte/test/lte-test-ipv6-routing.cc` |
| `lte-carrier-aggregation-configuration` | system | 2/0/0 | H | MC, NET, SIM | `lte/test/lte-test-carrier-aggregation-configuration.cc` |
| `lte-radio-link-failure` | system | 4/0/0 | H | MC, NET, SIM | `lte/test/lte-test-radio-link-failure.cc` |

### nr (29)

NR timing, BWP configuration, link adaptation and radio resource allocation.

Link inputs include nr, lte, spectrum, buildings, propagation, mobility, config-store, virtual-net-device, point-to-point, applications, internet-apps, internet, bridge, traffic-control, csma, fd-net-device, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3, xml2.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `nr-system-test-configurations` | system | 9/0/0 | H | NET, SIM | `nr/test/nr-system-test-configurations.cc` |
| `nr-test-numerology-delay` | system | 6/0/0 | H | NET | `nr/test/nr-test-numerology-delay.cc` |
| `nr-test-fdm-of-numerologies-dl-4` | system | 4/0/0 | H | NET, SIM | `nr/test/nr-test-fdm-of-numerologies.cc` |
| `nr-test-fdm-of-numerologies-dl-2` | system | 4/0/0 | H | NET, SIM | `nr/test/nr-test-fdm-of-numerologies.cc` |
| `nr-test-fdm-of-numerologies-ul-4` | system | 4/0/0 | H | NET, SIM | `nr/test/nr-test-fdm-of-numerologies.cc` |
| `nr-test-fdm-of-numerologies-ul-2` | system | 1/0/0 | H | NET, SIM | `nr/test/nr-test-fdm-of-numerologies.cc` |
| `nr-test-sched` | system | 4/0/0 | H | NET | `nr/test/nr-test-sched.cc` |
| `nr-system-test-schedulers-tdma-rr-dl` | system | 16/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-tdma-rr.cc` |
| `nr-system-test-schedulers-tdma-rr-ul` | system | 16/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-tdma-rr.cc` |
| `nr-system-test-schedulers-tdma-rr-dl-ul` | system | 1/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-tdma-rr.cc` |
| `nr-system-test-schedulers-tdma-pf` | system | 48/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-tdma-pf.cc` |
| `nr-system-test-schedulers-tdma-mr` | system | 48/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-tdma-mr.cc` |
| `nr-system-test-schedulers-ofdma-rr` | system | 48/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-ofdma-rr.cc` |
| `nr-system-test-schedulers-ofdma-pf` | system | 48/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-ofdma-pf.cc` |
| `nr-system-test-schedulers-ofdma-mr` | system | 48/0/0 | H | NET, LOAD | `nr/test/nr-system-test-schedulers-ofdma-mr.cc` |
| `nr-antenna-3gpp-model-conf` | system | 32/0/0 | H | NET, SIM | `nr/test/nr-antenna-3gpp-model-conf.cc` |
| `nr-test-l2sm-eesm` | unit | 1/0/0 | M | — | `nr/test/nr-test-l2sm-eesm.cc` |
| `nr-lte-pattern-generation` | unit | 1/0/0 | M | — | `nr/test/nr-lte-pattern-generation.cc` |
| `nr-phy-patterns` | unit | 8/0/0 | M | SIM | `nr/test/nr-phy-patterns.cc` |
| `nr-test-sfnsf` | unit | 5/0/0 | L | — | `nr/test/nr-test-sfnsf.cc` |
| `nr-test-timings` | system | 5/0/0 | H | NET, SIM | `nr/test/nr-test-timings.cc` |
| `nr-spectrum-phy-test` | unit | 38/0/0 | M | SIM | `nr/test/nr-spectrum-phy-test.cc` |
| `nr-lte-cc-bwp-configuration` | unit | 1/0/0 | L | — | `nr/test/nr-lte-cc-bwp-configuration.cc` |
| `nr-mac-short-bsr-ce-test` | unit | 1/0/0 | L | — | `nr/test/nr-mac-short-bsr-ce-test.cc` |
| `nr-test-notching` | unit | 32/0/0 | M | — | `nr/test/nr-test-notching.cc` |
| `nr-realistic-beamforming-test` | system | 1/1/0 | H | NET, LOAD | `nr/test/nr-realistic-beamforming-test.cc` |
| `nr-uplink-power-control-test` | system | 3/0/0 | H | NET, SIM | `nr/test/nr-uplink-power-control-test.cc` |
| `nr-power-allocation` | system | 1/0/0 | H | NET, SIM | `nr/test/nr-power-allocation.cc` |
| `nr-test-harq` | system | 1/0/0 | H | NET | `nr/test/nr-test-harq.cc` |

### lr-wpan (10)

Low-rate radio MAC, PHY and acknowledgments.

Link inputs include lr-wpan, spectrum, propagation, mobility, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `lr-wpan-ack` | unit | 4/0/0 | M | IO, SIM | `lr-wpan/test/lr-wpan-ack-test.cc` |
| `lr-wpan-clear-channel-assessment` | unit | 1/0/0 | M | SIM | `lr-wpan/test/lr-wpan-cca-test.cc` |
| `lr-wpan-collision` | unit | 1/0/0 | M | SIM | `lr-wpan/test/lr-wpan-collision-test.cc` |
| `lr-wpan-energy-detection` | unit | 1/0/0 | M | SIM | `lr-wpan/test/lr-wpan-ed-test.cc` |
| `lr-wpan-error-model` | unit | 2/0/0 | M | SIM | `lr-wpan/test/lr-wpan-error-model-test.cc` |
| `lr-wpan-packet` | unit | 1/0/0 | M | — | `lr-wpan/test/lr-wpan-packet-test.cc` |
| `lr-wpan-plme-pd-sap` | unit | 1/0/0 | M | — | `lr-wpan/test/lr-wpan-pd-plme-sap-test.cc` |
| `lr-wpan-spectrum-value-helper` | unit | 1/0/0 | M | — | `lr-wpan/test/lr-wpan-spectrum-value-helper-test.cc` |
| `lr-wpan-ifs-test` | unit | 1/0/0 | M | SIM | `lr-wpan/test/lr-wpan-ifs-test.cc` |
| `lr-wpan-slotted-csmaca` | unit | 1/0/0 | M | SIM | `lr-wpan/test/lr-wpan-slotted-csmaca-test.cc` |

### wifi (18)

Wi-Fi PHY, contention, aggregation, channel and power control.

Link inputs include wifi, spectrum, propagation, mobility, energy, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `wifi-block-ack` | unit | 9/0/0 | M | SIM | `wifi/test/block-ack-test-suite.cc` |
| `wifi-devices-dcf` | unit | 1/0/0 | M | SIM | `wifi/test/channel-access-manager-test.cc` |
| `wifi-devices-edca` | unit | 1/0/0 | M | SIM | `wifi/test/channel-access-manager-test.cc` |
| `wifi-devices-tx-duration` | unit | 3/0/0 | M | — | `wifi/test/tx-duration-test.cc` |
| `wifi-power-rate-adaptation` | unit | 1/0/0 | M | SIM | `wifi/test/power-rate-adaptation-test.cc` |
| `wifi-devices` | unit | 17/0/0 | M | SIM | `wifi/test/wifi-test.cc` |
| `wifi-txop` | unit | 2/0/0 | M | SIM | `wifi/test/wifi-txop-test.cc` |
| `wifi-spectrum-wifi-phy` | unit | 3/0/0 | M | SIM | `wifi/test/spectrum-wifi-phy-test.cc` |
| `wifi-primary-channels` | unit | 2/2/2 | H | LOAD, SIM | `wifi/test/wifi-primary-channels-test.cc` |
| `wifi-aggregation` | unit | 4/0/0 | M | SIM | `wifi/test/wifi-aggregation-test.cc` |
| `wifi-error-rate-models` | unit | 16/0/0 | M | — | `wifi/test/wifi-error-rate-models-test.cc` |
| `wifi-transmit-mask` | unit | 19/0/0 | M | — | `wifi/test/wifi-transmit-mask-test.cc` |
| `wifi-phy-thresholds` | unit | 4/0/0 | M | SIM | `wifi/test/wifi-phy-thresholds-test.cc` |
| `wifi-phy-reception` | unit | 6/0/0 | M | SIM | `wifi/test/wifi-phy-reception-test.cc` |
| `wifi-inter-bss` | unit | 1/0/0 | M | SIM | `wifi/test/inter-bss-test-suite.cc` |
| `wifi-mac-ofdma` | unit | 18/0/0 | M | — | `wifi/test/wifi-mac-ofdma-test.cc` |
| `wifi-phy-ofdma` | unit | 6/0/0 | M | SIM | `wifi/test/wifi-phy-ofdma-test.cc` |
| `wifi-mac-queue` | unit | 1/0/0 | M | — | `wifi/test/wifi-mac-queue-test.cc` |

### wave (2)

Vehicular networking and channel operation.

Link inputs include wave, wifi, spectrum, propagation, mobility, energy, internet, bridge, traffic-control, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `wave-mac-extension` | unit | 4/0/0 | M | SIM | `wave/test/mac-extension-test-suite.cc` |
| `wave-80211p-ocb` | unit | 1/0/0 | M | SIM | `wave/test/ocb-test-suite.cc` |

### netanim (1)

Animation trace generation.

Link inputs include netanim, wimax, lte, applications, wave, point-to-point-layout, internet, bridge, traffic-control, wifi, lr-wpan, spectrum, buildings, propagation, uan, mobility, energy, csma, config-store, virtual-net-device, point-to-point, fd-net-device, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3, xml2.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `animation-interface` | unit | 2/0/0 | M | SIM | `netanim/test/netanim-test.cc` |

### mesh (5)

Mesh routing and regression scenarios.

Link inputs include mesh, internet, bridge, traffic-control, wifi, spectrum, propagation, mobility, energy, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `devices-mesh` | unit | 1/0/0 | M | — | `mesh/test/mesh-information-element-vector-test-suite.cc` |
| `devices-mesh-dot11s` | unit | 3/0/0 | M | SIM | `mesh/test/dot11s/dot11s-test-suite.cc` |
| `devices-mesh-dot11s-regression` | system | 5/0/0 | H | IO, NET | `mesh/test/dot11s/regression.cc` |
| `devices-mesh-flame` | unit | 2/0/0 | M | SIM | `mesh/test/flame/flame-test-suite.cc` |
| `devices-mesh-flame-regression` | system | 1/0/0 | H | IO, NET | `mesh/test/flame/regression.cc` |

### dsr (1)

Dynamic source routing and caches.

Link inputs include dsr, internet, bridge, traffic-control, wifi, spectrum, propagation, mobility, energy, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `routing-dsr` | unit | 9/0/0 | M | SIM | `dsr/test/dsr-test-suite.cc` |

### test (17)

Cross-module TCP, traffic control, Wi-Fi and tracing regressions.

Link inputs include test, lte, applications, csma-layout, dsr, flow-monitor, mesh, olsr, sixlowpan, internet-apps, point-to-point-layout, internet, bridge, traffic-control, buildings, config-store, csma, wifi, lr-wpan, spectrum, propagation, uan, mobility, energy, virtual-net-device, point-to-point, fd-net-device, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3, xml2.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `csma-system` | unit | 8/0/0 | M | SIM | `test/csma-system-test-suite.cc` |
| `fq-codel-queue-disc` | unit | 8/0/0 | M | SIM | `test/ns3tc/fq-codel-queue-disc-test-suite.cc` |
| `fq-cobalt-queue-disc` | unit | 8/0/0 | M | SIM | `test/ns3tc/fq-cobalt-queue-disc-test-suite.cc` |
| `fq-pie-queue-disc` | unit | 7/0/0 | M | SIM | `test/ns3tc/fq-pie-queue-disc-test-suite.cc` |
| `pfifo-fast-queue-disc` | unit | 4/0/0 | M | — | `test/ns3tc/pfifo-fast-queue-disc-test-suite.cc` |
| `ns3-tcp-cwnd` | system | 2/0/0 | H | IO, NET, SIM | `test/ns3tcp/ns3tcp-cwnd-test-suite.cc` |
| `ns3-tcp-interoperability` | system | 1/0/0 | H | IO, NSC, NET, SIM | `test/ns3tcp/ns3tcp-interop-test-suite.cc` |
| `ns3-tcp-loss` | system | 15/0/0 | H | IO, NET, SIM | `test/ns3tcp/ns3tcp-loss-test-suite.cc` |
| `ns3-tcp-no-delay` | system | 2/0/0 | H | NET, SIM | `test/ns3tcp/ns3tcp-no-delay-test-suite.cc` |
| `ns3-tcp-socket` | system | 2/0/0 | H | NET, SIM | `test/ns3tcp/ns3tcp-socket-test-suite.cc` |
| `ns3-tcp-state` | system | 9/0/0 | H | IO, NET, SIM | `test/ns3tcp/ns3tcp-state-test-suite.cc` |
| `nsc-tcp-loss` | system | 2/0/0 | H | IO, NSC, NET, SIM | `test/ns3tcp/nsctcp-loss-test-suite.cc` |
| `wifi-msdu-aggregator` | system | 1/0/0 | H | NET, SIM | `test/ns3wifi/wifi-msdu-aggregator-test-suite.cc` |
| `wifi-ac-mapping` | system | 4/0/0 | H | NET, SIM | `test/ns3wifi/wifi-ac-mapping-test-suite.cc` |
| `wifi-issue-211` | unit | 1/0/0 | M | SIM | `test/ns3wifi/wifi-issue-211-test-suite.cc` |
| `traced-callback-typedef` | system | 1/0/0 | H | NET | `test/traced/traced-callback-typedef-test-suite.cc` |
| `traced-value-callback` | unit | 1/0/0 | M | — | `test/traced/traced-value-callback-typedef-test-suite.cc` |

### aodv (4)

On-demand route discovery, caches and regression paths.

Link inputs include aodv, internet, bridge, traffic-control, wifi, spectrum, propagation, mobility, energy, network, stats, antenna, core, rt, gsl, gslcblas, m, sqlite3.

| Suite | Type | Q/E/F | Cost | Review | Registration source |
|---|---|---|---|---|---|
| `aodv-routing-id-cache` | unit | 1/0/0 | M | SIM | `aodv/test/aodv-id-cache-test-suite.cc` |
| `routing-aodv` | unit | 10/0/0 | M | SIM | `aodv/test/aodv-test-suite.cc` |
| `routing-aodv-regression` | system | 3/0/0 | H | IO, NET, SIM | `aodv/test/aodv-regression.cc` |
| `routing-aodv-loopback` | system | 1/0/0 | H | IO, NET, SIM | `aodv/test/loopback.cc` |
