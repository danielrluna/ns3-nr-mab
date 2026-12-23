# NS3-NR-MAB project status

## L1 — Mandatory scientific validation and correction (planning only)

L0 closed at legacy-v1.1 (6dbf3528). The required L1 phase on
`legacy/scientific-validation` will investigate and correct scientific
limitations in the historical simulator before M1. No investigation,
implementation, test, compilation or simulation has begun in L1.
Next agree on a scoped validation protocol with the researcher.

## L0 — Preservation and handoff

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
The [test inventory](docs/legacy/L0-TEST-INVENTORY.md) records 337 suites
and 11,058 case registrations. Only help and list paths ran. No test
case, example or simulation executed. R12 remains open. No dedicated
FlowMonitor or MAB suite was identified. Functional and numerical
equivalence remain pending. Review the short Phase 1.4.2 list before
authorizing execution. The 21-cell scenario and its variants stay excluded.

See the [roadmap](docs/project/ROADMAP.md), [decisions](docs/project/DECISIONS.md)
and [change log](docs/project/CHANGELOG.md).

Historical behavioral references can be generated on demand. See the
[quickstart](docs/legacy/QUICKSTART.md), [scenario guide](docs/legacy/M3-V7-USAGE.md)
and [scripts](containers/legacy/README.md). Fresh wrapper builds, real Docker
compatibility and scenario execution remain unverified.
