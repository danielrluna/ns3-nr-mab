# Change log

## 2026-12-23 — L0 preservation review

- Confirmed the local and GitHub L0 tag and the published preparation commit. Recorded the branch policy and separate L1, M1 and optional M2 milestones.
- Compared paths with L0, checked whitespace, local links and shell syntax, and screened the 11 added files for credentials and sensitive paths. No findings. No builds or simulations.
- Storage remains limited to 5.9 GiB free and neither container engine was on PATH. Provision expanded storage and an approved rootless engine before the first image trial.

## Phase 1 preparation — L0

- Verified local develop and legacy-v1.0 against 7c74228a and created legacy/reproduction.
- Recorded the audit, fourteen risks, version boundaries, validation gates and VM inventory. Added the progress documentation rule and an isolated container recipe.
- Checked Ubuntu package metadata, the Ubuntu image manifest and CPython source hash. Verified local links, 14 risk IDs, Bash and Dockerfile RUN shell syntax, and streamed Git export exclusions. The tracked diff against L0 was empty. No host package changes, image build, Waf execution or experiments.
- Next gate requires adequate disk space and an approved rootless container engine.

## 2026-12-16 — initial audit

Read-only inspection of the repository, build evidence, campaign commands and scientific implementation. No experimental measurements.
