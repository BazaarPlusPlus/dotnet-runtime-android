#!/usr/bin/env bash
set -euo pipefail
test_root=$(cd "$(dirname "$0")" && pwd)
repository_root=$(cd "$test_root/../../../../../.." && pwd)
build_root=$(mktemp -d "${TMPDIR:-/tmp}/android-crypto-host.XXXXXX")
trap 'rm -rf -- "$build_root"' EXIT
: "${ANDROID_NDK_ROOT:?Set ANDROID_NDK_ROOT to an NDK containing jni.h}"
jni_header=$(find "$ANDROID_NDK_ROOT/toolchains/llvm/prebuilt" -path '*/sysroot/usr/include/jni.h' -print -quit)
test -n "$jni_header"
mkdir -p "$build_root/include"
cp "$jni_header" "$build_root/include/jni.h"
"${CC:-cc}" -std=gnu11 -DTARGET_ANDROID -ffunction-sections -fdata-sections \
    -Wno-unused-parameter -Wno-unused-function \
    -I"$build_root/include" -I"$test_root/stubs" \
    -I"$repository_root/src/native/libs/Common" -I"$repository_root/src/native" \
    "$test_root/host_init_test.c" -Wl,--gc-sections -pthread -o "$build_root/host-init-test"
"$build_root/host-init-test"
"$build_root/host-init-test" --legacy
