// texture_layout.h -- textures, their mipmaps and the base classes a texture inherits
//
// Members carry the script names of Engine.Material, Engine.BitmapMaterial and Engine.Texture.
#ifndef VERSUS_MATERIALS_TEXTURE_LAYOUT_H
#define VERSUS_MATERIALS_TEXTURE_LAYOUT_H

#include "../build.h"
#include "../core/archive_bytes.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "base_texture.h"
#include "../core/app_memzero.h"
#include "../core/unknown.h"
#include "../core/core_globals.h"
#include "../classes/object_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_count.h"
#include "../core/array_empty_all.h"
#include "../core/lazy_array.h"
#include "../core/lazy_array_unload.h"
#include "material.h"
#include "mipmap.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Data, const TCHAR *) { GMalloc->Free(Data); }

template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

FArchive &operator<<(FArchive &Ar, TLazyArray<BYTE> &Array);    // 0xe5b80
#include "mipmap_archive.h"

struct FGuid;
class UFunction;
class UProperty;
class UClass;
class UViewport;

#pragma pack(push, 4)

class UBitmapMaterial : public URenderedMaterial {
public:
    virtual FBaseTexture *GetRenderInterface();
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    INT USize, VSize;
    INT UClamp, VClamp;
    BYTE Format;
    BYTE UClampMode;
    BYTE VClampMode;
    BYTE UBits, VBits;
};

class UPalette : public UObject {
public:
    TArray<FColor> Colors;
};

class UTexture : public UBitmapMaterial {
public:
    UTexture();
    virtual void ClearColor(FColor Color);
    virtual void Clear(DWORD ClearFlags);
    virtual void Init(INT InUSize, INT InVSize);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void ConstantTimeTick();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void Prime();

    virtual void Serialize(FArchive &Ar);
    virtual UBOOL IsTransparent();
    INT GetDefaultLOD();                                // 0xf24e0

    DOUBLE __LastUpdateTime;
    FBaseTexture *RenderInterface;
    TArray<FMipmap> Mips;
    UTexture *AnimNext;
    UTexture *AnimCurrent;
    FLOAT MinFrameRate, MaxFrameRate;
    FLOAT Accumulator;
    INT NormalLOD, MinLOD, MaxLOD;
    UPalette *Palette;
    UMaterial *Detail;
    FLOAT DetailScale;
    FColor MipZero;
    FColor MaxColor;
    FLOAT LastUpdateTime;
    DWORD bMasked : 1;
    DWORD bAlphaTexture : 1;
    DWORD bTwoSided : 1;
    DWORD bRealtime : 1;
    DWORD bParametric : 1;
    DWORD bRealtimeChanged : 1;
    BYTE LODSet;
    BYTE PrimeCount, PrimeCurrent;
    BYTE CreationMode;
    BYTE PS2FirstMip, PS2NumMips;
};

class FStaticCubemap;

class UCubemap : public UTexture {
public:
    UTexture *Faces[6];
    FStaticCubemap *CubemapInterface;
};
#pragma pack(pop)

#endif
