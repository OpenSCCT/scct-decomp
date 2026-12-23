// magma_font.cpp -- constructors, destructor and name of the Magma font classes
#include <string.h>
#include "heap.h"
#include "fonts.h"
#include "interface/library.h"
#include "factory.h"
#include "magma_globals.h"
#include "reader.h"
#include "../../unreal_types.h"
#include "contents.h"

static BYTE GBuildCrcTable = 1;
static DWORD GCrcTable[256];

// Fills the table on the first call.
__forceinline void BuildCrcTable()
{
    if (GBuildCrcTable) {
        GBuildCrcTable = 0;
        for (INT i = 0; i < 256; i++) {
            DWORD Entry = i;
            for (INT Bit = 8; Bit > 0; Bit--) {
                if (Entry & 1)
                    Entry = (Entry >> 1) ^ 0xedb88320;
                else
                    Entry >>= 1;
            }
            GCrcTable[i] = Entry;
        }
    }
}

// MgmObjectFactory::CreatePackage
MgmPackage *MgmObjectFactory::CreatePackage(const char *Name)
{
    return new MgmPackage(Name);
}

// MgmFont::MgmFont
MgmFont::MgmFont()
    : Format(1), PageWidths(0), PageHeights(0), PageCount(0), PageData(0)
{
}

// MgmFont::ReleasePageData
void MgmFont::ReleasePageData()
{
    if (PageData) {
        for (INT i = 0; i < PageCount; i++)
            MagmaFree(PageData[i]);
        MagmaFree(PageData);
        PageData = 0;
    }
}

// MgmFont::GetCharacterWidth
INT MgmFont::GetCharacterWidth(TCHAR Character)
{
    _WORD Glyph = Characters.GetGlyph(Character);
    if (Glyph > GlyphCount)
        return 0;
    return Glyphs[Glyph].Advance;
}

// MgmFont::GetLineWidth
INT MgmFont::GetLineWidth(const TCHAR *Text)
{
    INT Width = 0;
    while (*Text >= ' ') {
        Width += Glyphs[Characters.GetGlyph(*Text)].Advance;
        Text++;
    }
    return Width;
}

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

// MgmNameId
MgmId MgmNameId(const char *Name)
{
    char Lower[4096];
    const char *Text = Lower;
    strcpy(Lower, Name);
    _strlwr(Lower);
    BuildCrcTable();
    DWORD Crc = 0xffffffff;
    INT Character;
    while ((Character = *Text++) != 0)
        Crc = (Crc >> 8) ^ GCrcTable[(Character ^ Crc) & 0xff];
    return MgmId(~Crc);
}

// MgmGlyphFont::MgmGlyphFont
MgmGlyphFont::MgmGlyphFont() : GlyphCount(0), Glyphs(0), UnderlineOffset(0), UnderlineThickness(0)
{
}

// MgmGlyphFont::~MgmGlyphFont
MgmGlyphFont::~MgmGlyphFont()
{
    MagmaFree(Glyphs);
}

// MgmFontBase::MgmFontBase
MgmFontBase::MgmFontBase() : LineHeight(0)
{
    Name[0] = 0;
}

// MgmFontBase::SetName
void MgmFontBase::SetName(const char *InName)
{
    strcpy(Name, InName);
}

// MgmFontBase::SetSize: the height of a line is the size with the margins above and below.
void MgmFontBase::SetSize(BYTE Size, const MgmGlyphMargins &InMargins)
{
    LineHeight = InMargins.Bottom + InMargins.Top + Size;
    Margins = InMargins;
}
