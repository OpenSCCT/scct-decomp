// canvas_batch.h -- the batches of canvas tiles and of world lines, with what they draw through
//
// UFinalBlend and UFont fields come from the script packages. The other member names, and the
// names of the render interface's slots, follow their roles.
#ifndef VERSUS_CANVAS_CANVAS_BATCH_H
#define VERSUS_CANVAS_CANVAS_BATCH_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../engine/engine_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "../core/array_empty_all.h"
#include "../materials/material.h"
#include "../render/render_streams.h"
#include "../materials/solid_color_texture.h"
#include "canvas_util.h"
#include "../render/line_batcher.h"
#include "../math/identity_matrix.h"
#include "../object/uclass.h"

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FOutputDevice;


// UObject::StaticConstructObject
inline UObject *UObject::StaticConstructObject(UClass *Class, UObject *InOuter, FName Name,
                                      DWORD SetFlags, UObject *Template,
                                      FOutputDevice *Error,
                                      UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(Class, InOuter, Name, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return Result;
}

// A one-texel texture (constructor 0x1129b0).
#pragma pack(push, 4)
#pragma pack(pop)

class UProxyBitmapMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;

    void SetTexture(FTexture *InTexture);       // 0xe4780
};

class UFinalBlend : public UMaterial {
public:
    UMaterial *Material;                        // 0x4c
    BYTE FrameBufferBlending;                   // 0x50
    UBOOL ZWrite : 1;                           // 0x54
    UBOOL ZTest : 1;
    UBOOL AlphaTest : 1;
    UBOOL TwoSided : 1;
    BYTE AlphaRef;                              // 0x58

    static UClass PrivateStaticClass;
};

// Objects a function keeps in a static pointer; the pointers are cleared with the level.
class UGlobalTempObjects {
public:
    BYTE unk_0[0x28];
    TArray<UObject **> Pointers;                // 0x28
};

template <class T> __forceinline T *ConstructObject()
{
    return (T *)UObject::StaticConstructObject(&T::PrivateStaticClass, UObject::GObjTransientPkg, NAME_None);
}

class FRenderInterface;

class FRenderState {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void SetAmbientLight(FRenderInterface *RI, UBOOL A, UBOOL B, INT C, INT D,
                                 FPlane Color);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                                           // 0x00
    virtual void PopState();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();                                        // 0x10
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);
    virtual void VirtualSlot8();                                        // 0x20
    virtual void EnableFog(UBOOL bEnable, INT Start, INT End, FColor Color);
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();                                       // 0x30
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();                                       // 0x40
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();                                       // 0x50
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(void *Indices, INT BaseIndex);
    virtual void VirtualSlot24();                                       // 0x60
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetFillMode(INT Mode);

    BYTE unk_4[0xc];
    INT FillMode;                                                       // 0x10
    FRenderState *State;                                                // 0x14

    void SetAmbientLight(UBOOL A, UBOOL B, INT C, INT D, FPlane Color)
    {
        State->SetAmbientLight(this, A, B, C, D, Color);
    }
    void SetTransform(INT Type, const FMatrix &Matrix) { State->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return State->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags) { State->SetMaterial(this, Material, Flags); }
};


// Lines collected for one draw call.
#pragma pack(push, 4)
#pragma pack(pop)

#endif
