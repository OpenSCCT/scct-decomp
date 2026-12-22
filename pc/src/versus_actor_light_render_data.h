// versus_actor_light_render_data.h -- the light an actor gives the renderer, and its owner
//
// The class names FDynamicLight and AActor come from the units that already use these objects. The
// name FProjectedLight, and the member names that the script packages do not list, are invented.
#ifndef VERSUS_ACTOR_LIGHT_RENDER_DATA_H
#define VERSUS_ACTOR_LIGHT_RENDER_DATA_H

#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
void __cdecl operator delete(void *Object);

class FDynamicLight;

class AActor {
public:
    FDynamicLight *GetLightRenderData();

    BYTE           unk_0[0x130];
    FDynamicLight *LightRenderData;
    INT            LightRevision;
    BYTE           unk_138[0x2d2 - 0x138];
    BYTE           LightEffect;
    BYTE           unk_2d3[0x2e8 - 0x2d3];
    DWORD          LightFlags;
};

// A light as the renderer sees it. It is brought up to date when the actor's revision changes.
class FDynamicLight {
public:
    AActor *Actor;
    INT     Revision;
    BYTE    unk_8[0x34 - 0x8];
    DWORD   Flags;
    INT     unk_38;
    FLOAT   Scale;

    FDynamicLight(AActor *InActor)
    {
        Actor = InActor;
        Flags &= 0xfffffe03;
        Scale = 1.f;
        Revision = -1;
        Update();
    }
    void Update();                                  // RVA 0x11de70
};

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
    ~FArray();
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TArray();
};

// The light of effect 0x16, which also owns three arrays.
class FProjectedLight : public FDynamicLight {
public:
    BYTE        unk_40[0x280 - 0x40];
    TArray<INT> unk_280;
    TArray<INT> unk_28c;
    TArray<INT> unk_298;

    FProjectedLight(AActor *InActor);               // RVA 0x92980
};

#endif
