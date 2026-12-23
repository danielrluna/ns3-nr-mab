#!/usr/bin/env bash
action=run
usage_args='[--defaults | --option=value ... | -- ARGS...]'
description='One expensive 21-cell M3_v7 run. No arguments show help. Use --defaults explicitly for original defaults.'
source "$(dirname -- "$0")/common.sh"
resolve_image
if [[ -e $work ]] || ((!dry)); then check_build; fi
for arg in "${args[@]}"; do
    case $arg in
        --outputDir=*|--outputDir2=*)
            path=${arg#*=}
            [[ $path != /* && $path != *..* && -n $path ]] || die 'Use relative output directories under the new result directory' ;;
    esac
done
dest=$trial/runs/RUN/data
launch() { container ro /results "$dest" env LD_LIBRARY_PATH=/work/build/lib "/work/$bin" "${args[@]}"; }
if ((dry)); then launch; exit 0; fi
mkdir -p "$trial/runs"
run=$(mktemp -d "$trial/runs/run.XXXXXXXX")
dest=$run/data
mkdir -p "$dest/Results"
for arg in "${args[@]}"; do
    case $arg in --outputDir=*|--outputDir2=*) mkdir -p -- "$dest/${arg#*=}" ;; esac
done
printf 'Results: %s\n' "$run"
{
    printf 'revision=%s\nimage=%s\nruntime=%s\n' "$rev" "$id" "$version"
    show "/work/$bin" "${args[@]}"
    sha256sum "$work/$bin"
    date -u -Is
} > "$run/manifest.txt"
start=$SECONDS
rc=0
launch > "$run/stdout.log" 2> "$run/stderr.log" || rc=$?
printf '%s\n' "$rc" > "$run/exit-code.txt"
{ date -u -Is; printf 'elapsed_seconds=%s\n' "$((SECONDS-start))"; } >> "$run/manifest.txt"
if ((rc)); then printf 'Run failed (%s). Inspect %s/stderr.log\n' "$rc" "$run" >&2; fi
exit "$rc"
