// model_archives_more.cpp -- operator<<, FBspSection::FBspSection

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/archive.h"
#include "../object/cache_ids.h"
#include "../render/bsp_vertex_stream.h"

class UObject;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

inline INT Abs(INT A) { return A >= 0 ? A : -A; }

// Scaffolding for the link, not part of the units.
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving)
    {
        Ar.Serialize(&I.Value, sizeof(I.Value));
        return Ar;
    }
    DWORD V = Abs(I.Value);
    BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
    I.Value = 0;
    Ar << B0;
    if (B0 & 0x40)
    {
        V >>= 6;
        BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
        Ar << B1;
        if (B1 & 0x80)
        {
            V >>= 7;
            BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B2;
            if (B2 & 0x80)
            {
                V >>= 7;
                BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B3;
                if (B3 & 0x80)
                {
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
    return Ar;
}

// A leaf of the tree, saved as two compact indices.
struct FLeaf
{
    _WORD A;
    SWORD B;
};

// operator<<
FArchive &operator<<(FArchive &Ar, FLeaf &P)
{
    // One index temporary is reused; the third index is read and discarded.
    INT Index = P.A;
    Ar << AR_INDEX(Index);
    P.A = (_WORD)Index;
    Index = P.B;
    Ar << AR_INDEX(Index);
    P.B = (SWORD)Index;
    Ar << AR_INDEX(Index);
    if (Ar.Ver() <= 154)
    {
        BYTE Deprecated[8];
        Ar.Serialize(Deprecated, 8);
    }
    return Ar;
}

#pragma pack(push, 4)
// Three zero-initialised values.
struct FSectionMaterial
{
    FSectionMaterial() : X(0), Y(0), Z(0) {}
    INT X;
    INT Y;
    INT Z;
};

// Pair of indices defaulting to INDEX_NONE.
struct FSectionTextures
{
    FSectionTextures() : First(-1), Last(-1) {}
    INT First;
    INT Last;
};

// The nodes with one material and one light map texture.
struct FBspSection
{
    FBspSection();

    FBspVertexStream Inner; // +00
    FSectionMaterial Triple;    // +1c
    FSectionTextures Range; // +28
    INT J;                     // +30
    INT K;                     // +34
};
#pragma pack(pop)

// FBspVertexStream::FBspVertexStream
__declspec(noinline) FBspVertexStream::FBspVertexStream()
{
    CacheId = MakeCacheID(CID_RenderVertices);
    Revision = 0;
}

// FBspSection::FBspSection
__declspec(noinline) FBspSection::FBspSection()
{
    J = 0;
    K = 0;
}

void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
FArchive &Driver_10a1b0(FArchive *Ar, FLeaf *P)
{
    *Ar << P[0];
    *Ar << P[1];
    return *Ar << P[2];
}
void Driver_10a220(void **Mem)
{
    Escape(&GCacheIdCounter);
    for (INT i = 0; i < 16; i++)
        Mem[i] = new (Mem[i]) FBspSection;
    new (Mem[20]) FBspSection;
    new (Mem[21]) FBspSection;
    new (Mem[22]) FBspSection;
    new (Mem[23]) FBspSection;
    new (Mem[24]) FBspSection;
    new (Mem[25]) FBspSection;
}
void Driver_10a250(void **Mem)
{
    new (Mem[0]) FBspVertexStream;
    new (Mem[1]) FBspVertexStream;
    new (Mem[2]) FBspVertexStream;
    new (Mem[3]) FBspVertexStream;
    new (Mem[4]) FBspVertexStream;
    new (Mem[5]) FBspVertexStream;
    new (Mem[6]) FBspVertexStream;
    new (Mem[7]) FBspVertexStream;
}
