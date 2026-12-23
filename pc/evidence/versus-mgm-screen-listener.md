# Versus MGM close-screen listener

The startup code at 0x10bdc5d0 calls the constructor at 0x10b2fdf0 with the static listener at 0x10c74e2c. The constructor installs the primary table 0x10be0f20 at offset zero and the second table 0x10be0f18 at offset 12. Slot 5 of the primary table points to 0x10b2fe40. It calls the menu-stack close routine at 0x10b269c0 and returns true, removing one argument. The adjacent deleting destructor at 0x10b2fe50 calls the class destructor at 0x10b2fe20. Slot zero of the secondary table points to 0x10b2fe70, which subtracts 12 from the receiver and jumps to that deleting destructor.

The following results use the project's VC7.0 13.00.9466 and VC7.1 13.10.3052 compilers on `src/versus/menus/mgm_screen_listener.cpp`. All rows use `/Gy /c`. The sizes are the complete raw COFF function sections, before linking.

| Compiler | Optimization | Callback section | Secondary destructor thunk |
| --- | --- | ---: | ---: |
| VC7.0 | /O2 | 16 | 8 |
| VC7.0 | /O1 | 10 | 8 |
| VC7.0 | /Od | 20 | 8 |
| VC7.1 | /O2 | 10 | 8 |
| VC7.1 | /O1 | 10 | 8 |
| VC7.1 | /Od | 20 | 8 |

At 0x10b2fe40 the callback occupies ten instruction bytes followed by six 0x90 bytes, up to the next independently referenced table target at 0x10b2fe50. Only VC7.0 /O2 emits those six NOP bytes in the callback section. Linking the two /O2 objects separately with retail LINK 7.00.9466 and an aligned following function preserves those NOP bytes for VC7.0 and fills the six-byte gap with 0xcc for VC7.1. Both compilers emit the same eight-byte adjusting thunk. Its attribution comes from the same derived class's primary table and its secondary deleting-destructor slot. The thunk is followed by linker 0xcc padding in retail. The NOP and 0xcc alignment bytes are excluded from the function lengths.


The complete listener has a reference-counted primary base and an event interface at offset 12. Its constructor at 0x10b2fdf0 installs the interface table, increments the reference count, and then installs the final primary and secondary tables. Destruction at 0x10b2fe20 restores three tables, including the intermediate secondary table at 0x10be0f10. The independently referenced primary and interface base deleting destructors at 0x10b266c0 and 0x10a509e0 restore the same final base tables. The secondary interface has a deleting destructor and an event method with one discarded argument.

VC7.0 /O2 /Ob1 /Gy produces exact ordinary COFF for the constructor (37 instruction bytes), destructor (21), callback (10) and primary deleting destructor (30). With ordinary /O2 and its default inline setting, the primary deleting destructor inlines the three table stores. Retail instead calls the complete destructor, which /Ob1 reproduces. /Ob0 leaves the base constructors and destructors out of line, contrary to retail. The VC7.0 /Ob1 sections include respectively 11, 11, 6 and 2 trailing NOPs. The VC7.1 /Ob1 sections have no such padding.

The ordinary VC7.0 COFF thunk contains a REL32 relocation against its weak external vector-deleting destructor symbol. Its COFF weak fallback names the scalar deleting destructor. VC7.0 LINK 7.00.9466 resolves both names to the same implementation. A second build with /GL and LINK /LTCG, rooting all five functions together, independently gives the same 106 function bytes after relocation. The linked receipt verifies the eight-byte thunk against that actual primary deleting destructor. The /GL switch serves to exercise the period linker's weak resolution in the gate. Both object modes reproduce these bytes.
