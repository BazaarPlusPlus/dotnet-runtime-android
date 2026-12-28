# Runtime Fork

The embedded .NET 11 baseline is `b85b9fbd264f`, including the explicit
`AndroidCryptoNative_InitWithClassLoader` adaptation. Consumer manifests pin the
exact pack source; later upstream merges on main are independent of this baseline.

## Android native diagnostic paths

`eng/native/configurecompiler.cmake` maps the runtime source and native build
directory to `/src/runtime` for Android toolchains, including Linux Bionic builds.
`-ffile-prefix-map` retains useful filenames in assertions and JIT diagnostics
while removing machine-specific prefixes from both macros and debug information.
No diagnostics are disabled and no compiled binaries are rewritten.

Loader owns runtime-pack building, validation and publication. Its CI validates
the final native inputs for source/output path leakage, AArch64 and 16 KiB segment
alignment. Compiler probes cover both C and C++ `__FILE__` values; ART/TLS device
acceptance remains separate. Remove this adaptation when upstream provides the
same mapping for these builds.

## Bionic OpenSSL security baseline

Embedded Bionic packs require OpenSSL 3.5.9 LTS or later reviewed security updates
in the 3.5 series. Loader's checksum-pinned source builder owns the exact input,
Android API 26 configuration, stable paths and 16 KiB alignment. OpenSSL 3.5.4
packs predate the security fixes and must not be selected for new Loader releases.
Android JNI crypto does not use this OpenSSL dependency.

This source release advances the pack identity for the security baseline; CoreCLR
and the crypto shim implementation retain the preceding source baseline. Both
profiles are rebuilt by CI and published under a new source-derived tag so existing
source-keyed caches cannot silently reuse old packs. Never replace published assets.
