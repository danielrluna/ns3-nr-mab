# L0 environment and infrastructure

## Historical evidence

At legacy-v1.0, build/config.log records a Linux configuration on 2022-08-16
using Waf 2.0.21, Python hex 30907f0 (3.9.7), an Anaconda path and
`./waf --build-profile=debug --enable-examples --enable-tests configure`.
The bundled Waf launcher declares revision c6c9a875365426e5928462b9b74d40b5. build/c4che/_cache.py records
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

## Phase 1.1 preflight — 2026-12-23

On Ubuntu 26.04.1, lsblk showed a 100 GiB GPT disk (/dev/sda), a 1 MiB
sda1 and a 25 GiB sda2 starting at sector 4096. The ext4 root shared by
the checkout and home had 6,243,725,312 bytes available (5.82 GiB).
The remaining disk capacity was outside the partition. /tmp is tmpfs.
Four CPUs, 7.3 GiB RAM (5.7 GiB available) and 4 GiB unused swap were visible.

Host UID and GID were both 1001. Both subordinate ID files allocated
165536–231071 inclusive without overlap. AppArmor was enabled and
apparmor_restrict_unprivileged_userns was 1. Preserve both settings.
The APT simulation for podman, uidmap (mapping helpers), passt (pasta
networking) and fuse-overlayfs (storage fallback) proposed 24 additions,
including crun, netavark and slirp4netns, with no removals. The local
Podman candidate was 5.7.0+ds2-3build1. Runtime and storage driver
verification require installation and a rootless test.

A follow-up df -h check reported 5.4 GiB available on the unchanged root partition. The 20 GiB gate remains unmet.

## Provisioned host — 2026-12-23

The growpart dry run preserved sda1 (2048 sectors from 2048) and sda2
start 4096. Contiguous growth moved the last sector from 52426751 to
209715166. Kernel sector counts matched. Online resize2fs yielded
26,213,883 4 KiB blocks and 81,753,448,448 bytes available.
After index refresh APT installed 24 packages and updated login.defs
and passwd. Podman 5.7.0 reported rootless overlay storage under
$HOME/.local/share/containers/storage on the same ext4 filesystem.
Both live maps had 0 mapped to 1001 and 1–65536 to 165536–231071.
The pinned Ubuntu base ran id with keep-id and network disabled as
1001:1001. AppArmor and the user namespace restriction stayed enabled.

## L0 image attempt — 2026-12-23

The unchanged Dockerfile with PYTHON_JOBS=1 stopped at apt-get install
(exit 100). See $HOME/l0.nP7ljE0o/results/image-build.log on this VM.
libgcc-9-dev requires libasan5. The candidate 9.4.0-1ubuntu1~20.04.2
requires the matching gcc-9-base, conflicting with 9.3.0-10ubuntu2.
A disposable container on the same base confirmed both dependencies
with apt-cache show. A simulated compiler transaction with libasan5
at 9.3.0-10ubuntu2 showed a viable package plan. Proposed change:
add libasan5=$rev alongside libgcc-9-dev=$rev, preserving historical GCC.
The complete recipe remains unverified. No final image ID, toolchain
manifest or Waf outputs were produced. Retry in a fresh trial directory.

## L0 retry — 2026-12-23

Applied only the libasan5=$rev pin to satisfy the exact gcc-9-base
dependency without changing the compiler. The rootless retry uses
PYTHON_JOBS=1 and stores evidence under $HOME/l0.s4a89Pqo/results.
The first log remains in its original directory.

The retry passed both 9.3.0 compiler checks under set -e. APT reported
the following revisions in the failed build step.

| Package | Revision |
|---|---|
| gcc-9, g++-9, libasan5 | 9.3.0-10ubuntu2 |
| libsqlite3-dev | 3.31.1-4ubuntu0.7 |
| libgsl-dev | 2.5+dfsg-6+deb10u1build0.20.04.1 |
| libxml2-dev | 2.9.10+dfsg-5ubuntu0.20.04.10 |

The step exited 127 at useradd. An offline base container with the
Dockerfile PATH failed to resolve useradd. dpkg -S identified passwd
as the owner of /usr/sbin/useradd and the absolute path ran --help.
Proposed next change: invoke /usr/sbin/useradd directly, keeping PATH
unchanged. No package addition is indicated. Python, pkg-config checks,
the final image ID, package manifest and Waf remain pending.

SHA-256 evidence for the retry recipe and both image-build.log files

```
fa8690ee274a991fdbf4ce741e15ecf124a5307a185a0358c1c00778d9af2bd2  containers/legacy/Dockerfile
7ca59ab06d4754a787365dd3f7c94c2b27b5b8a86025eff5f9063dda3ce05db6  l0.nP7ljE0o/results/image-build.log
df14e2af59973c3517b56fdfe701b6e210b41757d5fbf81987f0767461d7f7b5  l0.s4a89Pqo/results/image-build.log
```

## Third L0 trial — 2026-12-23

The Dockerfile now invokes /usr/sbin/useradd directly because the configured
PATH excludes /usr/sbin. No change to the host, base image or target versions
was required for this fix. Podman used --layers=true and PYTHON_JOBS=1.
The failed APT/user creation layer had to run again. The evidence directory
is $HOME/l0.aCnHR9Tb/results. Both earlier log hashes were reconfirmed.

### Image and offline validation

Podman reused steps 2 and 3. The CPython archive checksum passed.
Image localhost/ns3-nr-mab:l0 has ID
`b8cca92d2416d1ed3af4c928e988e83f856a567002dc32e3e27f8f4b3259c43b`.
The default user is researcher. Offline keep-id execution confirmed UID/GID
1001. GCC and G++ reported 9.3.0 and CPython reported 3.9.7. This is a
source build instead of the historical Anaconda distribution. Optional
Python modules _curses, _curses_panel, _dbm, _gdbm, _tkinter, _uuid and
readline were unavailable. Historical module parity is unknown.

pkg-config reported SQLite 3.31.1, GSL 2.5 and LibXML2 2.9.10.
An independent C++17 probe wrote an in-memory SQLite row, checked
GSL J0(0) = 1 and parsed XML. packages.tsv records 151 dpkg entries.
toolchain.txt includes OS and version data. All 13 entries passed
`sha256sum -c ../SHA256SUMS` from the results directory.

SHA-256 for trial three

```
e8a9829f8da8eb591102305654cdcb2040fdf49dc9960140b223cda945328815  config.log
6d4ba2607f769fc063ed0a43e27fbf59e6adde07132e93575b5510f51c16ec26  configure.log
7b14cd360cf22400a9a8ae52e128948b23db8289c3c02495d05c92a230d593ac  image-build.log
b714a5abbba4b771356af2d52f6a0743e5fbefc5505e6b55010172017ad04589  packages.tsv
c0d7a6fb3b64920c76bf8502b9522811e3f85cc32612bd788de62eccc4fffecf  validation.log
```

### Configuration comparison and stop condition

The verified L0 archive excluded build and Python caches. The exported
waf matched the tagged launcher byte for byte. Runtime Waf 2.0.21 reported
edde20a6425a5c3eb6b47d5f3f5c4fbc93fed5f4. The documented offline configure
command succeeded with debug C++17, examples, tests, SQLite, GSL, XML and
threading enabled and Python bindings disabled. The work tree used 267 MiB,
results about 920 KiB and the filesystem had 75 GiB free.

| CXXFLAGS source | Effective flags |
|---|---|
| Tagged historical cache | `-Wall -g -O0 -std=c++17` |
| Trial three | `-O0 -ggdb -g3 -Wall -Werror -std=c++17 -fstrict-aliasing -Wstrict-aliasing` |

waf-tools/cflags.py supplies defaults when CXXFLAGS is empty. wscript
adds aliasing flags when CXXFLAGS is absent from the environment.
A historical environment override is plausible but unverified. Warnings
can now fail compilation. No numerical impact has been established.
Keep this trial intact. Review a separate configuration with explicit
historical CXXFLAGS and compare CCFLAGS and defines before building.

## Phase 1.2 — 2026-12-23

The [configuration comparison](L0-CONFIGURATION.md) supersedes the
environment override hypothesis above. The 2022 lock confirms the input
without an explicit standard. Trial E at $HOME/l0.XHt810GZ reproduced
the resulting flags with the same image by adding
`-e CXXFLAGS="-Wall -g -O0 -std=c++17"` to the offline podman run command.
Use E for the first authorized build and preserve A as a control.

## Build checkpoint — 2026-12-23

The [Phase 1.3 build](L0-BUILD.md) succeeded using E. Earlier failed
attempts and estimates above are historical records. Build resource
measurements cannot estimate the wall time of 21-cell simulations.

## L0 handoff — 2026-12-23

Use the [quickstart](QUICKSTART.md) and [container entry points](../../containers/legacy/README.md).
The fixed 1001 mapping describes the measured run. The helpers pass host
UID/GID and use Podman keep-id. The image and Dockerfile are unchanged.
A real Podman probe mounted E read-only, confirmed CXXFLAGS and uid/gid
1001 and persisted literal arguments in a separate host directory.
All 372 recorded ELF checksums matched. The scripts did not rebuild E.
Other IDs, Docker and the compatibility wrapper remain unverified on
real containers. No scientific workload was started.
