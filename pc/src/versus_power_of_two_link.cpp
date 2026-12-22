// versus_power_of_two_link.cpp -- the rounding of a hash table's size, linked in as context
//
// The body is that of the unit versus-vd-3b7d0. Never a unit of its own; noinline stands for the
// callers this link does not have.

typedef unsigned long DWORD;

// RoundUpToPowerOfTwo, name invented: the next power of two, up to 0x10000 (0 beyond).
__declspec(noinline) DWORD RoundUpToPowerOfTwo(DWORD Value)
{
    if (Value <= 0) return 0;
    if (Value <= 1) return 1;
    if (Value <= 2) return 2;
    if (Value <= 4) return 4;
    if (Value <= 8) return 8;
    if (Value <= 0x10) return 0x10;
    if (Value <= 0x20) return 0x20;
    if (Value <= 0x40) return 0x40;
    if (Value <= 0x80) return 0x80;
    if (Value <= 0x100) return 0x100;
    if (Value <= 0x200) return 0x200;
    if (Value <= 0x400) return 0x400;
    if (Value <= 0x800) return 0x800;
    if (Value <= 0x1000) return 0x1000;
    if (Value <= 0x2000) return 0x2000;
    if (Value <= 0x4000) return 0x4000;
    if (Value <= 0x8000) return 0x8000;
    return Value <= 0x10000 ? 0x10000 : 0;
}
