# L0 container tools

Start with the [quickstart](../../docs/legacy/QUICKSTART.md) for host
requirements, resource planning, storage and cleanup. The tooling checkout
contains the recipe. It never supplies simulator sources to the image.
The [Dockerfile](Dockerfile) pins Ubuntu 20.04 by digest, the GCC 9.3.0
family including libasan5 and the CPython 3.9.7 archive checksum. The
[build context filter](../../.dockerignore) excludes the historical tree.

From the checkout root, choose one runtime and an absolute path outside
Git. Omit L0_RUNTIME to prefer Podman automatically. The defaults below
illustrate a new workspace.

```bash
export L0_RUNTIME=podman
export L0_TRIAL="$HOME/.local/share/ns3-nr-mab/l0"
./containers/legacy/build-image.sh --dry-run
./containers/legacy/build-simulator.sh --dry-run
./containers/legacy/run-simulation.sh --dry-run --defaults
```

| Entry point | Behavior without --dry-run |
|---|---|
| [build-image.sh](build-image.sh) | Build localhost/ns3-nr-mab:l0 using PYTHON_JOBS=1. Save image records in a unique images/build.* directory. |
| [build-simulator.sh](build-simulator.sh) | Export legacy-v1.0 after checking its commit, exclude historical build and bytecode caches, configure E and build with JOBS=1 by default. Reuse a completed E trial without reconfiguration. |
| [run-simulation.sh](run-simulation.sh) | Display help without parameters. With --defaults or scenario arguments, run one explicitly authorized high-cost 21-cell scenario in a unique runs/run.*/data directory. |
| [common.sh](common.sh) | Internal Bash functions for argument handling, tag and image checks, cache validation and offline container mounts. |

All entry points accept --help, --dry-run and --runtime. Valid runtime
values are auto, podman, docker and podman-docker. The last invokes docker
and checks its Podman identity. L0_IMAGE selects the local image tag.
Once a trial is configured, its recorded image ID takes precedence.
Only local Linux rootless Podman has been exercised on real containers.

The compiler sees /work read-write and /results for logs and manifests.
The simulation sees /work read-only and /results as a new writable working
directory. Both run with --network=none, --pull=never, numeric host UID/GID
and Podman keep-id where applicable. The host checkout is never mounted.
The build uses `CXXFLAGS="-Wall -g -O0 -std=c++17"` and the
[configuration E](../../docs/legacy/L0-CONFIGURATION.md) debug profile.
The build log is verbose. Do not treat a failed trial as complete or
restart an active build. The incomplete marker stays on failure.

The [original build evidence](../../docs/legacy/L0-BUILD.md) records
the commands used before these helpers were introduced. The
[environment history](../../docs/legacy/ENVIRONMENT.md) explains the two
recipe fixes. [Scenario arguments](../../docs/legacy/M3-V7-USAGE.md)
must be reviewed before an authorized run. No helper launches a campaign.
