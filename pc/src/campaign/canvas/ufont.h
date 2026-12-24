// ufont.h -- UFont: texture pages with characters and the table that remaps them
//
// The size and the base come from the class registration, the layout from Serialize. The script packages
// record no member of the class: every name below UFont is invented.
#ifndef CAMPAIGN_CANVAS_UFONT_H
#define CAMPAIGN_CANVAS_UFONT_H

#include "../core/containers.h"
#include "../object/object.h"

class UTexture;

// Where one character lies on its page.
struct FFontCharacter {
    INT StartU, StartV;
    INT USize, VSize;
};

struct FFontPage {
    UTexture *Texture;
    TArray<FFontCharacter> Characters;
};

// The characters that a font draws in place of others: a hash table from character to character.
class FCharacterMap {
public:
    struct FPair {
        INT HashNext;
        TCHAR Key, Value;
    };

    void Rehash();                          // 0x7d240

    TCHAR *Find(const TCHAR &Key)           // 0x149a80
    {
        for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        }
        return 0;
    }

    TArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// Engine.Font: 0x50 bytes
class UFont : public UObject {
public:
    TCHAR RemapChar(TCHAR Ch)               // 0x149da0
    {
        if (!IsRemapped)
            return Ch;
        TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }

    INT CharactersPerPage;                  // 0x28
    TArray<FFontPage> Pages;                // 0x2c
    FCharacterMap CharRemap;                // 0x38
    UBOOL IsRemapped;                       // 0x4c
};

#endif // CAMPAIGN_CANVAS_UFONT_H
