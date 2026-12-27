// model_archives.cpp -- storing the parts of a UModel
//
// Before version 171 a vertex stored its normal last.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../object/cache_ids.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_count.h"
#include "../render/bsp_vertex_stream.h"
#include "../render/light_maps.h"

#define INDEX_NONE -1

class UObject;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

inline void *operator new(unsigned int, void *Mem) { return Mem; }

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }

// operator<<
FArchive &operator<<(FArchive &Ar, FBspVertex &R)
{
    Ar << R.Position.X << R.Position.Y << R.Position.Z;
    if (Ar.Ver() >= 171)
        Ar << R.Normal;
    Ar << R.U << R.V << R.U2 << R.V2;
    if (Ar.Ver() < 171)
        Ar << R.Normal;
    return Ar;
}

// operator<<
FArchive &operator<<(FArchive &Ar, TArray<FBspVertex> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.FArray::Empty(sizeof(FBspVertex), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((FBspVertex *)A.Data)[A.FArray::Add(1, sizeof(FBspVertex))]) FBspVertex;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// The nodes with one material and one light map texture.
struct FBspSection
{
    INT unk_0;
    TArray<FBspVertex> Records;   // 0x04
    INT unk_10;
    INT unk_14;
    INT A;          // 0x18
    INT B;          // 0x1c
    UObject *Object; // 0x20
    INT C;          // 0x24
    INT D;          // 0x28
};

// operator<<
FArchive &operator<<(FArchive &Ar, FBspSection &S)
{
    Ar << S.Records << S.A;
    Ar << S.Object << S.B << S.C << S.D;
    if (Ar.Ver() < 107 && Ar.IsLoading())
        S.D = INDEX_NONE;
    return Ar;
}

// 24-byte element of FStaticLightMapTexture.
struct FLightMapMip
{
    FLightMapMip();
    ~FLightMapMip();
    BYTE unk_0[0x18];
};

#pragma pack(push, 4)
#pragma pack(pop)

// FStaticLightMapTexture::FStaticLightMapTexture
FStaticLightMapTexture::FStaticLightMapTexture()
{
    CacheId = MakeCacheID(CID_RenderTexture);
    Revision = 0;
}

// FLightMapPage::FLightMapPage
FLightMapPage::FLightMapPage()
{
}

// Scaffolding for the link, not part of the units.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

void Escape(void *);

void Driver_10a350(FArchive *Ar, FBspSection *S, FBspSection *S2, void *Mem)
{
    *Ar << *S;
    *Ar << *S2;
    Escape(new (Mem) FLightMapPage);
}
