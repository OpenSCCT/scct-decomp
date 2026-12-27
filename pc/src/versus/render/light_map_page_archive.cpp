// light_map_page_archive.cpp -- the archive of a stored page of light maps

#include "../materials/texture_layout.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "light_maps.h"

BYTE appCeilLogTwo(DWORD Arg);

// operator<<(FArchive &, FStaticLightMapTexture &)
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticLightMapTexture &Page)
{
    Ar << Page.Mips[0];
    Ar << Page.Mips[1];
    Ar << Page.Format;
    Ar << Page.USize << Page.VSize;
    Ar << Page.Revision;
    Page.UBits = appCeilLogTwo(Page.USize);
    Page.VBits = appCeilLogTwo(Page.VSize);
    return Ar;
}

// Scaffolding for the link, not part of the unit.
// The page of light maps that holds a stored one: 0x70 bytes, serialized by 0x1097c0.
struct FLightMapPageRecord {
    BYTE unk_0[0x14];
    FStaticLightMapTexture Stored;
    BYTE unk_64[0x70 - 0x64];
};
FArchive &Driver_Pages(FArchive &Ar, TArray<FLightMapPageRecord> &Pages)
{
    if (Ar.IsLoading()) {
        INT Count;
        Ar << Count;
        for (INT i = 0; i < Count; i++) {
            Ar << Pages(i).unk_0[0];
            if (Ar.Ver() >= 116)
                Ar << Pages(i).Stored;
        }
    } else {
        for (INT i = 0; i < Pages.ArrayNum; i++) {
            Ar << Pages(i).unk_0[0];
            if (Ar.Ver() >= 116)
                Ar << Pages(i).Stored;
        }
    }
    return Ar;
}

// The link reads the functions below as context. Other sources record them.

// FAKEMATCH: the original is appCeilLogTwo, 0x12050, which reads a table. This loop finds the same
// number and takes its argument in the same register.
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    INT Bits = 0;
    while (Bits < 32 && (DWORD)(1 << Bits) < Arg)
        Bits++;
    return Bits;
}
