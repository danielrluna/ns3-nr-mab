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
