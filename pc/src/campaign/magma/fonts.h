// fonts.h -- the fonts of the Magma library
//
// The program exports magma::PixmapFontUnreal::Load( const char *, const char *, magma::Package * ). Other
// names are invented.
#ifndef CAMPAIGN_MAGMA_FONTS_H
#define CAMPAIGN_MAGMA_FONTS_H

#include "geometry.h"
#include "reference.h"
#include "visitor.h"

namespace magma {

// How a font draws a run of characters.
struct TextStyle {
    TextStyle(float inScale, const Color &inColor, bool inBold, bool inItalics, bool inUnderlined, float inSpacing)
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
    GlyphMargins() : left(0), right(0), top(0), bottom(0) {}

    unsigned char left, right, top, bottom;
};

// A font without glyphs of its own, shared by reference. Vtable at VA 0x1113b954.
class Font : public ReferenceCounted {
public:
    virtual ~Font() {}
    virtual bool Load(const char *directory, const char *inName, Package *package) = 0;
    virtual void DrawText(const wchar_t *text, int x, int y, const TextStyle &style, float spaceWidth, int length,
        bool shadow) = 0;
    virtual int GetCharacterWidth(unsigned short character) = 0;
    virtual int GetLineWidth(const wchar_t *text) = 0;
    virtual bool IsScalable() = 0;
    virtual int GetLineHeight() { return lineHeight; }
    virtual int GetType() const = 0;
    virtual void Accept(Visitor &visitor);

    char name[0x40];
    unsigned char size;
    unsigned char lineHeight;
    GlyphMargins margins;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_FONTS_H
