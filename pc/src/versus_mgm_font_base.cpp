// versus_mgm_font_base.cpp -- constructors, destructor and name of the Magma font classes

#include "versus_mgm_heap.h"
#include "versus_build.h"
#include "unreal_types.h"

#include <string.h>

// Class and member names are invented.

// Pages of 256 glyph indices.
class MgmCharacterMap {
public:
    MgmCharacterMap();
    ~MgmCharacterMap();

private:
    _WORD *Pages[256];
    _WORD DefaultGlyph;
};

// What packages share by reference: fonts and materials.
class MgmShared {
public:
    MgmShared() : References(0) {}
    virtual ~MgmShared() {}

    INT References;
};

// A font without glyphs of its own.
class MgmFontBase : public MgmShared {
public:
    MgmFontBase();
    virtual ~MgmFontBase() {}
    virtual void VirtualSlot1() = 0;

    void SetName(const char *InName);

    char Name[0x41];
    BYTE LineHeight;
    BYTE unk_4a;
    BYTE unk_4b;
    BYTE unk_4c;
    BYTE unk_4d;
};

// A font whose glyphs were drawn into texture pages.
class MgmFont : public MgmFontBase {
public:
    MgmFont();
    virtual ~MgmFont();

    _WORD GlyphCount;
    void *Glyphs;
    MgmCharacterMap Characters;
    DWORD unk_45c;
    DWORD unk_460;
};

// MgmFont::MgmFont
MgmFont::MgmFont() : GlyphCount(0), Glyphs(0), unk_45c(0), unk_460(0)
{
}

// MgmFont::~MgmFont
MgmFont::~MgmFont()
{
    MagmaFree(Glyphs);
}

// MgmFontBase::MgmFontBase
MgmFontBase::MgmFontBase() : LineHeight(0), unk_4a(0), unk_4b(0), unk_4c(0), unk_4d(0)
{
    Name[0] = 0;
}

// MgmFontBase::SetName
void MgmFontBase::SetName(const char *InName)
{
    strcpy(Name, InName);
}
