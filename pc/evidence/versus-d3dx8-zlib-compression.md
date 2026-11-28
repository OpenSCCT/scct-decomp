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
