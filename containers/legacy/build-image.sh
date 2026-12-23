#!/usr/bin/env bash
action=image
usage_args=''
description='Build the pinned L0 toolchain with one CPython job. No simulator compilation.'
source "$(dirname -- "$0")/common.sh"
cmd=("$engine" build --build-arg PYTHON_JOBS=1 -t "$image" -f "$root/containers/legacy/Dockerfile" "$root")
if ((dry)); then show "${cmd[@]}"; exit 0; fi
mkdir -p "$trial/images"
out=$(mktemp -d "$trial/images/build.XXXXXXXX")
printf 'Image records: %s\n' "$out"
sha256sum "$root/containers/legacy/Dockerfile" > "$out/Dockerfile.sha256"
"${cmd[@]}" 2>&1 | tee "$out/build.log"
inspect_image "$image" | tee "$out/image-id.txt"
