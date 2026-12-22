// versus_light_map_page_archive.cpp -- the archive of a stored page of light maps
#include "versus_texture_layout.h"

BYTE appCeilLogTwo(DWORD Arg);

// A page of samples the map file stores, in two mips. The class (vtable 0x10c03ac8) and its members
// carry the names of versus_light_map_textures.h where that has them; all are invented.
class FStoredLightMapPage {
public:
    virtual void VirtualSlot0();

    TLazyArray<BYTE> Mips[2];
    BYTE Format;                        // +0x34
    INT USize, VSize;
    BYTE unk_40[0x48 - 0x40];
    INT Revision;                       // +0x48
    BYTE UBits, VBits;
};

// operator<<(FArchive &, FStoredLightMapPage &)
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStoredLightMapPage &Page)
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
    FStoredLightMapPage Stored;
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
