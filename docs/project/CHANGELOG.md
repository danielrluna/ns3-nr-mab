# Change log

## 2026-12-23 — L0 closed and L1 required

- Published the L0 tooling release legacy-v1.1 at 6dbf3528 and fast-forwarded develop. Created legacy/scientific-validation from that revision. L1 now precedes M1 and supersedes the earlier optional path.
- Documentation only. No tests, builds, simulations or scientific investigations. All risks remain open. Next agree on the L1 protocol.

## 2026-12-23 — L0 preservation decisions

- Separated the M1 port, M1.1 corrections, M2 research and optional M3 integration. L1 is optional. Recorded controlled contrasts and deferred historical behavioral measurements. No scientific execution.
- Added image, simulator and single-run wrappers, the external quickstart and a static M3_v7 reference. Reviewed 11,800 command lines. Recorded the candidate-center discrepancy as R16 without changing the source. Verified Bash syntax, previews, mock argument and error paths, Podman E reuse, bind persistence and 372 ELF checksums. Docker and fresh wrapper builds remain unverified. No tests, scenarios or campaigns ran. Next review the proposed tooling release.

## 2026-12-23 — Phase 1.4.1 L0 inventory (local review)

- Checked the E runner digest and inspected the parser. Used only help and typed listing in a read-only offline container. Matched 337 suites to source files and classified 11,058 case registrations. Reviewed seven energy example paths statically.
- No suites, examples or simulations ran. Costs remain estimates. R12 stays open. Review the [low-cost sequence](../legacy/L0-TEST-INVENTORY.md) before authorizing individual checks.

## 2026-12-23 — Phase 1.3 controlled L0 build

- Verified the local image and E checksums. Started the offline single-job verbose build with separate monitoring and logs. Waf exited 0 after 6,024 seconds. The container peaked at 2.39 GiB and used no swap.
- Checked E flags and defines on 1,685 compilations, 41 module outputs and 372 ELF hashes and loader listings. The nr-energy test library linked without test objects. See [build evidence](../legacy/L0-BUILD.md). Next inventory tests without running them. Adopted the 21-cell execution policy. Functional and numerical equivalence remain open. No tests or simulations executed.

## 2026-12-23 — Phase 1.2 L0 configuration comparison

- Rechecked the three build logs, trial A manifest, pinned tag and image. Verified CXXFLAGS inside a new offline container and in its Waf lock. Configure passed and all six E checksums verified.
- Compared all cache keys, generated headers and module selections. The historical lock confirms -Wall -g -O0. E matches effective global flags and definitions. Python probes and tooling still differ. Recommend E for a separately authorized verbose build. No simulator build or simulation.

## 2026-12-23 — L0 third image attempt

- Applied the verified /usr/sbin/useradd path and retained the base digest and compiler pins. Rechecked both prior log hashes. Started a layered rootless build with PYTHON_JOBS=1. The image built successfully. UID/GID 1001, compiler and interpreter versions, three library probes and Waf configuration passed. Verified all 13 trial checksums.
- The clean L0 configuration differs in CXXFLAGS from the historical cache. Review explicit flags before a fresh trial. No simulator build or simulation. Corrected the Waf launcher revision in the environment record against the tag.

## 2026-12-23 — L0 image retry

- Pinned libasan5 to the GCC 9.3.0 package revision to resolve the Focal dependency conflict. Preserved the first log and started a separate one-job build. GCC and G++ passed the version checks. The build stopped before Python at useradd (exit 127). An offline probe confirmed the PATH omission. Review the proposed absolute path before rebuilding. No Waf execution.

## 2026-12-23 — L0 image attempt blocked

- The one-job recipe stopped before CPython at APT exit 100. Verified the libasan5 dependency conflict in a disposable container and simulated matching the GCC pin. Review the proposed pin before retrying. No simulator configuration, compilation or simulation.

## 2026-12-23 — Phase 1.1 L0 provisioning

- Verified the growpart dry run and actual sectors, expanded ext4 and confirmed 76.14 GiB available.
- Installed Podman and helpers, verified subordinate mappings and ran id offline in the pinned Ubuntu image. AppArmor remained enabled. Next verify the toolchain and Waf before any simulator build.

## 2026-12-23 — Phase 1.1 L0 preflight

- Started at `0ed944a7` on a clean `legacy/reproduction`. Full Git fsck passed and the L0 tag matched. The streamed archive listing included waf and excluded build and Python caches.
- Checked block devices, free space, memory, CPU, subordinate IDs and AppArmor. Simulated the Podman install with APT. The root filesystem had 5.82 GiB available initially and 5.4 GiB on recheck.
- Obtain authorization for storage expansion and installation. Verify capacity and rootless operation before image creation and offline Waf configuration.

## 2026-12-23 — L0 preservation review

- Confirmed the local and GitHub L0 tag and the published preparation commit. Recorded the branch policy and separate L1, M1 and the then-optional M2 milestone (superseded by the six-version plan).
- Compared paths with L0, checked whitespace, local links and shell syntax, and screened the 11 added files for credentials and sensitive paths. No findings. No builds or simulations.
- Storage remains limited to 5.9 GiB free and neither container engine was on PATH. Provision expanded storage and an approved rootless engine before the first image trial.

## Phase 1 preparation — L0

- Verified local develop and legacy-v1.0 against 7c74228a and created legacy/reproduction.
- Recorded the audit, fourteen risks, version boundaries, validation gates and VM inventory. Added the progress documentation rule and an isolated container recipe.
- Checked Ubuntu package metadata, the Ubuntu image manifest and CPython source hash. Verified local links, 14 risk IDs, Bash and Dockerfile RUN shell syntax, and streamed Git export exclusions. The tracked diff against L0 was empty. No host package changes, image build, Waf execution or experiments.
- Next gate requires adequate disk space and an approved rootless container engine.

## 2026-12-16 — initial audit

Read-only inspection of the repository, build evidence, campaign commands and scientific implementation. No experimental measurements.
