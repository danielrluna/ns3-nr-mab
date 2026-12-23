# Shared Bash helpers for the L0 tools. Source only from the entry points.
set -euo pipefail
die() { printf 'L0: %s\n' "$*" >&2; exit 2; }
show() { printf '%q ' "$@"; printf '\n'; }
usage() {
    printf 'Usage: %s [--runtime auto|podman|docker|podman-docker] [--dry-run] %s\n' "${0##*/}" "$usage_args"
    printf '%s\n' "$description" 'Environment: L0_RUNTIME, L0_IMAGE, L0_TRIAL (absolute path outside checkout), JOBS (default 1).'
}
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd -P)
rev=7c74228a3a21be8949b1317235e1d202e83ba978
trial=${L0_TRIAL:-"$HOME/.local/share/ns3-nr-mab/l0"}
image=${L0_IMAGE:-localhost/ns3-nr-mab:l0}
runtime=${L0_RUNTIME:-auto}
dry=0
defaults=0
args=()
while (($#)); do
    case $1 in
        --help|-h) usage; exit 0 ;;
        --dry-run) dry=1 ;;
        --runtime) (($# >= 2)) || die 'Missing runtime'; shift; runtime=$1 ;;
        --runtime=*) runtime=${1#*=} ;;
        --defaults) [[ $action == run ]] || die 'Unexpected --defaults'; defaults=1 ;;
        --) shift; args+=("$@"); break ;;
        *) [[ $action == run && $1 == --?*=* ]] || die "Unexpected argument: $1 (see --help)"
           args+=("$1") ;;
    esac
    shift
done
if [[ $action == run ]]; then
    if ((!defaults && !${#args[@]})); then usage; exit 0; fi
    ((!defaults || !${#args[@]})) || die 'Use --defaults alone or supply scenario arguments'
else
    (( !${#args[@]} )) || die 'Scenario arguments belong to run-simulation.sh'
fi
[[ $trial == /* && $trial != *:* ]] || die 'L0_TRIAL must be an absolute path without colons'
trial=$(realpath -m -- "$trial")
[[ $trial != / && $trial != "$root" && $trial != "$root/"* ]] || die 'Choose a dedicated trial outside the checkout'
[[ $image != -* && -n $image ]] || die 'Invalid image reference'
[[ $(git -C "$root" rev-parse 'legacy-v1.0^{commit}') == "$rev" ]] || die 'Unexpected historical tag'
if [[ $runtime == auto ]]; then
    if command -v podman >/dev/null; then runtime=podman; else runtime=docker; fi
fi
case $runtime in
    docker|podman) engine=$runtime ;;
    podman-docker) engine=docker ;;
    *) die 'Unknown runtime (see --help)' ;;
esac
command -v "$engine" >/dev/null || die "Missing $engine CLI. Choose an installed runtime with --runtime"
if ((dry)) && [[ $engine == podman ]]; then
    version="preview only"
else
    version=$("$engine" --version) || die "Cannot identify $engine"
fi
pod=0
if [[ $engine == podman || ${version,,} == *podman* ]]; then pod=1; fi
[[ $runtime != podman-docker || $pod == 1 ]] || die 'docker does not identify as Podman'
uid=$(id -u)
gid=$(id -g)
if ((!dry)); then
    ((uid != 0)) || die 'Run as an ordinary user'
    if ((pod)); then
        [[ $("$engine" info --format '{{.Host.Security.Rootless}}') == true ]] || die 'Rootless Podman required'
    fi
fi
printf 'Runtime: %s (%s)\nTrial: %s\n' "$engine" "$version" "$trial"
for part in work results runs images; do
    [[ ! -L $trial/$part ]] || die "Refusing symlink under trial: $part"
done
work=$trial/work
bin=build/scratch/NrMmtc-M3_v7
flags='-Wall -g -O0 -std=c++17'
inspect_image() { "$engine" image inspect --format '{{.Id}}' "$1"; }
resolve_image() {
    local ref=$image
    if [[ -f $trial/results/image-id.txt ]]; then
        read -r ref < "$trial/results/image-id.txt"
        [[ $ref =~ ^(sha256:)?[a-f0-9]{64}$ ]] || die 'Invalid recorded image ID'
    fi
    if ((dry)); then
        id=$ref
    else
        id=$(inspect_image "$ref") || die 'Local image unavailable. Build it or select the original runtime and image'
        if [[ -f $trial/results/image-id.txt ]]; then
            [[ ${id#sha256:} == "${ref#sha256:}" ]] || die 'Recorded image ID mismatch'
        fi
    fi
    printf 'Image: %s\n' "$id"
}
check_cache() {
    local cache=$trial/results/_cache.py field
    for field in "CXXFLAGS = ['-Wall', '-g', '-O0', '-std=c++17']" "BUILD_PROFILE = 'debug'" \
                 "ENABLE_EXAMPLES = True" "ENABLE_TESTS = True" "ENABLE_PYTHON_BINDINGS = False" \
                 "HAVE_SQLITE3 = 1" "HAVE_GSL = 1" "HAVE_LIBXML2 = 1"; do
        grep -Fxq "$field" "$cache" || die "Configuration E mismatch: $field"
    done
    for field in NS3_BUILD_PROFILE_DEBUG NS3_ASSERT_ENABLE NS3_LOG_ENABLE; do
        grep -Eq "^DEFINES = .*'$field'" "$cache" || die "Missing define: $field"
    done
}
check_build() {
    [[ -x $work/$bin && -f $trial/results/image-id.txt && -f $trial/results/commit.txt ]] || die 'No complete L0 build here. Use build-simulator.sh or set L0_TRIAL'
    [[ $(cat "$trial/results/commit.txt") == "$rev" ]] || die 'Build revision mismatch'
    cmp -s "$trial/results/_cache.py" "$work/build/c4che/_cache.py" || die 'Waf cache missing or changed'
    check_cache
    [[ ! -e $trial/incomplete ]] || die 'Previous build incomplete. Preserve it and choose a fresh trial'
    printf 'Existing E executable: %s\n' "$work/$bin"
}
container() {
    local mode=$1 cwd=$2 dest=$3
    shift 3
    local -a cmd=("$engine" run --rm --pull=never --network=none)
    if ((pod)); then cmd+=(--userns=keep-id); fi
    cmd+=(--user "$uid:$gid" -e HOME=/tmp -e "CXXFLAGS=$flags"
          -v "$work:/work:$mode" -v "$dest:/results:rw" -w "$cwd" "$id" "$@")
    if ((dry)); then show "${cmd[@]}"; else "${cmd[@]}"; fi
}
