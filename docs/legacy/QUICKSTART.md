# Researcher quickstart for the L0 simulator

Use this guide to build the historical energy-aware 5G NR mMTC simulator
without installing the legacy compiler, libraries or Python on your host.
The repository supplies a recipe, not a hosted binary image. A fresh build
needs network access for the base image, Ubuntu packages and CPython.
Keep the old userspace offline afterwards. Use trusted code and inputs.

**M3_v7 is an expensive 21-cell experiment.** Even the defaults can be
expensive. No simulation wall time has been measured here. No step in
the setup sequence starts a simulation.

## 1. Prepare a local Linux amd64 machine

Use Bash, Git, GNU tar, coreutils, grep, cmp, a writable persistent
filesystem with executable files, and one local container runtime. Use
your ordinary user account. The helper scripts do not install packages,
invoke sudo or change security settings. Confirm your institution permits
the chosen runtime. Remote daemons, emulation and non-Linux hosts have
not been validated.

The observed VM exposed four x86-64 CPUs (Intel Core i5-10210U model),
7.25 GiB RAM, 4 GiB swap and a 100 GiB virtual disk with ext4, running
Ubuntu 26.04.1 and rootless Podman 5.7.0. Plan for at least 20 GiB
free across image storage and the workspace before the first build.
This allowance is not a simulation storage estimate. Inspect both mounts.

```bash
id
nproc
free -h
df -h "$HOME"
```

The [single-job debug build](L0-BUILD.md) took 1 h 40 min 24 s wall
time with a container memory peak of 2.39 GiB including cache, zero
container swap and 2.27 GiB of build files. This excludes image creation.
Hardware, caches and storage affect these values. Simulated seconds
describe model time and do not predict elapsed time.

### Choose one runtime

- **Rootless Podman (observed).** Use an existing rootless setup with
  subordinate UID/GID ranges, uidmap and a supported networking and
  storage backend. See the [host record](ENVIRONMENT.md). Verify that
  `podman info --format '{{.Host.Security.Rootless}}'` returns true.
  Check `podman unshare cat /proc/self/uid_map /proc/self/gid_map` and
  `df -h "$(podman info --format '{{.Store.GraphRoot}}')"`.
  Set `export L0_RUNTIME=podman`.
- **Docker Engine (intended).** Use an approved local daemon accessible
  to your user. Check `docker version`, `docker info` and the filesystem
  containing its Docker Root Dir. Set `export L0_RUNTIME=docker`.
  Access to a privileged daemon can grant host-level privileges. Follow
  local access policy. Bind mounts must be writable by your numeric
  UID/GID. Docker user namespace remapping and rootless Docker may require
  additional ownership mapping by the environment administrator.
- **podman-docker (intended).** If the docker command is a Podman
  compatibility wrapper, check `docker --version` for Podman and
  `docker info --format '{{.Host.Security.Rootless}}'`. Use
  `export L0_RUNTIME=podman-docker`. This uses docker with Podman's keep-id.
  A genuine Docker daemon is not required.

Automatic selection prefers the podman CLI on PATH, then docker. A CLI
failure does not silently switch image stores. Override with
`--runtime podman`, `--runtime docker` or `--runtime podman-docker` for
each script. Use the same engine and user throughout. Podman adds
`--userns=keep-id`. Both paths use the host numeric UID/GID for work
and results even though the image default account is researcher (1001).
Other IDs are supported by design but have not been tested on this VM.

## 2. Obtain the tooling and verify the scientific revision

```bash
git clone --branch legacy/reproduction https://github.com/danielrluna/ns3-nr-mab.git
cd ns3-nr-mab
git rev-parse HEAD
git rev-parse 'legacy-v1.0^{commit}'
export L0_TRIAL="$HOME/.local/share/ns3-nr-mab/l0"
```

The second hash must equal `7c74228a3a21be8949b1317235e1d202e83ba978`.
Record both hashes. Stay on a tooling revision containing these scripts.
Checking out the scientific tag alone removes the helpers. If a shallow
clone lacks the tag, fetch it with `git fetch origin tag legacy-v1.0`.
These new files must first be published for a remote clone to contain them.
For an unpublished review, start at the supplied local checkout.

Use a dedicated absolute trial path outside the checkout without colons
or symlinked subdirectories. Export L0_TRIAL again in new shells. Do not
share a trial between concurrent builds. Run these commands from the
repository root. Use --help for each entry point and --dry-run to preview
a command without starting a container or creating trial files. Previews
require a CLI on PATH and do not verify live image availability.

## 3. Create the toolchain and build the simulator

```bash
./containers/legacy/build-image.sh --dry-run
./containers/legacy/build-image.sh
./containers/legacy/build-simulator.sh --dry-run
./containers/legacy/build-simulator.sh
```

The image script uses the pinned Ubuntu manifest and one CPython build
job. It records the build log, recipe checksum and image ID under
`$L0_TRIAL/images/build.*/`. The tag defaults to localhost/ns3-nr-mab:l0.
Set L0_IMAGE consistently to choose another local tag. A new build can
move that image tag. Existing trials use their recorded ID. The base and
compiler pins do not freeze every APT dependency. Archive the exact image
and package manifest when long-term identity matters.

The simulator script exports the verified commit via git archive, excluding
build and Python caches. Its container sees the export at /work and a
separate writable /results. Only the image step needs networking. E uses
`CXXFLAGS="-Wall -g -O0 -std=c++17"`, Waf debug, examples and tests
enabled, Python bindings disabled and C++17 explicit. It checks the
toolchain and key cache settings, then invokes `./waf -j1 -v build`.
Compilation does not run tests. Only after reviewing RAM and available
CPUs consider a positive override such as
`JOBS=2 ./containers/legacy/build-simulator.sh` on a fresh trial.
See [configuration evidence](L0-CONFIGURATION.md) for differences from 2022.

## 4. Reuse an existing build

Set L0_TRIAL to the parent of work/ and results/ for a completed E
trial. Skip the image build. With a valid existing tree the following
command verifies the local image ID, source revision record, E cache and
executable presence, then returns without invoking Waf. If the trial is
empty it starts a fresh build, so inspect the preview first.

```bash
./containers/legacy/build-simulator.sh --dry-run
./containers/legacy/build-simulator.sh
./containers/legacy/run-simulation.sh --help
```

Keep the tree at /work inside the container. Do not import the checkout's
historical build directory. Check archived hashes separately to establish
binary identity. The checks for reuse are not a cryptographic audit of
every file. New builds store a scenario checksum in results/scenario.sha256.

## 5. Plan and authorize a single simulation

Review the [exact parameters and campaign caveats](M3-V7-USAGE.md).
Confirm site count, UE and BWP configuration, start and stop times,
traffic, RNG seed/run, intended output volume, CPU, RAM, swap and free
disk. Check for active jobs first. Set a wall-time budget, monitoring
interval, disk reserve and interruption policy appropriate to the site.
Do not infer a stall from elapsed time alone. Large experiments may need
HPC resources after characterization. Availability is not assumed.

```bash
./containers/legacy/run-simulation.sh
./containers/legacy/run-simulation.sh --dry-run --defaults
./containers/legacy/run-simulation.sh --dry-run --ueNumScenario=84 --simTime=60 \
  --RngSeed=1 --RngRun=1802483116679888 '--TxOffered=50000|100000|200000|400000|'
```

No arguments display usage. **Only after explicit authorization**, remove
`--dry-run` from exactly one reviewed preview to start that run.
`./containers/legacy/run-simulation.sh --defaults` passes no arguments to
the original binary. Supplying scenario arguments instead of --defaults
also starts one run. Quote each word containing pipes or spaces. After
`--` all words are passed literally, so put wrapper switches before it.
Never use a campaign loop or mix --defaults with scenario options.

The simulator runs directly from /work/build/scratch/NrMmtc-M3_v7 with
/work mounted read-only and LD_LIBRARY_PATH=/work/build/lib. Its working
directory is /results. Each invocation creates a unique host directory
`$L0_TRIAL/runs/run.XXXXXXXX/` and prints the actual path.

| Path in that directory | Purpose |
|---|---|
| data/ | Persistent writable bind mount, traces and primary flow reports |
| data/Results/ | Secondary report copies with default paths |
| manifest.txt | Scientific commit, image ID, runtime, shell-escaped command, binary checksum, UTC timestamps and elapsed seconds |
| stdout.log and stderr.log | Separate standard streams |
| exit-code.txt | Runtime exit code after normal wrapper completion |

Use distinct simple relative values for outputDir and outputDir2.
The wrapper creates them under data/. Absolute paths and values
containing two consecutive dots are rejected. Results persist after
container removal. Record resolved defaults from stdout and capture
resource observations alongside the manifest. An interrupted host shell
may leave incomplete logs or no exit code. Preserve partial evidence.

In a second terminal, use the selected CLI (docker for Docker or its shim).

```bash
engine=podman
"$engine" ps
"$engine" stats --no-stream
free -h
df -h "$L0_TRIAL"
du -sh "$L0_TRIAL"/runs/*
```

Repeat observations as needed. Record CPU, memory, swap and disk use,
progress in stdout.log and remaining budget. Samples can miss true peaks.
Use cgroup peaks when available. If a limit is reached, identify the exact
container with ps and use the site's approved stop procedure. Keep its
logs and check process state before any restart.

## 6. Troubleshooting and controlled cleanup

- Missing tag or mismatched commit: stop and verify the clone and remote.
  Never retarget the historical tag.
- Engine permission or mount errors: verify the runtime, mapping, mount
  ownership, executable filesystem and security profile. Do not disable
  AppArmor or run scripts with elevated privileges.
- APT or download errors: keep the image log and check connectivity,
  package availability and hashes before proposing a change. Do not
  substitute newer compilers silently.
- Missing image ID: locate the original runtime store or load a preserved
  copy. If rebuilding, select another trial and compare manifests.
- Interrupted build or changed cache: keep incomplete/ and the logs.
  Check for an active process before considering a new trial directory.
- Missing output: verify relative paths, exit status, free space, callback
  activation and stdout/stderr. Not all traces exist for every policy.
- Cleanup: inspect the specific trial, archive runs, logs, manifests and
  required image first. Stop only your own confirmed job. Containers use
  --rm. To retire a disposable build, move its entire inactive trial to
  a separate archive on the same filesystem and verify it before manual
  deletion. Use the selected engine's image rm only for a confirmed unused
  image ID. Avoid global prune operations and never clean the tagged tree.

## Limits of evidence

Rootless Podman built E with the documented manual procedure. The new
helpers were checked with previews, simulated CLI behavior, reuse and a
harmless bind-mount probe. A clean end-to-end wrapper build, Docker Engine,
podman-docker, other UID mappings and scenario execution remain unverified.
See [open risks](../project/RISKS.md). Historical functional and numerical
equivalence require controlled scientific comparisons.
