// sized_elements.h -- array elements of which only the size is known (Versus)
#ifndef VERSUS_CORE_SIZED_ELEMENTS_H
#define VERSUS_CORE_SIZED_ELEMENTS_H

struct FElement16 {
    DWORD A, B, C, D;
};

// 0xc8 bytes without a destructor; their array's is at 0xa2960.
struct UnnamedElement_a2960 {
    BYTE unk_0[0xc8];
};

#endif
