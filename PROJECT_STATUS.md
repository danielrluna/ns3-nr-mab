# NS3-NR-MAB project status

## Phase 1.3 — Controlled L0 build

On 2026-12-23, local and GitHub checks confirmed that `legacy-v1.0`
resolves to `7c74228a3a21be8949b1317235e1d202e83ba978`. The initial
preparation commit `7d1a06fe` was already published on `legacy/reproduction`.
The approved branch and tag strategy is recorded in the decisions below.
The initial 11 paths added since L0 are documentation, instructions or container
configuration. Scientific sources and historical campaigns are unchanged.

The [audit](docs/audits/2026-12-16-initial-audit.md) and [risk register](docs/project/RISKS.md)
are recorded. The [environment](docs/legacy/ENVIRONMENT.md) and
[container recipe](containers/legacy/README.md) describe the recovery procedure.
Rootless Podman built the image on trial three. GCC/G++ 9.3.0, Python
3.9.7 and Waf 2.0.21 were verified. SQLite, GSL and XML probes passed.
Offline configuration succeeded in a clean tag export with 75 GiB free.

The [controlled build](docs/legacy/L0-BUILD.md) completed with Waf exit 0.
All 41 configured modules were built. The loader resolved 372 ELF artifacts
in the pinned image. The nr-energy test library has no test objects.
Next inventory registered tests and assess costs before targeted regression
validation. No tests or simulations have run. Functional and numerical equivalence remain open. The high-cost 21-cell scenario and variants require explicit authorization.

See the [roadmap](docs/project/ROADMAP.md), [decisions](docs/project/DECISIONS.md)
and [change log](docs/project/CHANGELOG.md).
