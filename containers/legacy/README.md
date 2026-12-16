# L0 toolchain and offline recovery

Run from the repository root in Bash on amd64. These instructions assume
an approved rootless Podman installation, matching host UID/GID 1001 and
sufficient storage. Review [environment and sizing](../../docs/legacy/ENVIRONMENT.md)
first. Do not start a full build on the audited 6.2 GiB filesystem.
The engine needs network access only for image preparation. No repository
content is copied into the image. Use a fresh persistent directory per trial.

## 1. Preflight and online toolchain build

Set L0_STORAGE to an existing writable directory outside the checkout on
expanded storage. Inspect available space on both filesystems. Stop if
the engine is not rootless or storage has not been provisioned.

```bash
set -euo pipefail
: "${L0_STORAGE:?Set L0_STORAGE to an expanded persistent filesystem}"
test "$(id -u)" = 1001
test "$(id -g)" = 1001
test "$(podman info --format '{{.Host.Security.Rootless}}')" = true
graph=$(podman info --format '{{.Store.GraphRoot}}')
df -h "$graph" "$L0_STORAGE"
rev=7c74228a3a21be8949b1317235e1d202e83ba978
test "$(git rev-parse 'legacy-v1.0^{commit}')" = "$rev"
```

After reviewing capacity, continue in the same shell. This builds CPython
and the toolchain image only. The simulator is compiled separately.

```bash
trial=$(mktemp -d "$L0_STORAGE/l0.XXXXXXXX")
mkdir "$trial/work" "$trial/results"
out="$trial/results"
image=localhost/ns3-nr-mab:l0
podman build --build-arg PYTHON_JOBS=1 -t "$image" \
  -f containers/legacy/Dockerfile . 2>&1 | tee "$out/image-build.log"
image=$(podman image inspect --format '{{.Id}}' "$image")
printf '%s\n' "$image" > "$out/image-id.txt"
printf '%s\n' "$rev" > "$out/commit.txt"
```

## 2. Export clean sources and configure offline

The export uses the verified commit, excluding historical build and Python
caches. It ignores uncommitted files. No host checkout is mounted.
The container writes only to the private trial directories and temporary
storage. Keep the same absolute container path across invocations.

```bash
git archive "$rev" -- . ':(exclude)build' ':(exclude)**/__pycache__/**' \
  ':(exclude)__pycache__' | tar -xf - -C "$trial/work"
test ! -e "$trial/work/build"
test -x "$trial/work/waf"
run_l0() {
  podman run --rm --pull=never --network=none --userns=keep-id \
    --user 1001:1001 -e JOBS="${JOBS:-1}" \
    -v "$trial/work:/work:rw" -v "$out:/results:rw" "$image" "$@"
}
run_l0 bash -ec '
  cp /opt/python/toolchain.txt /results/
  sha256sum waf > /results/waf.sha256
  ./waf --version
  ./waf --build-profile=debug --enable-examples --enable-tests \
    --disable-python --cxx-standard=-std=c++17 configure
  cp build/config.log build/c4che/_cache.py /results/
' 2>&1 | tee "$out/configure.log"
grep -E '^(CC_VERSION|CXXFLAGS |ENABLE_(EXAMPLES|TESTS|PYTHON_BINDINGS|GSL|LIBXML2)|HAVE_SQLITE3)' "$out/_cache.py"
df -h "$graph" "$trial"
```

Verify GCC/G++ 9.3.0, Python 3.9.7, Waf 2.0.21, debug C++17,
SQLite/GSL/XML, examples and tests enabled and bindings disabled.
Stop on any mismatch. If configuration fails, inspect the private work
directory and configure.log. Start another trial in a fresh directory.

## 3. Full build only after capacity and configuration review

```bash
JOBS=1
run_l0 bash -ec 'test "$JOBS" -ge 1 && ./waf -j"$JOBS"' \
  2>&1 | tee "$out/build.log"
du -sh "$trial/work/build" "$out"
```

The helper and variables live in the current shell. Keep the trial path
and image ID for later reuse. Increase JOBS only after measuring peak use.
For future authorized tests use a distinct directory under /results per
run and Waf --cwd pointing there. Files persist in the host results directory.
Archive commands, effective parameters, exit codes and checksums with traces.
No campaigns are started by this recipe.
