// Work item 0327: Versus RVA 0x10c310.
#include "../../build.h"
#include "../../../unreal_types.h"

// Maps a key code to an internal code; returns 0 for unmapped keys.
// Neutral name: the caller and meaning of the output codes are not recovered.
UBOOL MapKeyCode_10c310(INT Key, DWORD *Out)
{
    switch (Key) {
    case 0x08: case 0x1b: case 0x2e: case 0xc9: *Out = 0x81; return 1;
    case 0x11: *Out = 0x11; return 1;
    case 0x70: *Out = 0x54; return 1;
    case 0x21: case 0x26: case 0xd4: *Out = 0x26; return 1;
    case 0x27: case 0xd5: *Out = 0x27; return 1;
    case 0x22: case 0x28: case 0xd6: *Out = 0x28; return 1;
    case 0x25: case 0xd7: *Out = 0x25; return 1;
    case 0x24: case 0xc8: *Out = 0x83; return 1;
    case 0x0d: case 0x20: case 0xca: *Out = 0x80; return 1;
    case 0x23: case 0xcb: *Out = 0x82; return 1;
    case 0xd3: *Out = 0x84; return 1;
    case 0xff: *Out = 0x8a; return 1;
    }
    if ((Key >= 'A' && Key <= 'Z') || (Key >= '0' && Key <= '9')) {
        *Out = 0;
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_10c310(INT Key, DWORD *Out) { return MapKeyCode_10c310(Key, Out); }
