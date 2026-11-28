# Versus MGM close-screen listener

The startup code at 0x10bdc5d0 calls the constructor at 0x10b2fdf0 with the static listener at 0x10c74e2c. The constructor installs the primary table 0x10be0f20 at offset zero and the second table 0x10be0f18 at offset 12. Slot 5 of the primary table points to 0x10b2fe40. It calls the menu-stack close routine at 0x10b269c0 and returns true, removing one argument. The adjacent deleting destructor at 0x10b2fe50 calls the class destructor at 0x10b2fe20. Slot zero of the secondary table points to 0x10b2fe70, which subtracts 12 from the receiver and jumps to that deleting destructor.

The following results use the project's VC7.0 13.00.9466 and VC7.1 13.10.3052 compilers on `src/versus_mgm_screen_listener.cpp`. All rows use `/Gy /c`. The sizes are the complete raw COFF function sections, before linking.

| Compiler | Optimization | Callback section | Secondary destructor thunk |
| --- | --- | ---: | ---: |
| VC7.0 | /O2 | 16 | 8 |
| VC7.0 | /O1 | 10 | 8 |
| VC7.0 | /Od | 20 | 8 |
| VC7.1 | /O2 | 10 | 8 |
| VC7.1 | /O1 | 10 | 8 |
| VC7.1 | /Od | 20 | 8 |

At 0x10b2fe40 the callback occupies ten instruction bytes followed by six 0x90 bytes, up to the next independently referenced table target at 0x10b2fe50. Only VC7.0 /O2 emits those six NOP bytes in the callback section. Linking the two /O2 objects separately with retail LINK 7.00.9466 and an aligned following function preserves those NOP bytes for VC7.0 and fills the six-byte gap with 0xcc for VC7.1. Both compilers emit the same eight-byte adjusting thunk. Its attribution comes from the same derived class's primary table and its secondary deleting-destructor slot. The thunk is followed by linker 0xcc padding in retail. Only the ten- and eight-byte bodies are credited.

