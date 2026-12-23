#!/usr/bin/env bash
action=build
usage_args=''
description='Export L0 and configure E, then build once. An existing complete build is reused.'
source "$(dirname -- "$0")/common.sh"
jobs=${JOBS:-1}
[[ $jobs =~ ^[1-9][0-9]*$ ]] || die 'JOBS must be a positive integer'
resolve_image
out=$trial/results
if [[ -e $work || -e $out || -e $trial/incomplete ]]; then
    check_build
    exit 0
fi
archive=(git -C "$root" archive "$rev" -- . ':(exclude)build' ':(exclude)**/__pycache__/**' ':(exclude)__pycache__')
if ((dry)); then
    show "${archive[@]}"
else
    mkdir -p "$trial"
    mkdir "$trial/incomplete" "$work" "$out"
    printf '%s\n' "$rev" > "$out/commit.txt"
    printf '%s\n' "$id" > "$out/image-id.txt"
    "${archive[@]}" | tar -xf - -C "$work"
    [[ ! -e $work/build && -x $work/waf ]] || die 'Invalid L0 export'
fi
configure() {
    container rw /work "$out" bash -ec '
        cp /opt/python/toolchain.txt /results/
        dpkg-query -W > /results/packages.tsv
        test "$(gcc -dumpfullversion)" = 9.3.0
        test "$(g++ -dumpfullversion)" = 9.3.0
        test "$(python3 -V)" = "Python 3.9.7"
        ./waf --version | grep -F "2.0.21"
        ./waf --build-profile=debug --enable-examples --enable-tests --disable-python --cxx-standard=-std=c++17 configure
        cp build/config.log build/c4che/_cache.py build/c4che/build.config.py /results/'
}
build() { container rw /work "$out" ./waf "-j$jobs" -v build; }
if ((dry)); then configure; build; exit 0; fi
configure 2>&1 | tee "$out/configure.log"
check_cache
build 2>&1 | tee "$out/build.log"
[[ -x $work/$bin ]] || die 'Missing scenario executable'
sha256sum "$work/$bin" > "$out/scenario.sha256"
rmdir "$trial/incomplete"
