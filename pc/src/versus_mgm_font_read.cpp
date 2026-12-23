// versus_mgm_font_read.cpp -- reads a Magma font from a stream

#include "versus_magma_library.h"
#include "versus_mgm_fonts.h"
#include "versus_mgm_globals.h"
#include "versus_mgm_reader.h"

#include <string.h>

// MgmFont::Read
bool MgmFont::Read(MgmStream *Stream, INT &Version)
{
    if (!Stream)
        return false;

    char Tag[11];
    Stream->Read(Tag, sizeof(Tag));
    if (strcmp(Tag, GMgmFontTag) != 0)
        return false;

    Stream->Read(&Version, sizeof(Version));
    if (Version < 110 || Version > 140)
        return false;

    Stream->Read(Name, sizeof(Name));
    Stream->Read(&LineHeight, sizeof(LineHeight));
    if (Version >= 140) {
        Stream->Read(&Margins.Left, sizeof(Margins.Left));
        Stream->Read(&Margins.Right, sizeof(Margins.Right));
        Stream->Read(&Margins.Top, sizeof(Margins.Top));
        Stream->Read(&Margins.Bottom, sizeof(Margins.Bottom));
    }

    INT Unused;
    Stream->Read(&Unused, sizeof(Unused));
    if (Version > 110)
        Stream->Read(&GlyphCount, sizeof(GlyphCount));
    else
        GlyphCount = 224;

    Glyphs = new MgmGlyph[GlyphCount];
    INT i;
    for (i = 0; i < GlyphCount; i++) {
        Stream->Read(&Glyphs[i].Character, sizeof(Glyphs[i].Character));
        Stream->Read(&Glyphs[i].Width, sizeof(Glyphs[i].Width));
        Stream->Read(&Glyphs[i].Height, sizeof(Glyphs[i].Height));
        Stream->Read(&Glyphs[i].OffsetX, sizeof(Glyphs[i].OffsetX));
        Stream->Read(&Glyphs[i].OffsetY, sizeof(Glyphs[i].OffsetY));
        Stream->Read(&Glyphs[i].Advance, sizeof(Glyphs[i].Advance));
        Stream->Read(&Glyphs[i].U1, sizeof(Glyphs[i].U1));
        Stream->Read(&Glyphs[i].V1, sizeof(Glyphs[i].V1));
        Stream->Read(&Glyphs[i].U2, sizeof(Glyphs[i].U2));
        Stream->Read(&Glyphs[i].V2, sizeof(Glyphs[i].V2));
    }

    if (Version > 110) {
        BYTE bPresent = 0;
        for (i = 0; i < 256; i++) {
            Stream->Read(&bPresent, sizeof(bPresent));
            if (bPresent) {
                Characters.Pages[i] = new _WORD[256];
                for (INT j = 0; j < 256; j++)
                    Stream->Read(&Characters.Pages[i][j], sizeof(_WORD));
            } else {
                Characters.Pages[i] = 0;
            }
        }
    } else {
        for (INT Character = 32; Character < 256; Character++)
            Characters.SetGlyph(Character, Character - 32, 0);
    }

    Stream->Read(&UnderlineOffset, sizeof(UnderlineOffset));
    Stream->Read(&UnderlineThickness, sizeof(UnderlineThickness));

    if (Version > 110) {
        Stream->Read(&PageCount, sizeof(PageCount));
        if (PageCount < 1)
            return false;
    } else {
        PageCount = 1;
    }

    PageWidths = new _WORD[PageCount];
    PageHeights = new _WORD[PageCount];
    for (i = 0; i < PageCount; i++) {
        Stream->Read(&PageWidths[i], sizeof(_WORD));
        Stream->Read(&PageHeights[i], sizeof(_WORD));
        if (PageWidths[i] > 1024 || PageHeights[i] > 1024)
            return false;
    }

    if (PageData)
        return false;
    PageData = new BYTE *[PageCount];
    memset(PageData, 0, PageCount * sizeof(BYTE *));

    if (Version >= 130) {
        char FormatName[10];
        Stream->Read(FormatName, sizeof(FormatName));
        Format = FindMgmNameIndex(MGMNAMES_Format, FormatName);
        return true;
    }

    for (i = 0; i < PageCount; i++) {
        PageData[i] = new BYTE[PageHeights[i] * PageWidths[i]];
        Stream->Read(PageData[i], PageHeights[i] * PageWidths[i]);
    }
    return true;
}
