# The Extended 5GLENA-ns3 Framework
====================================

## Which legacy tag should I use?

| Tag | Purpose |
| --- | --- |
| [legacy-v1.0](https://github.com/danielrluna/ns3-nr-mab/tree/legacy-v1.0) (`7c74228`) | **Historical simulator source.** Use this snapshot to inspect the M3_v7 mMTC scenario, the NR energy model and the BWP selection policies. It is the source used by the L0 build scripts. |
| [legacy-v1.1](https://github.com/danielrluna/ns3-nr-mab/tree/legacy-v1.1) (`6dbf352`) | **Reproduction environment (L0).** Start here to build the v1.0 simulator with Docker or Podman. This tag adds container scripts, build records, a test inventory and a scenario guide. The simulator source is unchanged. |

Follow the [v1.1 quickstart](https://github.com/danielrluna/ns3-nr-mab/blob/legacy-v1.1/docs/legacy/QUICKSTART.md) for the container workflow.
The [L0 build](https://github.com/danielrluna/ns3-nr-mab/blob/legacy-v1.1/docs/legacy/L0-BUILD.md) compiled all 41 configured modules.
Test discovery listed available tests without running them. Numerical agreement with historical research results remains unverified.

### Research based on legacy-v1.0

Daniel Rodrigues de Luna confirmed that the simulator code preserved in `legacy-v1.0` was used to generate the results reported in both works below.

- **Doctoral thesis** — Daniel Rodrigues de Luna. *Particionamento Adaptativo de Banda em Sistemas 5G NR Utilizando Solução de Aprendizado de Máquina*. Universidade Federal do Rio Grande do Norte, Natal, Brazil, February 2023.
- **Submitted manuscript** — Daniel R. de Luna, Fuad M. Abinader, Augusto Venâncio Neto and Vicente A. de Sousa Jr. *Reinforcement Learning based Bandwidth Part Adaptation for New Radio massive Machine-Type Communication*. Submitted to *Annals of Telecommunications*.

The `legacy-v1.1` tooling was added later to reconstruct the build environment for this code.

## Table of Contents

1. [An overview](#an-open-source-extension)  
2. [Framework composition](#framework-composition)  
3. [Building the simulator](#building-the-simulator)  
4. [Running simulations](#running-simulations)  
5. [Documentation and references](#documentation-and-references)  
6. [Development version and contributions](#development-version-and-contributions)

---

## An Open Source Extension

This repository extends the **ns-3 network simulator** by integrating the **5GLENA framework (v1.2)** and an **energy consumption model** adapted from the [`mmwave-energy`](https://github.com/arghasen10/mmwave-energy) project.

The base code is derived from the **ns-3-dev version (June 2021)** and remains fully compatible with the 5GLENA 5G NR stack.  
This extended version introduces innovative features for **energy-efficient management of Bandwidth Parts (BWPs)** through **Multi-Armed Bandit (MAB)** algorithms operating in **both decentralized and centralized** modes.

The framework supports research on:
- 5G NR experimentation  
- IoT/mMTC traffic modeling  
- Machine Learning-based RRM (Radio Resource Management)  
- Energy-aware scheduling and BWP switching dynamics  

---

## Framework Composition

This version integrates three key components:

1. **ns-3-dev (June 2021)**  
   The discrete-event simulation core.

2. **5GLENA v1.2**  
   A 5G NR simulation framework implementing PHY/MAC/RLC layers with gNB–UE topology control and RAN slicing support.

3. **mmwave-energy Extension**  
   Energy profiling system derived from [`mmwave-energy`](https://github.com/arghasen10/mmwave-energy), extended to model BWP-specific power states and dynamic adaptation.

### New Functionalities

- **Decentralized BWP Management (MAB-based):**  
  Each UE autonomously selects its active BWP based on local performance rewards.

- **Centralized BWP Management (Near-RT RIC Integration):**  
  A control logic entity coordinates UE BWPs through centralized learning policies.

- **Energy State Profiling:**  
  Monitors instantaneous and accumulated power consumption across transmission, reception, idle, and sleep states per BWP.

---

## Building the Simulator

To build the simulation framework and included examples, use the standard *waf* system as in ns-3.

From the root directory (containing this README), execute:

```bash
./waf configure --enable-examples
./waf
```
The compiled binaries will be placed in the `build/` directory.

### Requirements

- GCC or Clang (C++17 or later)  
- Python 3.x  
- Make, Git, CMake (for optional modules)  
- ns-3 waf build system (included)

For custom options, refer to `doc/build.txt`.

---

## Running Simulations

The main simulation script is located in:


```bash
scratch/NrMmtc-M3_v7.cc
```

To execute it, run:

```bash
./waf --run "scratch/NrMmtc-M3_v7"
```

## Example Parameters

Example configurations can be modified directly in the script or via command-line arguments, e.g.:

```bash
./waf --run "scratch/NrMmtc-M3_v7 --MabOn=1 --ueNumScenario=50 --simTime=10"
```
## Documentation and References

Further documentation can be accessed through:

- **ns-3 Official Site:** [https://www.nsnam.org](https://www.nsnam.org)  
- **5GLENA Framework:** [https://cttc-lena.gitlab.io/5glena/](https://cttc-lena.gitlab.io/5glena/)  
- **Energy Model Source:** [https://github.com/arghasen10/mmwave-energy](https://github.com/arghasen10/mmwave-energy)  
- **API Reference (Doxygen):** [https://www.nsnam.org/doxygen/index.html](https://www.nsnam.org/doxygen/index.html)

Documentation includes:
- Tutorial and usage examples  
- Reference manuals  
- Developer guidelines for extending models  

---

## Development Version and Contributions

To clone or update this project:

```bash
git clone https://github.com/<yourusername>/5glena-ns3-bwp-mab.git
```

We encourage open collaboration and contribution to enhance:
- 5G NR models  
- RRM and energy algorithms  
- BWP adaptation strategies  
- Integration with near-RT RIC or MAESTRO platforms  

Refer to the ns-3 contribution guide:  
[https://www.nsnam.org/developers/contributing-code/](https://www.nsnam.org/developers/contributing-code/)

---
## Future Work and Planned Updates

This extended version of the simulator is currently based on **ns-3-dev (June 2021)** and **5GLENA v1.2**.  
Future releases aim to expand its capabilities and ensure alignment with modern open RAN paradigms.

### Planned updates include:

1. **Migration to newer ns-3 and 5G-LENA versions**  
   - Refactoring and validation of all custom modules (BWP management, MAB algorithms, and energy modeling) to ensure compatibility with the latest stable releases of the 5G-LENA framework and ns-3 core.  
   - Updating deprecated APIs and improving code structure for long-term maintainability.

2. **Compliance with the O-RAN Alliance specifications**  
   - Integration of interfaces to support interaction with **O-RAN RIC** components (near-RT and non-RT).  
   - Definition of **E2 nodes**, **xApp/rApp communication**, and standardized control messages for real-time RRM experimentation.  
   - Enabling this version to act as an **O-RAN-compliant simulation environment**, suitable for testing intelligent control strategies within open RAN architectures.

These updates are intended to make this repository a bridge between **academic network simulation** and **O-RAN-compliant testbed experimentation**.


## Acknowledgments

This work extends the contributions of:
- The **ns-3 Consortium**  
- The **CTTC 5GLENA Development Team**  
- The **mmwave-energy** authors  

The extended version has been developed in the context of research on **energy-aware BWP adaptation** and **machine learning-based 5G network optimization**.
