# Phase 1.3 — Controlled L0 build

## Inputs and isolation

The first build uses [configuration E](L0-CONFIGURATION.md) of
`legacy-v1.0` at `7c74228a3a21be8949b1317235e1d202e83ba978`.
The six E results passed SHA-256 verification. The active cache, lock,
generated configuration headers and Waf launcher matched the recorded
hashes. Podman reported rootless mode and the pinned local image ID.
There was no new configure command. Only E's work tree and a fresh
results directory were mounted. Older trials remain separate.

## Reproduction

Use Bash with a clean, already configured E export and the same image.
For another trial create a fresh E export first to avoid an incremental build.
The following foreground equivalent captures the Waf exit status before
any postprocessing. The monitored run used detached Podman, recording
metrics alongside the log in `$HOME/l0.XHt810GZ/build13.bFijkjK4`.

```bash
set -eu
trial=$HOME/l0.XHt810GZ
cd "$trial"
(cd results && sha256sum -c ../SHA256SUMS)
cmp results/_cache.py work/build/c4che/_cache.py
image=$(cat results/image-id.txt)
test "$image" = b8cca92d2416d1ed3af4c928e988e83f856a567002dc32e3e27f8f4b3259c43b
test "$(podman image inspect --format '{{.Id}}' localhost/ns3-nr-mab:l0)" = "$image"
test "$(podman info --format '{{.Host.Security.Rootless}}')" = true
out=$(mktemp -d "$trial/build13.XXXXXXXX")
podman run --rm --pull=never --network=none --userns=keep-id \
  --user 1001:1001 -e JOBS=1 -e CXXFLAGS="-Wall -g -O0 -std=c++17" \
  -w /work -v "$trial/work:/work:rw" -v "$out:/results:rw" "$image" bash -c '
  ./waf -j1 -v build > /results/build.log 2>&1
  rc=$?
  echo "$rc" > /results/waf.exit
  exit "$rc"'
```

The monitor sampled epoch seconds, container memory and swap bytes,
host MemAvailable and SwapFree in KiB every 15 seconds. Kernel cgroup
peaks include filesystem cache and container overhead. Filesystem free
space also reflects unrelated host activity. The build tree was measured
with du -sB1. The verbose log includes compiler and linker arguments.

## Results — 2026-12-23

| Observation | Measurement |
|---|---|
| UTC start and end | 14:10:29 to 15:50:53 |
| Elapsed | 6,024 s by shell clock, 1h40m22.770s by Waf |
| Waf exit and Podman exit | 0 and 0, last task 3195/3195 |
| VM before launch | 7,784,681,472 bytes RAM, 5,914,640,384 available, 4,294,963,200 swap, 401,408 used |
| Container memory peak | 2,563,309,568 bytes (2.39 GiB), no OOM events |
| Container swap peak | 0 bytes |
| Host swap | 390 samples, minimum free 4,193,780 KiB (520 KiB used) |
| /work/build allocated | 98,304 to 2,440,282,112 bytes |
| Filesystem available | 79,152,861,184 to 76,608,495,616 bytes |
| Diagnostics | No compiler warning or error diagnostics found in build.log |

The verbose log contained 1,685 g++-9 compilations and 372 links.
All compilation argument lists began with the E flags in order and
included every cached global define, including NS3_BUILD_PROFILE_DEBUG,
NS3_ASSERT_ENABLE and NS3_LOG_ENABLE. No -Werror, -fstrict-aliasing or
-D_DEBUG appeared in these compilations. Counts by source subtree include
examples and tests: nr 151, nr-energy 5, energy 22 and lte 208. The main
scenario compiled with -pthread and the XML include path. Its link used
-Wl,--no-as-needed and the four priority libraries. Shared library commands
used -shared. The E cache and lock stayed unchanged. A byte comparison
against the tag matched 3,863 regular files from src, scratch, examples,
waf-tools, waf and wscript excluding Python caches.

## Artifact inspection

All 41 [E modules](L0-CONFIGURATION.md) produced debug shared libraries.
The six expected exclusions remained brite, click, dpdk-net-device, mpi,
openflow and visualizer. There were 33 additional test libraries and
298 executables, including 282 in example directories. The 291 program
entries in build-status.py resolve after removing the ns3-dev- prefix
and -debug suffix on eight scratch entries. Use the actual file
`build/scratch/NrMmtc-M3_v7`. Seven additional executables are utilities
and device helpers including utils/ns3-dev-test-runner-debug.

The energy examples include energy-model-example,
energy-model-with-harvesting-example, basic-energy-model-test,
li-ion-energy-source, rv-battery-model-test and gppcom-nr-energy-demo.
A separate scratch/gppcom-nr-energy-demo also exists. The nr, energy,
lte and nr-energy test libraries exist. However, the nr-energy test
target has no object input in the linker log, no defined dynamic symbols
under nm -D --defined-only and an empty source list in src/nr-energy/wscript.
It establishes no dedicated test coverage.

The audit mounted the compiled work tree read-only in the same offline
image. With LD_LIBRARY_PATH=/work/build/lib, the glibc loader's --list
mode resolved all 372 executable ELF files and shared objects without
starting any program. The main scenario resolved the four priority
libraries locally plus GSL, gslcblas, SQLite and LibXML2. This check
does not exercise runtime paths, dynamic plugins or numerical behavior.

## Evidence

The local evidence directory contains build.log, waf.exit, container.id,
before, metrics, samples, loader.log and elf.sha256. Their SHA256SUMS
passed verification. Verify elf.sha256 from the build directory. All
372 entries passed. Keep the original logs and binaries outside Git.

Selected SHA-256 entries relative to the evidence or build directory

```
3bae23034eeb1c2eb092143201b19a3593d549f00ac0cffcfd1cfe5b1e0ce076  build.log
4ccc8d97ed1ed158a535e4c821648952dea2dda65869b9f5061cac130eb857ec  elf.sha256
9cbe61fb7a4159db7ef70c00a731855ab655f14708a74300e7a1dad87dd46734  ./examples/energy/ns3-dev-energy-model-example-debug
8608825521c7b523e2da3a61d56e67649dd033018904ff5012688c0a23e57ab6  ./examples/energy/ns3-dev-energy-model-with-harvesting-example-debug
3ba959bf18ef09234093b5af465f04691af6e2579890b29b6bb682402f45be86  ./lib/libns3-dev-energy-debug.so
3e1343114b925b2ab9d768dd69936a3a294ba15e6fec6580ca479e13e8db401a  ./lib/libns3-dev-energy-test-debug.so
4eba9d4e45337bb23bdaf755baceb95817d9f3b898f885c17dbf4298c22b851e  ./lib/libns3-dev-lte-debug.so
ab21705d8042267fdf465db65ac729892cbeff298b14cbdea5c7d59f8e13d0f8  ./lib/libns3-dev-lte-test-debug.so
88382afd16cfe4d174fadbc8dfcbf442f71a9ce05c47ebb23197f176b466952b  ./lib/libns3-dev-nr-debug.so
19c54b620e93473ddffe2411075bbbf9a69987331feed71aea7d9e1e78c5ab37  ./lib/libns3-dev-nr-energy-debug.so
e7da3570c4a54736e9fa12409997e9309c7e7709c1d7e51f2a1940440bc82c4f  ./lib/libns3-dev-nr-energy-test-debug.so
4e8c654d2987abdcb2cb31368338899c49f2b14e5b56ea89fb098332b418cc7a  ./lib/libns3-dev-nr-test-debug.so
fe05878988fa7e6fc1949338f002b2abf9121bb7b1c7c23bf0aed06d88aa8370  ./scratch/NrMmtc-M3_v7
33152a6c0292f42c16bac5a8dc3e727c49bcd8d327862c07af2634f2c5b82bef  ./scratch/gppcom-nr-energy-demo
0bb592e4fe9ab997db091f3f2dcacfee2eb7b4c4cd3ab6ecc9c242a3dcc6ad89  ./src/energy/examples/ns3-dev-basic-energy-model-test-debug
010e6aa924be61face93eebf0fe59ddad577fa90bdb0fe7a71996dd5eece64c2  ./src/energy/examples/ns3-dev-li-ion-energy-source-debug
596989357f0b33dbf432fa4fba950ef89f2b9ee7ef55b45be934aaa7f1d59c43  ./src/energy/examples/ns3-dev-rv-battery-model-test-debug
89ea5231df03566659287646d4e82dd33c1a647605014834781b26705808252a  ./src/nr-energy/examples/ns3-dev-gppcom-nr-energy-demo-debug
0825acf09d8bffdb319c0f0b579a3d3c5beb6acf0a03a3fa1df4b4bded399f80  ./utils/ns3-dev-test-runner-debug
```

## Next gate

Recommend Phase 1.4 for separately authorized test discovery and targeted
regression tests in the same image. Record test registration, failures
and skips. Treat custom energy validation as an open requirement. No
tests, examples, scenarios or campaigns were run in Phase 1.3. Build
success does not establish historical binary or scientific equivalence.

The high-cost 21-cell M3_v7 scenario and variants require explicit
authorization. Never use them as automatic post-build checks.
