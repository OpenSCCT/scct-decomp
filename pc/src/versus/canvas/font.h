// font.h -- UFont: texture pages, characters and the table that remaps them
//
// The size and the base come from the class registration, the layout from the constructor and
// Serialize. The script packages record no member of the class: every name below UFont is invented.
#ifndef VERSUS_CANVAS_FONT_H
#define VERSUS_CANVAS_FONT_H

#include "../core/containers.h"
#include "../object/object.h"

class UMaterial;

// Where one character lies and on which page.
struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
    BYTE TextureIndex;
};

// The characters a font draws in place of others: a hash table from character to character.
class FCharacterMap {
public:
    struct FPair {
        INT HashNext;
        TCHAR Key, Value;
    };

    FCharacterMap();
    ~FCharacterMap();                   // 0x110ca0
    void Rehash();

    TCHAR *Find(const TCHAR &Key);      // character_map_find.h

    TArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// Engine.Font: 0x5c bytes
class UFont : public UObject {
public:
    UFont();
    virtual ~UFont();
    virtual void Serialize(FArchive &Ar);
    static void InternalConstructor(void *Mem);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TCHAR RemapChar(TCHAR Ch)
    {
        if (!IsRemapped)
            return Ch;
        TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }
    void GetCharSize(TCHAR InCh, INT &Width, INT &Height);              // font_char_size.h

    TArray<FFontCharacter> Characters;
    TArray<UMaterial *> Textures;       // the pages
    FCharacterMap CharRemap;            // +0x40
    UBOOL IsRemapped;
    INT Kerning;
};

#endif // VERSUS_CANVAS_FONT_H
