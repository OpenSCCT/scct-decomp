// font.cpp -- the arrays of a font and the destructor of its remap table
//
// LTCG conventions: the compact-index serializer takes the archive in ESI and the index in EDI.
#include "font_class.h"

// RVA 0x1ea40 (published in object/enum_and_commandlet.cpp).
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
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

// FCharacterMap::~FCharacterMap
__declspec(noinline) FCharacterMap::~FCharacterMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FontArrays(TArray<FOldFontPage> *Pages, TArray<FFontCharacter> *Characters,
    TArray<FCharacterMap::FPair> *Pairs, FArchive *Ar, INT I, INT C, FCharacterMap *Map)
{
    Escape(&GMalloc);
    Pages->Remove(I, C);
    *Ar << *Pages;
    *Ar << *Characters;
    *Ar << *Pairs;
    Map->~FCharacterMap();
}
