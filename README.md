# NS3-NR-MAB

This research repository preserves an extended ns-3 and 5G-LENA simulator
for studying energy-aware bandwidth part (BWP) selection in 5G NR massive
machine-type communications (mMTC). It combines a custom radio energy
model derived from [mmwave-energy](https://github.com/arghasen10/mmwave-energy)
with fixed and random reference policies, decentralized multi-armed bandits
(MAB) and two centralized variants. Central decisions occur inside the
simulator. External Near-RT RIC and E2 interoperability remain research goals.

## Getting started

Use the tooling branch for these commands. The scripts obtain scientific
sources from the immutable tag `legacy-v1.0`. On Linux amd64, choose rootless
Podman or Docker Engine. Read the [researcher quickstart](docs/legacy/QUICKSTART.md)
for prerequisites, storage, runtime selection and reuse.

```bash
git clone --branch legacy/reproduction https://github.com/danielrluna/ns3-nr-mab.git
cd ns3-nr-mab
./containers/legacy/build-image.sh
./containers/legacy/build-simulator.sh
./containers/legacy/run-simulation.sh --dry-run --defaults
```

The last command prints a plan. **The M3_v7 scenario has 21 cells and
high computational cost even with few UEs.** Review the
[scenario reference](docs/legacy/M3-V7-USAGE.md) and obtain explicit
authorization for a single run. Never start campaigns from the historical
scripts as a routine check.

## What has been recovered

L0 uses the June 2021 ns-3-dev snapshot, 5G-LENA NR-v1.2, Waf 2.0.21,
GCC/G++ 9.3.0, C++17 and Python 3.9.7. Exact upstream revisions and the
original operating system remain uncertain. The reconstructed Ubuntu 20.04
environment built all 41 configured modules with [configuration E](docs/legacy/L0-CONFIGURATION.md).
See the [build record](docs/legacy/L0-BUILD.md) and
[test inventory](docs/legacy/L0-TEST-INVENTORY.md). Test discovery did
not execute test cases. Energy attribution, BWP transitions, random streams,
controller timing and numerical equivalence remain open research questions.

## Repository map

| Location | Contents |
|---|---|
| [src](src) | ns-3 modules including [NR](src/nr), [NR energy](src/nr-energy), [LTE](src/lte) and [energy](src/energy) |
| [scratch](scratch) | [Historical M3_v7](scratch/NrMmtc-M3_v7.cc) and related scenarios |
| [ScriptsCampaign](ScriptsCampaign) and [ScriptsPlot](ScriptsPlot) | Archived campaign generation, cluster commands and analysis. Paths and repeated arguments require review. |
| [containers/legacy](containers/legacy/README.md) | Toolchain recipe and Bash helpers |
| [docs/legacy](docs/legacy) | Environment evidence, build, inventory and operating instructions |
| [docs/project](docs/project) | Decisions, risks, roadmap and change log |
| build/ | Historical build evidence in the original tree. Never reuse it as a new build. |

## Research plan

[Project status](PROJECT_STATUS.md) and the [roadmap](docs/project/ROADMAP.md)
separate historical preservation (L0), mandatory legacy validation and corrections (L1),
a future CMake/API port retaining historical logic (M1), scientific corrections
(M1.1), new contributions to be discussed (M2), and optional external O-RAN
integration (M3). Keep changes on dedicated branches and follow [AGENTS.md](AGENTS.md).

## License, attribution and resources

The repository includes the [GNU General Public License version 2](LICENSE).
Consult individual source notices and the [NR license section](src/nr/README.md)
for applicable terms. Retain upstream authorship and license notices.
We acknowledge the ns-3 Consortium, CTTC 5G-LENA team and mmwave-energy
authors. See [AUTHORS](AUTHORS), [contribution guidance](CONTRIBUTING.md),
[ns-3](https://www.nsnam.org), [Doxygen](https://www.nsnam.org/doxygen/index.html)
and [5G-LENA](https://cttc-lena.gitlab.io/5glena/). Upstream documentation
can describe APIs newer than this snapshot.
