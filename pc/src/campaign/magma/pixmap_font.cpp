// pixmap_font.cpp -- a font whose glyphs were drawn into pictures
#include "font_file.h"
#include "fonts.h"
#include "factories.h"
#include "lookups.h"
#include "manager.h"
#include "streams.h"
#include "text_helpers.h"
#include <string.h>

namespace magma {

// The header of a TGA image.
struct ImageHeader {
    unsigned char commentLength;
    unsigned char paletteType;
    unsigned char imageType;
    short paletteStart;
    short paletteCount;
    unsigned char paletteBits;
    short left;
    short top;
    short width;
    short height;
    unsigned char bitsPerPixel;
    unsigned char descriptor;
};

// PixmapFont::PixmapFont
PixmapFont::PixmapFont()
    : format(1), pageWidths(0), pageHeights(0), pageCount(0), pageData(0)
{
}

// PixmapFont::ReleasePageData
void PixmapFont::ReleasePageData()
{
    if (pageData) {
        for (int i = 0; i < pageCount; ++i)
            Free(pageData[i]);
        Free(pageData);
        pageData = 0;
    }
}

// PixmapFont::CreateTextures
bool PixmapFont::CreateTextures()
{
    return true;
}

// PixmapFont::GetCharacterWidth
int PixmapFont::GetCharacterWidth(unsigned short character)
{
    unsigned short glyph = characters.GetGlyph(character);
    if (glyph > glyphCount)
        return 0;
    return glyphs[glyph].advance;
}

// PixmapFont::GetLineWidth
int PixmapFont::GetLineWidth(const wchar_t *text)
{
    int width = 0;
    while (*text >= ' ') {
        width += glyphs[characters.GetGlyph(*text)].advance;
        ++text;
    }
    return width;
}

// PixmapFont::~PixmapFont
PixmapFont::~PixmapFont()
{
    ReleasePageData();
    Free(pageWidths);
    Free(pageHeights);
}

// PixmapFont::LoadPageImages
bool PixmapFont::LoadPageImages(const char *directory)
{
    for (int i = 0; i < pageCount; ++i) {
        pageData[i] = 0;
        String path = Format("%s%s %d.tga", directory, name, i);
        FileAccess *access = GetHost()->CreateFileAccess();
        if (!access)
            return false;
        if (!access->Open(path.c_str())) {
            delete access;
            return false;
        }
        ImageHeader header;
        access->Read(&header.commentLength, sizeof(header.commentLength));
        access->Read(&header.paletteType, sizeof(header.paletteType));
        access->Read(&header.imageType, sizeof(header.imageType));
        access->Read(&header.paletteStart, sizeof(header.paletteStart));
        access->Read(&header.paletteCount, sizeof(header.paletteCount));
        access->Read(&header.paletteBits, sizeof(header.paletteBits));
        access->Read(&header.left, sizeof(header.left));
        access->Read(&header.top, sizeof(header.top));
        access->Read(&header.width, sizeof(header.width));
        access->Read(&header.height, sizeof(header.height));
        access->Read(&header.bitsPerPixel, sizeof(header.bitsPerPixel));
        access->Read(&header.descriptor, sizeof(header.descriptor));
        if (header.commentLength != 0 || header.paletteType != 0
            || (header.imageType != 3 && header.imageType != 2)
            || header.paletteStart != 0 || header.paletteCount != 0 || header.paletteBits != 0
                || header.left != 0
            || header.top != 0 || header.width != pageWidths[i] || header.height != pageHeights[i]
            || (header.bitsPerPixel != 8 && header.bitsPerPixel != 32)) {
            access->Close();
            delete access;
            return false;
        }
        pageData[i] = (unsigned char *)Malloc(pageHeights[i] * pageWidths[i], 0);
        for (int pixel = 0; pixel < pageHeights[i] * pageWidths[i]; ++pixel) {
            if (header.bitsPerPixel == 32)
                access->Read(skippedColor, sizeof(skippedColor));
            access->Read(&pageData[i][pixel], 1);
        }
        access->Close();
        delete access;
    }
    return true;
}

// PixmapFont::Load
bool PixmapFont::Load(const char *directory, const char *inName, Package *package)
{
    if (directory && inName) {
        SetName(inName);
        String path = String(directory) + inName + ".mft";
        FileAccess *access = GetHost()->CreateFileAccess();
        if (!access)
            return false;
        File *file = new File(path, access);
        if (file->Open()) {
            short version = 0;
            if (!Read(file, version)) {
                access->Close();
                delete access;
                return false;
            }
            file->Close();
            delete file;
            delete access;
            if (version >= 130 && !LoadPages(directory, package))
                return false;
            if (!CreateTextures())
                return false;
            ReleasePageData();
            return true;
        }
        delete file;
        delete access;
    }
    return false;
}

// PixmapFont::LoadPages
bool PixmapFont::LoadPages(const char *directory, Package *)
{
    if (format < 0 || format > 1)
        return false;
    return LoadPageImages(directory);
}

} // namespace magma
