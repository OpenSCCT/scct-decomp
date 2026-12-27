// pixmap_font_unreal.h -- the font that keeps its pages in textures of the engine
//
// The program exports magma::PixmapFontUnreal::Load( const char *, const char *, magma::Package *
// ). The other names are invented.
#ifndef CAMPAIGN_MAGMA_INTERFACE_PIXMAP_FONT_UNREAL_H
#define CAMPAIGN_MAGMA_INTERFACE_PIXMAP_FONT_UNREAL_H

#include "../factories.h"
#include "../fonts.h"

class FArchive;
class UTexture;

namespace magma {

// 0x484 bytes. Vtable at VA 0x110de3a4.
class PixmapFontUnreal : public PixmapFont {
public:
    PixmapFontUnreal();
    virtual ~PixmapFontUnreal();
    virtual bool Load(const char *directory, const char *inName, Package *package);
    virtual void DrawText(const wchar_t *text, int x, int y, const TextStyle &style,
                          float spaceWidth, int length);
    virtual int GetCharacterWidth(unsigned short character);
    virtual int GetLineWidth(const wchar_t *text);
    virtual int GetLineHeight();
    virtual bool CreateTextures();

    void Serialize(FArchive &Ar);                   // 0x2145b0

private:
    enum { SIZE_Medium, SIZE_Large, SIZE_Count };

    // The font that the width of the screen asks for in place of this one, or 0.
    PixmapFontUnreal *GetScreenFont() const;

    UTexture **textures;                            // 0x478, one for each page
    PixmapFontUnreal *largerFonts[SIZE_Count];      // 0x47c
};

// Vtable at VA 0x110db3e0.
class FontFactoryUnreal : public FontFactory {
public:
    virtual Font *CreateFont(int type);
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_INTERFACE_PIXMAP_FONT_UNREAL_H
