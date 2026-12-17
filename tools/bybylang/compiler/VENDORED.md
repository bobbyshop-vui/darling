Vendored bybylang compiler source (MIT, see LICENSE).

Source: <https://github.com/bobbyshop-vui/bybylang>, commit
`4d4984dab27ccbb83a253d88a2d6f9a8d5a89107` (version 3.33.0) — the same snapshot
the Network endpoint build vendors under `src/external/bybylang`.

Included: `bybylang.nim` alone. It is the standalone compiler: it tokenises the
language and generates Nim, which the host toolchain then compiles.

Removed on purpose: the GPU backends (Metal, Vulkan and CPU), their kernel and
shader sources, the micro-kernel VM, the `session:`/GPU syntax and the
probe/static-check helpers. Nothing this directory builds uses them; the Darling
libraries written in bybylang need only the language syntax.

Excluded on purpose: the built binary, `demo/`, `tests/`, `kernels/*.spv`
(compiled shader blobs), `distributed*.nim`, `mapped_file.nim`,
`probe_weights.nim`.

The repository itself is never cloned or modified by the build: Darling compiles
this copy with a system Nim (`cmake/darling_bybylang.cmake`).
