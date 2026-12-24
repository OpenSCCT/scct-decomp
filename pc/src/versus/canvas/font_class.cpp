// font_class.cpp -- UFont: construction, loading and its remap table

#include "font_class.h"
#include "../core/app_memzero.h"
#include "../core/array_add.h"
#include "../core/array_add_zeroed.h"
#include <string.h>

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

// The bodies are the recorded ones.

// The link reads the functions below as context. Other sources record them.

// FArray::Empty
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// a compact index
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

// Objects outside the link-time group call these three, which fixes their convention.
INT (FArray::*GFontLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GFontLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GFontLinkEmpty)(INT, INT) = &FArray::Empty;
