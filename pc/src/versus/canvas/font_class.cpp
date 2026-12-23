// font_class.cpp -- UFont: construction, loading and its remap table
#include "font_class.h"
#include "../core/app_memzero.h"
#include "../core/array_add.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_add_zeroed.h"

// 0x110510: UFont::UFont
UFont::UFont()
{
}

// 0x110570: UFont::Serialize, slot 1
void UFont::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (Ar.Ver() < 122) {
        TArray<FOldFontPage> Pages;
        INT CharactersPerPage;
        Ar << Pages << CharactersPerPage;
        for (INT PageIndex = 0; PageIndex < Pages.Num(); PageIndex++) {
            Textures.AddItem(Pages(PageIndex).Texture);
            for (INT i = 0; i < Pages(PageIndex).Characters.Num(); i++) {
                INT CharIndex = Characters.AddZeroed();
                Characters(CharIndex).TextureIndex = PageIndex;
                Characters(CharIndex).StartU = Pages(PageIndex).Characters(i).StartU;
                Characters(CharIndex).StartV = Pages(PageIndex).Characters(i).StartV;
                Characters(CharIndex).USize = Pages(PageIndex).Characters(i).USize;
                Characters(CharIndex).VSize = Pages(PageIndex).Characters(i).VSize;
            }
        }
    } else {
        Ar << Characters << Textures;
    }
    if (Ar.Ver() >= 119)
        Ar << Kerning;
    if (Ar.Ver() >= 69)
        Ar << CharRemap << IsRemapped;
    else
        IsRemapped = 0;
}

// The remap table of a new font: empty, with eight hash values
__declspec(noinline) FCharacterMap::FCharacterMap() : Hash(0), HashCount(8)
{
    Rehash();
}

// FCharacterMap::~FCharacterMap (versus-vd-110ca0), here for the link alone
FCharacterMap::~FCharacterMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// 0x1108c0: FCharacterMap::Rehash
void FCharacterMap::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        FPair &Pair = Pairs(i);
        INT iHash = Pair.Key & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_font(void *Mem, UFont *Font, FArchive &Ar)
{
    Escape(&GMalloc);
    Escape(new (Mem) UFont);
    Escape(new (Mem) FCharacterMap);
}
