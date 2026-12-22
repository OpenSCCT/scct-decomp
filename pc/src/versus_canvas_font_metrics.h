// versus_canvas_font_metrics.h -- UFont as text layout reads it: character sizes and remapping
#ifndef VERSUS_CANVAS_FONT_METRICS_H
#define VERSUS_CANVAS_FONT_METRICS_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

class UMaterial;

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x28 - 0x4];
};

struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
    BYTE TextureIndex;
};

template <class T> class TFontArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
    const T &operator()(INT Index) const { return Data[Index]; }
};

inline DWORD GetTypeHash(const TCHAR Key) { return Key; }

// The engine's hash map, read only.
template <class TK, class TI> class TFontMap {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;
    };

    TFontArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    const TI *Find(const TK &Key) const
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

class UFont : public UObject {
public:
    TFontArray<FFontCharacter> Characters;
    TFontArray<UMaterial *> Textures;
    TFontMap<TCHAR, TCHAR> CharRemap;
    UBOOL IsRemapped;
    INT Kerning;

    TCHAR RemapChar(TCHAR Ch) const
    {
        if (!IsRemapped)
            return Ch;
        const TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }

    void GetCharSize(TCHAR InCh, INT &Width, INT &Height) const
    {
        Width = 0;
        Height = 0;
        INT Ch = RemapChar(InCh);
        if (Ch < Characters.Num()) {
            const FFontCharacter &Glyph = Characters(Ch);
            Width = Glyph.USize;
            Height = Glyph.VSize;
        }
    }
};

#endif
