# NS3-NR-MAB project status

## Phase 1 — L0 recovery preparation

On 2026-12-23, local and GitHub checks confirmed that `legacy-v1.0`
resolves to `7c74228a3a21be8949b1317235e1d202e83ba978`. The initial
preparation commit `7d1a06fe` was already published on `legacy/reproduction`.
The approved branch and tag strategy is recorded in the decisions below.
All 11 paths added since L0 are documentation, instructions or container
configuration. Scientific sources and historical campaigns are unchanged.

The [audit](docs/audits/2026-12-16-initial-audit.md) and [risk register](docs/project/RISKS.md)
are recorded. The [environment](docs/legacy/ENVIRONMENT.md) and
[container recipe](containers/legacy/README.md) are ready for a first trial.
Package indexes and source availability were checked. Image creation, Waf
configuration, compilation, tests and simulation remain unverified.
No historical or new numerical results have been validated.

**Blocked on infrastructure.** The review found 5.9 GiB free on the project filesystem.
Neither Podman nor Docker was found. Provision storage and an approved rootless
runtime, then verify the image and configure L0 offline before building.

See the [roadmap](docs/project/ROADMAP.md), [decisions](docs/project/DECISIONS.md)
and [change log](docs/project/CHANGELOG.md).
