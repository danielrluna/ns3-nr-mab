# L0 environment and infrastructure

## Historical evidence

At legacy-v1.0, build/config.log records a Linux configuration on 2022-08-16
using Waf 2.0.21, Python hex 30907f0 (3.9.7), an Anaconda path and
`./waf --build-profile=debug --enable-examples --enable-tests configure`.
The bundled Waf identifies revision 60e3f5f4. build/c4che/_cache.py records
GCC 9.3.0, /usr/bin/g++, -Wall -g -O0 -std=c++17, SQLite, GSL, XML,
threads, examples and tests enabled and Python bindings disabled.
src/nr/README.md requires SQLite development headers and semaphore.h for
the full profile. Original distro, package revisions and cluster parity are unknown.
The local snapshot contains June 2021 ns-3-dev and modified NR-v1.2.
Never use the historical cache to configure a new build.

## Candidate availability, amd64

The official [Focal main](https://archive.ubuntu.com/ubuntu/dists/focal/main/binary-amd64/)
and [universe](https://archive.ubuntu.com/ubuntu/dists/focal/universe/binary-amd64/)
Packages.xz indexes and main updates/security indexes were read during preparation.
The Docker registry returned the ubuntu:20.04 index digest in the Dockerfile.
Metadata availability does not prove successful package resolution.

| Component | Observed availability and decision |
|---|---|
| GCC/G++ | Pin gcc-9-base, cpp-9, gcc-9, g++-9, libgcc-9-dev and libstdc++-9-dev to 9.3.0-10ubuntu2. Updates offer 9.4.0-1ubuntu1~20.04.2. Fail on drift. |
| Python | Focal python3 is 3.8.2-0ubuntu2. Build [CPython 3.9.7](https://www.python.org/downloads/release/python-397/) from the official XZ archive. SHA-256 computed from the fetched bytes is pinned in the recipe. This does not reproduce Anaconda packaging. |
| SQLite | libsqlite3-dev 3.31.1-4, update 3.31.1-4ubuntu0.7 |
| GSL | libgsl-dev 2.5+dfsg-6build1 in universe |
| XML | libxml2-dev 2.9.10+dfsg-5, update 2.9.10+dfsg-5ubuntu0.20.04.10 |
| Other | make, pkg-config, libc development headers, wget, xz-utils, CA certificates, zlib, bzip2, LZMA, OpenSSL and libffi development files support detection and CPython. |

Use normal Focal candidates for packages with unknown historical revisions.
Preserve the installed manifest and image ID. APT indexes may change.
Archive a verified image externally before claiming repeatability. CPython
3.9.7 is unsupported. Keep runs offline and use trusted inputs only.

## VM snapshot at preparation

Ubuntu 26.04.1 amd64, G++ 15.2.0, Python 3.14.4, four available CPUs,
7.3 GiB RAM (5.3 GiB available), 4 GiB swap. Project filesystem /dev/sda2
has 25 GiB total and 6.2 GiB free, below the earlier 7.6 GB estimate.
/tmp is a 3.7 GiB tmpfs sharing RAM. Working tree including Git is 328 MiB.
Tracked file payload is 249,512,330 bytes before exclusions.
Host development packages for SQLite, GSL and XML were missing at audit.
No host installation is necessary for those libraries when using the image.

User ns3-bwp is UID/GID 1001. No docker, podman, newuidmap or newgidmap
found on PATH and no /var/run/docker.sock. Subordinate UID/GID allocations
each contain 65,536 IDs starting at 165536. AppArmor user namespace
restriction is 1. Check the approved runtime profile and actual rootless
operation before use. Do not disable system protections. Cgroup limits
were not readable at the standard root paths. No runtime was tested.
Prefer rootless Podman with keep-id. Rootless Docker is an alternative
after separate setup and bind ownership checks. Neither requires root Codex.

## Planning estimates, not measurements

| Additional use | Estimated GiB |
|---|---:|
| Image, layers and temporary CPython build peak | 1–3 |
| Isolated source tree | 0.3–0.5 |
| Full debug build including examples and tests | 6–12 |
| First traces and logs | 0.2–1 |
| Host reserve | 3 |

Plan for at least 20 GiB free across the relevant filesystems before a
full build. Check engine graph root, workspace and output mounts separately.
This is a conservative planning allowance, not a measured minimum.
Use persistent expanded storage, one job initially and monitor disk and RAM.
Measure bytes per pilot run before sizing campaigns. No campaign estimate
is reliable without trace settings and measured output rates.
