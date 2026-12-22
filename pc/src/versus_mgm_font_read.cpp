// versus_mgm_font_read.cpp -- reads a Magma font from a stream

#include "versus_magma_library.h"
#include <string.h>

// Class and member names are invented.

// Where a font is read from.
class MgmReader {
public:
    virtual ~MgmReader();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void Read(void *Buffer, INT Bytes);
};

inline void *operator new[](unsigned int Bytes) { return MagmaMalloc(Bytes, 0); }

struct MgmGlyph {
    _WORD Character;
    BYTE Page;
    BYTE Width;
    BYTE Height;
    BYTE OffsetX;
    BYTE OffsetY;
    FLOAT Left;
    FLOAT Top;
    FLOAT Right;
    FLOAT Bottom;
};

// Pages of 256 glyph indices.
class MgmCharacterMap {
public:
    _WORD *Pages[256];
    _WORD DefaultGlyph;

    void SetGlyph(_WORD Character, _WORD Glyph, BYTE bDefault);
};

INT FindMgmFormat(INT Default, const char *Name);

// The text every font file starts with.
extern const char *GMgmFontTag;

class MgmFont {
public:
    virtual ~MgmFont();

    bool Read(MgmReader *Reader, INT &Version);

    DWORD unk_4;
    char Name[0x40];
    BYTE unk_48;
    BYTE unk_49;
    BYTE unk_4a;
    BYTE unk_4b;
    BYTE unk_4c;
    BYTE unk_4d;
    BYTE unk_4e;
    _WORD GlyphCount;
    MgmGlyph *Glyphs;
    MgmCharacterMap Characters;
    DWORD unk_45c;
    DWORD unk_460;
    INT Format;
    _WORD *PageWidths;
    _WORD *PageHeights;
    BYTE PageCount;
    BYTE **PageData;
};

// MgmFont::Read
bool MgmFont::Read(MgmReader *Reader, INT &Version)
{
    if (!Reader)
        return false;

    char Tag[11];
    Reader->Read(Tag, sizeof(Tag));
    if (strcmp(Tag, GMgmFontTag) != 0)
        return false;

    Reader->Read(&Version, sizeof(Version));
    if (Version < 110 || Version > 140)
        return false;

    Reader->Read(Name, sizeof(Name));
    Reader->Read(&unk_49, sizeof(unk_49));
    if (Version >= 140) {
        Reader->Read(&unk_4a, sizeof(unk_4a));
        Reader->Read(&unk_4b, sizeof(unk_4b));
        Reader->Read(&unk_4c, sizeof(unk_4c));
        Reader->Read(&unk_4d, sizeof(unk_4d));
    }

    INT Unused;
    Reader->Read(&Unused, sizeof(Unused));
    if (Version > 110)
        Reader->Read(&GlyphCount, sizeof(GlyphCount));
    else
        GlyphCount = 224;

    Glyphs = new MgmGlyph[GlyphCount];
    INT i;
    for (i = 0; i < GlyphCount; i++) {
        Reader->Read(&Glyphs[i].Character, sizeof(Glyphs[i].Character));
        Reader->Read(&Glyphs[i].Page, sizeof(Glyphs[i].Page));
        Reader->Read(&Glyphs[i].Width, sizeof(Glyphs[i].Width));
        Reader->Read(&Glyphs[i].Height, sizeof(Glyphs[i].Height));
        Reader->Read(&Glyphs[i].OffsetX, sizeof(Glyphs[i].OffsetX));
        Reader->Read(&Glyphs[i].OffsetY, sizeof(Glyphs[i].OffsetY));
        Reader->Read(&Glyphs[i].Left, sizeof(Glyphs[i].Left));
        Reader->Read(&Glyphs[i].Top, sizeof(Glyphs[i].Top));
        Reader->Read(&Glyphs[i].Right, sizeof(Glyphs[i].Right));
        Reader->Read(&Glyphs[i].Bottom, sizeof(Glyphs[i].Bottom));
    }

    if (Version > 110) {
        BYTE bPresent = 0;
        for (i = 0; i < 256; i++) {
            Reader->Read(&bPresent, sizeof(bPresent));
            if (bPresent) {
                Characters.Pages[i] = new _WORD[256];
                for (INT j = 0; j < 256; j++)
                    Reader->Read(&Characters.Pages[i][j], sizeof(_WORD));
            } else {
                Characters.Pages[i] = 0;
            }
        }
    } else {
        for (INT Character = 32; Character < 256; Character++)
            Characters.SetGlyph(Character, Character - 32, 0);
    }

    Reader->Read(&unk_45c, sizeof(unk_45c));
    Reader->Read(&unk_460, sizeof(unk_460));

    if (Version > 110) {
        Reader->Read(&PageCount, sizeof(PageCount));
        if (PageCount < 1)
            return false;
    } else {
        PageCount = 1;
    }

    PageWidths = new _WORD[PageCount];
    PageHeights = new _WORD[PageCount];
    for (i = 0; i < PageCount; i++) {
        Reader->Read(&PageWidths[i], sizeof(_WORD));
        Reader->Read(&PageHeights[i], sizeof(_WORD));
        if (PageWidths[i] > 1024 || PageHeights[i] > 1024)
            return false;
    }

    if (PageData)
        return false;
    PageData = new BYTE *[PageCount];
    memset(PageData, 0, PageCount * sizeof(BYTE *));

    if (Version >= 130) {
        char FormatName[10];
        Reader->Read(FormatName, sizeof(FormatName));
        Format = FindMgmFormat(15, FormatName);
        return true;
    }

    for (i = 0; i < PageCount; i++) {
        PageData[i] = new BYTE[PageHeights[i] * PageWidths[i]];
        Reader->Read(PageData[i], PageHeights[i] * PageWidths[i]);
    }
    return true;
}
