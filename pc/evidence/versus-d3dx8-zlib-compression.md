# Steam 252084 Versus D3DX zlib compression routines

The DirectX 8.1 SDK release archive identifies the code at Versus file offset
`0x223bb1` as `zcfree`. Its `zutil.obj` has SHA-256
`55a3bc591b4f2238fc65d513a3a1ca011c00f7257dfac6702ea1d190c44dfd34`.
The archive has SHA-256
`39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28`.
See [the signed SDK archive provenance](versus-d3dx81-stack-buffer.md).
The member's CodeView record identifies C++ frontend 13.00.9176 and backend
13.00.9178. Its COFF compiler ID is `0x001d23da`.

Resolving the archive's sole `zcfree` relocation to the retail
`MSVCR70.dll!free` import thunk at VA `0x10b8364a` gives all 11 bytes.
The deflate and inflate initializers also point to the callback.
VC7.0 RTM 13.00.9466 reproduces the complete body with size optimization
(`/O1 /Oi /Gy`). Controls `/O2 /Gy` and `/Od /Oy- /Gy` change its size.

## Deflate fast and slow paths

The same signed archive's `deflate.obj` has SHA-256
`dcb30452596f67a516f8b4c5c7b33c1400f13595a8e0336d5b9de2507c958978`.
Its CodeView frontend and backend versions and COFF compiler ID agree with
`zutil.obj`. The `deflate_fast` and `deflate_slow` object contributions
resolve to 686 and 892 consecutive retail bytes at file offsets
`0x222921` and `0x222bcf`.

The signed COFF records bind `fill_window`, `longest_match`,
`_tr_flush_block`, and `flush_pending` to retail VAs
`0x10b2269b`, `0x10b22553`, `0x10b250b8`, and `0x10b221b6`.
The `_dist_code` and `_length_code` symbols in the same archive's
`trees.obj` define 512- and 256-byte tables that match retail in full at
`0x10be0388` and `0x10be0588`. All call and table relocations agree in both
routines, retaining the original COFF addends.

The reconstruction adapts the publicly distributed
[zlib 1.1.3 sources](https://zlib.net/fossils/zlib-1.1.3.tar.gz).
Both routines rebuild with VC7.0 RTM 13.00.9466 and `/O1 /Oi /Gy`, using
the compression helpers in the same translation unit. Those private helpers
give the compiler visibility of their register calling conventions. The
`/O2 /Gy` control emits different bodies and sizes.
