// versus_d3d_shader_lists.h -- the vertex and pixel shaders that the Direct3D device keeps in lists
//
// Neutral names: no vtable label or string identifies the classes.
#ifndef VERSUS_D3D_SHADER_LISTS_H
#define VERSUS_D3D_SHADER_LISTS_H

#include "unreal_types.h"

struct UnnamedOwner_6a790;
struct UnnamedOwner_6ab90;

// Retail 0x10a7bf30: releases a TArray-like member, `this` on the stack.
void __stdcall UnnamedArray_Release(void *Array);
// Retail RVA 0x6ac30: initialises the block at +4, `this` on the stack.
void __stdcall UnnamedBlock_Init(void *Block);

// Block at +4 of the record; its constructor is retail RVA 0x6ac30.
struct UnnamedBlock_6ac30 {
    char Data[0x444];
    UnnamedBlock_6ac30() { UnnamedBlock_Init(this); }
};

struct UnnamedArray_6a790 {
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    UnnamedArray_6a790() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~UnnamedArray_6a790() { UnnamedArray_Release(this); }
};

// A vertex shader of the device.
struct UnnamedRecord_6a790 {
    UnnamedRecord_6a790(UnnamedOwner_6a790 *InOwner, INT InHandle);
    UnnamedRecord_6a790(UnnamedOwner_6a790 *InOwner, const UnnamedBlock_6ac30 &Src);  // RVA 0x6a2f0
    ~UnnamedRecord_6a790();

    DWORD Active;                       // +0x000
    UnnamedBlock_6ac30 Block;           // +0x004
    UnnamedArray_6a790 Buffer;          // +0x448
    INT Handle;                         // +0x454
    UnnamedOwner_6a790 *Owner;          // +0x458
    UnnamedRecord_6a790 *Next;          // +0x45c
};

// A pixel shader of the device; its destructor only takes it off the device's list.
class UnnamedNode_6ab90 {
public:
    ~UnnamedNode_6ab90() { Unlink(); }

    void Unlink();

    void *Vtbl;                         // +0x00
    DWORD Handle;                       // +0x04
    DWORD unk_8;                        // +0x08
    UnnamedOwner_6ab90 *Owner;          // +0x0c
    UnnamedNode_6ab90 *Next;            // +0x10
};

#endif
