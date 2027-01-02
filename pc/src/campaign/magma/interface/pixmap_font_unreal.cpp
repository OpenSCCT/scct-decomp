// pixmap_font_unreal.cpp -- the font that keeps its pages in textures of the engine
//
// The program exports magma::PixmapFontUnreal::Load( const char *, const char *, magma::Package *
// ). The other names are invented.
#define MAGMA_WITH_EXCEPTIONS

#include "../../core/archive.h"
#include "../../engine/client.h"
#include "../../engine/engine.h"
#include "../../engine/viewport.h"
#include "../../materials/textures.h"
#include "pixmap_font_unreal.h"

namespace magma {

// FontFactoryUnreal::CreateFont
Font *FontFactoryUnreal::CreateFont(int type)
{
    if (type == 0)
        return new PixmapFontUnreal;
    return 0;
}

// PixmapFontUnreal::PixmapFontUnreal
PixmapFontUnreal::PixmapFontUnreal() : textures(0)
{
    memset(largerFonts, 0, sizeof(largerFonts));
}

// PixmapFontUnreal::~PixmapFontUnreal
PixmapFontUnreal::~PixmapFontUnreal()
{
    delete largerFonts[SIZE_Medium];
    delete largerFonts[SIZE_Large];
    GMalloc->Free(textures);
    textures = 0;
}

// PixmapFontUnreal::Load: two of the fonts have larger drawings for wide screens
bool PixmapFontUnreal::Load(const char *directory, const char *inName, Package *package)
{
    if (stricmp(inName, "Bios Three Regular 20") == 0) {
        largerFonts[SIZE_Medium] = new PixmapFontUnreal;
        largerFonts[SIZE_Medium]->Load(directory, "Bios Three Regular 32", package);
        largerFonts[SIZE_Large] = new PixmapFontUnreal;
        largerFonts[SIZE_Large]->Load(directory, "Bios Three Regular 48", package);
    } else if (stricmp(inName, "Prototype Regular 13") == 0) {
        largerFonts[SIZE_Medium] = new PixmapFontUnreal;
        largerFonts[SIZE_Medium]->Load(directory, "Prototype Regular 26", package);
        largerFonts[SIZE_Large] = new PixmapFontUnreal;
        largerFonts[SIZE_Large]->Load(directory, "Prototype Regular 36", package);
    }
    return PixmapFont::Load(directory, inName, package);
}

// PixmapFontUnreal::GetScreenFont
PixmapFontUnreal *PixmapFontUnreal::GetScreenFont() const
{
    DWORD width = GEngine->Client->Viewports(0)->SizeX;
    if (width >= 1280 && largerFonts[SIZE_Large])
        return largerFonts[SIZE_Large];
    if (width >= 800 && largerFonts[SIZE_Medium])
        return largerFonts[SIZE_Medium];
    return 0;
}

// PixmapFontUnreal::GetLineHeight
int PixmapFontUnreal::GetLineHeight()
{
    PixmapFontUnreal *font = GetScreenFont();
    if (font)
        return font->lineHeight;
    return lineHeight;
}

// PixmapFontUnreal::GetCharacterWidth
int PixmapFontUnreal::GetCharacterWidth(unsigned short character)
{
    PixmapFontUnreal *font = GetScreenFont();
    if (font)
        return font->PixmapFont::GetCharacterWidth(character);
    return PixmapFont::GetCharacterWidth(character);
}

// PixmapFontUnreal::GetLineWidth
int PixmapFontUnreal::GetLineWidth(const wchar_t *text)
{
    PixmapFontUnreal *font = GetScreenFont();
    if (font)
        return font->PixmapFont::GetLineWidth(text);
    return PixmapFont::GetLineWidth(text);
}

// PixmapFontUnreal::Serialize: keeps the textures from the collector of unused objects
void PixmapFontUnreal::Serialize(FArchive &Ar)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        for (int page = 0; page < pageCount; page++)
            if (textures[page])
                Ar << (UObject *&)textures[page];
        for (int size = 0; size < SIZE_Count; size++)
            if (largerFonts[size])
                largerFonts[size]->Serialize(Ar);
    }
}

} // namespace magma
