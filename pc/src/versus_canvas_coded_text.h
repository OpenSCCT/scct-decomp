// versus_canvas_coded_text.h -- UCanvas: text that carries codes for controller buttons
#ifndef VERSUS_CANVAS_CODED_TEXT_H
#define VERSUS_CANVAS_CODED_TEXT_H

#include "versus_canvas_natives.h"

struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
    BYTE TextureIndex;
};

struct FCharRemapPair {
    INT HashNext;
    TCHAR Key, Value;
};

template <class T> struct TFontArray {
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    const T &operator()(INT Index) const { return Data[Index]; }
};

class UFont : public UObject {
public:
    TFontArray<FFontCharacter> Characters;
    TFontArray<UMaterial *> Textures;
    TFontArray<FCharRemapPair> CharRemapPairs;
    INT *CharRemapHash;
    INT CharRemapHashCount;
    UBOOL IsRemapped;
    INT Kerning;

    const TCHAR *FindRemappedCharacter(TCHAR Ch) const
    {
        for (INT i = CharRemapHash[Ch & (CharRemapHashCount - 1)]; i != -1;
             i = CharRemapPairs.Data[i].HashNext)
            if (CharRemapPairs.Data[i].Key == Ch)
                return &CharRemapPairs.Data[i].Value;
        return 0;
    }

    TCHAR RemapChar(TCHAR Ch) const
    {
        if (!IsRemapped)
            return Ch;
        const TCHAR *Remapped = FindRemappedCharacter(Ch);
        return Remapped ? *Remapped : ' ';
    }

    void GetCharSize(TCHAR InCh, INT &Width, INT &Height) const
    {
        Width = 0;
        Height = 0;
        INT Ch = RemapChar(InCh);
        if (Ch < Characters.Num()) {
            Width = Characters(Ch).USize;
            Height = Characters(Ch).VSize;
        }
    }
};

#endif
