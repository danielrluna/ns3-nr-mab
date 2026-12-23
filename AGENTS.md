# NS3-NR-MAB — Project Instructions

## Project objectives

- Modernize the extended ns-3 and 5G-LENA simulator.
- Preserve previous scientific experiments.
- Support energy-efficient BWP adaptation for mMTC.
- Support centralized and decentralized MAB algorithms.
- Investigate integration with O-RAN and Near-RT RIC.
- Support the development of the final scientific paper.

## Legacy framework

- ns-3-dev (June 2021).
- 5G-LENA v1.2.
- Waf build system.
- Custom NR energy consumption model.
- Main scenario: scratch/NrMmtc-M3_v7.cc.

## Development rules

- Preserve the original implementation.
- Perform development on dedicated branches.
- Never force-push or overwrite Git history.
- Do not modify main without explicit authorization.
- Do not commit or push without authorization.
- Avoid committing generated build files.
- Document all relevant code changes.
- Prefer incremental changes over complete rewrites.
- Request authorization before installing system packages.

## Scientific reproducibility

- Preserve previous simulation parameters.
- Record software versions and dependencies.
- Record random seeds and simulation configurations.
- Preserve original experimental results.
- Validate changes against the legacy implementation.
- Document differences between simulator versions.
- Never fabricate experimental results.

## Priorities

1. Audit the existing codebase.
2. Reproduce the legacy environment.
3. Identify custom simulator modifications.
4. Plan the migration to modern ns-3 and 5G-LENA.
5. Validate the migrated implementation.
6. Execute new experimental campaigns.
7. Support the final scientific publication.

## Communication

- Communicate with the researcher in Portuguese.
- Write source code and technical documentation in English.
- Explain technical decisions and their implications.
- Report limitations, errors and unresolved issues.

## Progress documentation

- After every significant development step, update PROJECT_STATUS.md and docs/project/CHANGELOG.md in English. Record the scientific version, evidence, tests actually run, outstanding blockers and next action.
- Keep docs/project/ROADMAP.md, DECISIONS.md, RISKS.md and docs/legacy/ENVIRONMENT.md consistent when scope, decisions, risk evidence or dependencies change. Preserve dated audits as historical records.
- Distinguish verified behavior, hypotheses and recommendations. Keep L0 immutable and report L1, M1 and any future M2 results separately.

## Computational Cost and Simulation Execution Policy

The historical simulation scenario located at:

    scratch/NrMmtc-M3_v7.cc

implements a 21-cell network topology and has a significant computational cost, even when operating with a reduced number of UEs or a short simulation duration.

The same considerations apply to its historical duplicates, derived scenarios and future variants that preserve the original multicellular topology.

### Execution restrictions

- Never automatically execute NrMmtc-M3_v7 or its variants during compilation checks, routine debugging, automated testing or general validation procedures.
- Explicit user authorization is required before executing these scenarios.
- Never automatically launch experimental campaigns, parameter sweeps or multiple simulation replications.
- Building a simulation executable does not constitute authorization to execute it.
- Authorization to execute an individual simulation does not imply authorization to execute an entire campaign.

### Validation strategy

Prioritize computationally inexpensive validation methods in the following order:

1. Static code inspection.
2. Independent analytical validation.
3. Unit tests.
4. Lightweight integration tests.
5. Existing small-scale simulation examples.
6. Minimal single-cell scenarios.
7. Controlled multicellular simulations.
8. Full-scale experimental campaigns.

Whenever possible, validate individual scientific components independently before integrating them into the complete historical scenario.

Before executing automated test suites, inspect their scope, dependencies and expected computational cost.

Avoid executing all available test suites indiscriminately.

### Resource management

Before running computationally expensive simulations:

- Verify available CPU, RAM, swap and disk space.
- Identify the number of cells, UEs and BWPs.
- Identify the simulated duration and traffic parameters.
- Estimate computational cost whenever sufficient measurements are available.
- Clearly distinguish simulated time from wall-clock time.
- Define appropriate execution limits and monitoring procedures.
- Avoid uncontrolled parallel execution.

For authorized simulation runs, record whenever possible:

- Wall-clock execution time.
- Simulated time.
- Peak memory consumption.
- CPU utilization.
- Swap utilization.
- Storage consumption.
- Execution status and exit code.
- RNG seed and run number.
- Simulation parameters.
- Git commit and container image identifier.

### Scientific preservation

- Preserve the original 21-cell topology during historical L0 reproduction.
- Do not silently reduce the number of cells, UEs, BWPs or simulated duration to accelerate validation.
- Clearly identify reduced scenarios as functional validation scenarios rather than historical reproductions.
- Do not modify scientific parameters solely to make automated tests complete faster.
- Keep lightweight validation scenarios separate from the original historical implementation.

### Experimental infrastructure

The local virtual machine is primarily intended for development, compilation, debugging, functional validation and small-scale experiments.

Large-scale simulations and experimental campaigns should preferably be planned for suitable high-performance computing infrastructure after computational costs have been characterized.

Do not assume that HPC infrastructure is available.

### Long-running operations

- Preserve execution logs and intermediate results.
- Avoid restarting long-running operations unnecessarily.
- Check whether an existing process is still running before launching another instance.
- Do not interpret a long execution time alone as evidence of a stalled simulation.
- Investigate resource utilization and execution progress before recommending interruption.
