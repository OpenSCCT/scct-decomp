// menu_key_table.cpp -- the table that turns the keys of the engine into those of the menus
#include "menu_key_event.h"
#include "../core/app_memory.h"

// InitFilterTables: fills GMenuKeys; a key without an entry means nothing to the menus. The name is the one that Versus
// gives to the same step of UEngine::Init.
void InitFilterTables()
{
    appMemset(GMenuKeys, -1, sizeof(GMenuKeys));
    GMenuKeys[0x08] = 0x08;    // backspace
    GMenuKeys[0x09] = 0x09;    // tab
    GMenuKeys[0x0d] = 0x0d;    // enter
    GMenuKeys[0x10] = 0x10;    // shift
    GMenuKeys[0x11] = 0x11;    // control
    GMenuKeys[0x12] = 0x12;    // alt
    GMenuKeys[0x13] = 0x13;    // pause
    GMenuKeys[0x14] = 0x14;    // caps lock
    GMenuKeys[0x1b] = 0x1b;    // escape
    GMenuKeys[0x20] = 0x20;    // space
    GMenuKeys[0x21] = 0x21;    // page up
    GMenuKeys[0x22] = 0x22;    // page down
    GMenuKeys[0x23] = 0x23;    // end
    GMenuKeys[0x24] = 0x24;    // home
    GMenuKeys[0x25] = 0x25;    // left
    GMenuKeys[0x26] = 0x26;    // up
    GMenuKeys[0x27] = 0x27;    // right
    GMenuKeys[0x28] = 0x28;    // down
    GMenuKeys[0x29] = 0x29;    // select
    GMenuKeys[0x2a] = 0x2a;    // print
    GMenuKeys[0x2b] = 0x2b;    // execute
    GMenuKeys[0x2c] = 0x2c;    // print screen
    GMenuKeys[0x2d] = 0x2d;    // insert
    GMenuKeys[0x2e] = 0x2e;    // delete
    GMenuKeys[0x2f] = 0x2f;    // help
    GMenuKeys[0x70] = 0x54;    // F1
    GMenuKeys[0x71] = 0x55;    // F2
    GMenuKeys[0x72] = 0x56;    // F3
    GMenuKeys[0x73] = 0x57;    // F4
    GMenuKeys[0x74] = 0x58;    // F5
    GMenuKeys[0x75] = 0x59;    // F6
    GMenuKeys[0x76] = 0x5a;    // F7
    GMenuKeys[0x77] = 0x5b;    // F8
    GMenuKeys[0x78] = 0x5c;    // F9
    GMenuKeys[0x79] = 0x5d;    // F10
    GMenuKeys[0x7a] = 0x5e;    // F11
    GMenuKeys[0x7b] = 0x5f;    // F12
    GMenuKeys[0x7c] = 0x60;    // F13
    GMenuKeys[0x7d] = 0x61;    // F14
    GMenuKeys[0x7e] = 0x62;    // F15
    GMenuKeys[0x7f] = 0x63;    // F16
    GMenuKeys[0x80] = 0x64;    // F17
    GMenuKeys[0x81] = 0x65;    // F18
    GMenuKeys[0x82] = 0x66;    // F19
    GMenuKeys[0x83] = 0x67;    // F20
    GMenuKeys[0x84] = 0x68;    // F21
    GMenuKeys[0x85] = 0x69;    // F22
    GMenuKeys[0x86] = 0x70;    // F23
    GMenuKeys[0x87] = 0x71;    // F24
    GMenuKeys[0x90] = 0x90;    // num lock
    GMenuKeys[0x91] = 0x91;    // scroll lock
    GMenuKeys[0xa0] = 0xa0;    // left shift
    GMenuKeys[0xa1] = 0xa1;    // right shift
    GMenuKeys[0xa2] = 0xa2;    // left control
    GMenuKeys[0xa3] = 0xa3;    // right control
    GMenuKeys[0xba] = 0xba;    // semicolon
    GMenuKeys[0xbb] = 0xbb;    // equals
    GMenuKeys[0xbc] = 0xbc;    // comma
    GMenuKeys[0xbd] = 0xbd;    // minus
    GMenuKeys[0xbe] = 0xbe;    // period
    GMenuKeys[0xbf] = 0xbf;    // slash
    GMenuKeys[0xc0] = 0xc0;    // tilde
    GMenuKeys[0xdb] = 0xc1;    // left bracket
    GMenuKeys[0xdc] = 0xc2;    // backslash
    GMenuKeys[0xdd] = 0xc3;    // right bracket
    GMenuKeys[0xde] = 0xc4;    // single quote
    GMenuKeys[0xc4] = 0x26;    // pad up
    GMenuKeys[0xc7] = 0x27;    // pad right
    GMenuKeys[0xc5] = 0x28;    // pad down
    GMenuKeys[0xc6] = 0x25;    // pad left
    GMenuKeys[0xec] = 0xec;    // mouse wheel up
    GMenuKeys[0xed] = 0xed;    // mouse wheel down
    GMenuKeys[0xff] = 0xcf;    // the pad's way of moving the cursor
}
