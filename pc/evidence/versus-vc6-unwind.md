# Versus unwind sections of VC6 functions

This note covers the exception cleanup code of the functions that [versus-vc6-9044.md](versus-vc6-9044.md)
covers. That note names three blocks of `.text`. The linker put the cleanup code of every object in a shared
region after them, from file offset 0x2c34d0, so the blocks do not reach it.

## What was checked

On 2026-12-22, for each of the 251 recorded VC6 unwind sections whose parent function is recorded (17,277 bytes):

1. The parent is a unit that cites `versus-vc6-9044.md`. Both units have the same source, toolchain and switches. The verifier
   rebuilds both from one object.
2. The retail bytes of the parent push exactly one address that lies inside the unwind section, within the
   first 40 bytes of the function. That address holds the frame handler stub, `mov eax, imm32` followed by `jmp`.
3. The `FuncInfo` structure that the stub loads has the magic number 0x19930520. Every cleanup funclet in its unwind
   map lies inside the same recorded section.

All 251 passed. A compiler emits the stub and the funclets while it compiles the function that installs them,
so the evidence for the function's compiler is evidence for its unwind section.

## What this does not establish

- It adds no independent evidence for VC6. A section is only as well supported as its parent.
- The bytes of an unwind section alone do not single out VC6. Later compilers were not compared on them.
- It does not cover a VC6 unwind section whose parent is not recorded, or whose parent does not cite
  `versus-vc6-9044.md`.
