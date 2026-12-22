// versus_texture_layout.h -- textures, their mipmaps and the base classes a texture inherits
//
// Members carry the script names of Engine.Material, Engine.BitmapMaterial and Engine.Texture.
#ifndef VERSUS_TEXTURE_LAYOUT_H
#define VERSUS_TEXTURE_LAYOUT_H

#include "versus_build.h"
#include "versus_archive.h"
#include "versus_malloc.h"
#include "unreal_name.h"
#include "versus_base_texture.h"
#include "versus_app_memzero.h"

extern UBOOL GLazyLoad;
extern DWORD GUglyHackFlags;

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Data, const TCHAR *) { GMalloc->Free(Data); }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
    INT Add(INT Count, INT ElementSize);        // 0x44e0
    void Empty(INT ElementSize, INT Slack = 0); // 0x4550
    void Realloc(INT ElementSize);              // 0x4600
    INT AddZeroed(INT ElementSize, INT Count)
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T)); }
    void Empty(INT Slack);
};
template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}


template<> class TArray<BYTE> : public FArray {
public:
    TArray() {}
    TArray(INT InNum) : FArray(InNum, sizeof(BYTE)) {}
    BYTE &operator()(INT Index) { return ((BYTE *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Empty(INT Slack) { FArray::Empty(sizeof(BYTE), Slack); }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(BYTE)); }
    INT AddZeroed(INT Count) { return FArray::AddZeroed(sizeof(BYTE), Count); }
};

class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    void Load();
    void Unload()
    {
        if (SavedPos < 0) {
            Empty();
            SavedPos = -SavedPos;
        }
    }
};
FArchive &operator<<(FArchive &Ar, TLazyArray<BYTE> &Array);    // 0xe5b80

struct FMipmapBase {
    BYTE *DataPtr;
    INT USize, VSize;
    BYTE UBits, VBits;

    FMipmapBase() {}
    FMipmapBase(BYTE InUBits, BYTE InVBits)
        : DataPtr(0), USize(1 << InUBits), VSize(1 << InVBits), UBits(InUBits), VBits(InVBits) {}
};

struct FMipmap : public FMipmapBase {
    TLazyArray<BYTE> DataArray;

    FMipmap();                                          // 0xf4d10
    FMipmap(BYTE InUBits, BYTE InVBits);                // 0xf4c20
    FMipmap(BYTE InUBits, BYTE InVBits, INT InSize);    // 0xf4ca0
    ~FMipmap();                                         // 0xf49e0

    friend FArchive &operator<<(FArchive &Ar, FMipmap &Mip)
    {
        Ar << Mip.DataArray;
        return Ar << Mip.USize << Mip.VSize << Mip.UBits << Mip.VBits;
    }
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : R(InR), G(InG), B(InB), A(InA) {}
};

struct FGuid;
class UFunction;
class UProperty;
class UClass;
class UViewport;

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

#pragma pack(push, 4)
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    void *Linker;
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UMaterial : public UObject {
public:
    UMaterial()
    {
        IsSpecificVersion = 0;
        IsLinkInitialized = 0;
        LinkedMaterial = 0;
        SpecificScaleCoeff = 1.0f;
    }
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual UBOOL RequiresSorting();
    virtual UBOOL IsTransparent();
    virtual BYTE RequiredUVStreams();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();

    UMaterial *LinkedMaterial;
    FLOAT SpecificScaleCoeff;
    INT bClimbable;
    INT bNoSplitJump;
    INT bNoStickyCam;
    UMaterial *FallbackMaterial;
    UMaterial *DefaultMaterial;
    DWORD UseFallback : 1;
    DWORD Validated : 1;
    DWORD IsSpecificVersion : 1;
    DWORD IsLinkInitialized : 1;
    DWORD bEchelonLightThrough : 1;
    DWORD bHideInEMFVision : 1;
    DWORD bHideInThermalVision : 1;
    BYTE SurfaceType;
    BYTE OcclusionType;
};

class URenderedMaterial : public UMaterial {
};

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
