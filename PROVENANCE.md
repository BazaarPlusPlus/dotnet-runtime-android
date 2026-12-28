# Provenance

This repository is a **cold source archive** for the .NET 11 CoreCLR runtime used
by the BazaarPlusPlus Android toolchain. It is a single-commit snapshot without
upstream history. It is not a development fork, is not kept in sync with
`dotnet/runtime`, and accepts no contributions; report .NET issues upstream.

| | |
|---|---|
| Upstream project | <https://github.com/dotnet/runtime> |
| Snapshot revision | `def004750b532f2e81d8b6ff91d19b4d5a3c1b79` |
| Snapshot tree | `bef34369a148ddc5f974373e1fe8648c75381ee4` |
| Upstream base | `12e2dc84c3fec81acb741410c787f23d8c65e32d` (2026-09-07) |
| License | MIT, see `LICENSE.TXT` and `THIRD-PARTY-NOTICES.TXT` |
| Consumer | [`BazaarPlusPlus/bpp-android-toolchain`](https://github.com/BazaarPlusPlus/bpp-android-toolchain) |

## Changes relative to dotnet/runtime

The snapshot revision is **not** an official `dotnet/runtime` commit. It is a
downstream revision made of three commits on top of the upstream base, authored
by Jitsu for the LemonLoader Android port. GitHub serves it through the
`dotnet/runtime` fork network; it is not on any upstream branch.

1. `b85b9fbd264f0f25ab17f722162813ff7d0a1ea5`: initialize Android crypto with an
   explicit helper ClassLoader (`AndroidCryptoNative_InitWithClassLoader`).
2. `d5fc836352132463dc0d7187baa032eaf71c7aa0`: map native diagnostic source paths
   for Android builds.
3. `def004750b532f2e81d8b6ff91d19b4d5a3c1b79`: document the OpenSSL 3.5.9
   baseline for Bionic builds.

Together they touch nine files; `PATCHES.md` describes the rationale.

## Changes made by this archive

- Added this file.
- Omitted `.github/workflows/` and `.github/dependabot.yml`. They are upstream
  repository automation (scheduled jobs, backports, bots) that would otherwise
  run here. They are not part of the runtime build.

Every other file is byte-identical to the snapshot tree. To check, compare
against the original tree:

```sh
git fetch --depth 1 https://github.com/dotnet/runtime.git def004750b532f2e81d8b6ff91d19b4d5a3c1b79
git diff --stat FETCH_HEAD HEAD
```

Because this is a new root commit, `git rev-parse HEAD` here does not equal the
snapshot revision. Tools that pin the revision must use the value in the table.
