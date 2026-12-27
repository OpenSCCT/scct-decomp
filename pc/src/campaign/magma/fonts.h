// fonts.h -- the fonts of the Magma library
//
// The program exports magma::PixmapFontUnreal::Load( const char *, const char *, magma::Package *
// ). Other names are invented.
#ifndef CAMPAIGN_MAGMA_FONTS_H
#define CAMPAIGN_MAGMA_FONTS_H

#include "geometry.h"
#include "reference.h"
#include "visitor.h"

namespace magma {

// How a font draws a run of characters.
struct TextStyle {
    TextStyle(float inScale, Color inColor, bool inBold, bool inItalics, bool inUnderlined,
              float inSpacing)
        : scale(inScale), color(inColor), spacing(inSpacing), bold(inBold), italics(inItalics),
          underlined(inUnderlined)
    {
    }

    float scale;
    Color color;
    float spacing;
    bool bold : 1;
    bool italics : 1;
    bool underlined : 1;
};

// The four margins a font adds to a glyph.
struct GlyphMargins {
    GlyphMargins(unsigned char inLeft = 0, unsigned char inRight = 0, unsigned char inTop = 0,
                 unsigned char inBottom = 0)
        : left(inLeft), right(inRight), top(inTop), bottom(inBottom) {}

    unsigned char left, right, top, bottom;
};

class File;

// Where a character stands in the font's pages. The whole part of u1 is the page.
struct Glyph {
    unsigned short character;
    unsigned char width;
    unsigned char height;
    char offsetX;
    char offsetY;
    unsigned char advance;
    float u1, v1, u2, v2;
};

// The number of the glyph of each character, in pages of 256 characters.
class CharacterMap {
public:
    enum { PageCount = 256, PageSize = 256 };

    CharacterMap();
    ~CharacterMap();
    void operator=(const CharacterMap &other);

    unsigned short GetGlyph(wchar_t character) const;
    void AddPage(unsigned char page);
    void SetGlyph(unsigned short character, unsigned short glyph, bool isDefault);

    unsigned short *pages[PageCount];
    unsigned short defaultGlyph;
};

// A font without glyphs of its own, shared by reference. Vtable at VA 0x1113b954.
class Font : public ReferenceCounted {
public:
    Font();
    virtual ~Font() {}
    virtual bool Load(const char *directory, const char *inName, Package *package) = 0;
    virtual void DrawText(const wchar_t *text, int x, int y, const TextStyle &style,
                          float spaceWidth, int length) = 0;
    virtual int GetCharacterWidth(unsigned short character) = 0;
    virtual int GetLineWidth(const wchar_t *text) = 0;
    virtual bool IsScalable() = 0;
    virtual int GetLineHeight() { return lineHeight; }
    virtual int GetType() const = 0;
    virtual void Accept(Visitor &visitor);

    void SetName(const char *inName);
    void SetSize(unsigned char inSize, const GlyphMargins &inMargins);

    char name[0x40];
    unsigned char size;
    unsigned char lineHeight;
    GlyphMargins margins;
};

typedef Reference<Font> FontReference;

// A font with a table of glyphs. Vtable at VA 0x1113bb28.
class GlyphFont : public Font {
public:
    GlyphFont();
    virtual ~GlyphFont();

    unsigned short glyphCount;
    Glyph *glyphs;
    CharacterMap characters;
    float underlineOffset;
    float underlineThickness;
};

// A font whose glyphs were drawn into pictures. Vtable at VA 0x1113ad14.
class PixmapFont : public GlyphFont {
public:
    PixmapFont();
    virtual ~PixmapFont();
    virtual bool Load(const char *directory, const char *inName, Package *package);
    virtual int GetCharacterWidth(unsigned short character);
    virtual int GetLineWidth(const wchar_t *text);
    virtual bool IsScalable() { return true; }
    virtual int GetType() const { return 0; }
    virtual void Accept(Visitor &visitor) { visitor.VisitPixmapFont(*this); }
    virtual bool CreateTextures();
    virtual bool LoadPages(const char *directory, Package *package);

    bool Read(File *file, short &version);
    bool LoadPageImages(const char *directory);
    void ReleasePageData();

    // From the library's name table of texture formats.
    int format;
    unsigned short *pageWidths;
    unsigned short *pageHeights;
    unsigned char pageCount;
    unsigned char **pageData;
};

// A font of the system, drawn from outlines. The class starts like this. The rest is not known yet.
class ExternalFont : public Font {
public:
    void SetOffsetY(int value) { offsetY = value; }

    int offsetY;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_FONTS_H
