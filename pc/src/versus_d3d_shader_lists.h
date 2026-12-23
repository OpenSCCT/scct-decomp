// versus_d3d_shader_lists.h -- the vertex and pixel shaders that the Direct3D device keeps in lists
//
// Neutral names: no vtable label or string identifies the classes.
#ifndef VERSUS_D3D_SHADER_LISTS_H
#define VERSUS_D3D_SHADER_LISTS_H

#include "versus_arrays.h"
#include "versus_shader_declaration.h"

struct UnnamedOwner_6a790;
struct UnnamedOwner_6ab90;

// A vertex shader of the device.
struct UnnamedRecord_6a790 {
    UnnamedRecord_6a790(UnnamedOwner_6a790 *InOwner, INT InHandle);
    UnnamedRecord_6a790(UnnamedOwner_6a790 *InOwner, const FShaderDeclaration &InDeclaration); // RVA 0x6a2f0
    ~UnnamedRecord_6a790();

    DWORD Active;                       // +0x000
    FShaderDeclaration Declaration;     // +0x004
    TArray<DWORD> Codes;                // +0x448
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
