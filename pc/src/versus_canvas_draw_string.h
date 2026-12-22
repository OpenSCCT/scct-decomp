// versus_canvas_draw_string.h -- the canvas batch and the font as text drawing uses them
//
// UFont's class name comes from its vtable. Member names follow their roles.
#ifndef VERSUS_CANVAS_DRAW_STRING_H
#define VERSUS_CANVAS_DRAW_STRING_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

class UMaterial;

struct FColor {
    BYTE B, G, R, A;
};

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
    const T &operator()(INT i) const { return Data[i]; }
};

// Where one character lies and on which page: 20 bytes.
struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
    BYTE TextureIndex;
};

// Character codes to character indices: 0x14 bytes.
class FCharacterMap {
public:
    struct FPair {
        INT HashNext;
        TCHAR Key;
        TCHAR Value;
    };

    TArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;

    TCHAR *Find(const TCHAR &Key)
    {
        for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }

    // 0x103fd0. FAKEMATCH: the original is Find itself, which the link expands at some calls only.
    __declspec(noinline) TCHAR *FindOutOfLine(const TCHAR &Key)
    {
        for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

class UFont {
public:
    BYTE unk_0[0x28];
    TArray<FFontCharacter> Characters;      // 0x28
    TArray<UMaterial *> Textures;           // 0x34
    FCharacterMap CharRemap;                // 0x40
    UBOOL IsRemapped;                       // 0x54
    INT Kerning;                            // 0x58

    TCHAR RemapChar(TCHAR Ch)
    {
        if (!IsRemapped)
            return Ch;
        const TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }

    TCHAR RemapKeyChar(TCHAR Ch)
    {
        if (!IsRemapped)
            return Ch;
        const TCHAR *Remapped = CharRemap.FindOutOfLine(Ch);
        return Remapped ? *Remapped : ' ';
    }
};

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    INT DrawString(INT StartX, INT StartY, const TCHAR *Text, UFont *Font, FColor Color);
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *Material, FColor Color);
};

#endif
