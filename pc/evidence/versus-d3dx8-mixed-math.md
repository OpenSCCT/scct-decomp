# Versus D3DX8 math functions with assembly blocks

This note covers six D3DX8 math functions of Steam 252084 Versus that are C++ with assembly blocks
in them: the control flow, the locals, the calls and the return are compiled, and the source keeps
an `__asm` block only for the instructions the compiler does not write itself.

The DirectX 8.1 release archive `d3dx8.lib` has SHA-256
`39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28`. It names all six. The CodeView
S_COMPILE2_ST record of each member below identifies the Microsoft C++ front end 13.00.9176 and back
end 13.00.9178 for x86.

| Function | File offset | Section bytes | Release member | Section against retail |
| --- | ---: | ---: | --- | --- |
| `x86_D3DXMatrixMultiply` | `0x28dd16` | 227 | `obj\i386\d3dxmathx86.obj` | identical |
| `x86_D3DXMatrixMultiplyTranspose` | `0x28ddf9` | 142 | `obj\i386\d3dxmathx86.obj` | one byte differs |
| `x3d_D3DXMatrixInverse` | `0x295593` | 28 | `objd\i386\x3d_matx.obj` | identical |
| `x3d_D3DXVec3Project` | `0x295b6c` | 392 | `objd\i386\x3d_vec3.obj` | one byte differs |
| `x3d_D3DXVec3Unproject` | `0x295cf4` | 550 | `objd\i386\x3d_vec3.obj` | identical |
| `x3d_D3DXVec3Unproject_K7` | `0x295f1a` | 339 | `objd\i386\x3d_vec3.obj` | identical |

Identical means that every byte outside the relocation fields is equal. The member SHA-256 values are

- `d3dxmathx86.obj`: `d310389042a180b5ab60fa6ea01e8433b59f42c512be4931ee1fc223778a664f`
- `x3d_matx.obj`: `236e9910d230ac140d7503992b5318f6d0338924a8d6d699da2960a3fad84874`
- `x3d_vec3.obj`: `034fad4db434c62a9e6f8498caa63fb6ede42268bdc5435a12ea3c5978b2af80`

## The two functions that differ

- `x86_D3DXMatrixMultiplyTranspose`, byte `0x1e`: the 8.1 member loads the address that its aliasing
  test selected (`mov eax, [ebp-4]`), retail loads the output argument (`mov eax, [ebp+8]`).
- `x3d_D3DXVec3Project`, byte `0x111`: the 8.1 member reads the third coordinate with `movd`, retail
  with `movq`.

Retail therefore holds another version of these two than the 8.1 archive. Their units follow retail
and record no `original_compiler`: the archive does not prove which build produced them. They count
on their recorded recipe, by the ruling in [versus-recorded-recipe.md](versus-recorded-recipe.md).

## Switch tables

`x3d_D3DXVec3Project` and the two `x3d_D3DXVec3Unproject` functions each end in a compiler-generated
jump table of eight addresses, 32 bytes behind the return. The table is part of the COFF section and
of the unit. The verifier resolves every arm from the object's local symbols and compares it with
retail.

## Recompilation

The recorded compiler, 13.00.9466, rebuilds all six complete sections with `/O1 /Gy`.
With `/O2 /Gy` it rebuilds none of them. The VC7.1 compiler 13.10.3052 with `/O1 /Gy` rebuilds the
other four, but not `x3d_D3DXVec3Project` (389 of 392 bytes) and `x3d_D3DXVec3Unproject` (535 of 550).
