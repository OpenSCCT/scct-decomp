// versus_mgm_font_page_images.cpp -- loads the pages of a Magma font from TGA files

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"
#include "versus_mgm_globals.h"

#include <sstream>

// The header of a TGA image.
struct MgmTgaHeader {
    BYTE CommentLength;
    BYTE PaletteType;
    BYTE ImageType;
    short PaletteStart;
    short PaletteCount;
    BYTE PaletteBits;
    short Left;
    short Top;
    short Width;
    short Height;
    BYTE BitsPerPixel;
    BYTE Descriptor;
};

// The colour of a pixel that is read past.
static BYTE GSkippedColor[3];

// MgmFont::LoadPageImages
bool MgmFont::LoadPageImages(const char *Folder)
{
    MgmStream *Stream;
    for (INT i = 0; i < PageCount; i++) {
        PageData[i] = 0;
        std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> > Path;
        Path << Folder << Name << GMgmPageSeparator << i << ".tga";
        Stream = GetMgmHost()->CreateStream();
        if (!Stream)
            return false;
        if (!Stream->Open(Path.str().c_str())) {
            delete Stream;
            return false;
        }

        MgmTgaHeader Header;
        Stream->Read(&Header.CommentLength, sizeof(Header.CommentLength));
        Stream->Read(&Header.PaletteType, sizeof(Header.PaletteType));
        Stream->Read(&Header.ImageType, sizeof(Header.ImageType));
        Stream->Read(&Header.PaletteStart, sizeof(Header.PaletteStart));
        Stream->Read(&Header.PaletteCount, sizeof(Header.PaletteCount));
        Stream->Read(&Header.PaletteBits, sizeof(Header.PaletteBits));
        Stream->Read(&Header.Left, sizeof(Header.Left));
        Stream->Read(&Header.Top, sizeof(Header.Top));
        Stream->Read(&Header.Width, sizeof(Header.Width));
        Stream->Read(&Header.Height, sizeof(Header.Height));
        Stream->Read(&Header.BitsPerPixel, sizeof(Header.BitsPerPixel));
        Stream->Read(&Header.Descriptor, sizeof(Header.Descriptor));
        if (Header.CommentLength != 0 || Header.PaletteType != 0
            || (Header.ImageType != 3 && Header.ImageType != 2) || Header.PaletteStart != 0
            || Header.PaletteCount != 0 || Header.PaletteBits != 0 || Header.Left != 0
            || Header.Top != 0 || Header.Width != PageWidths[i] || Header.Height != PageHeights[i]
            || (Header.BitsPerPixel != 8 && Header.BitsPerPixel != 32)) {
            Stream->Close();
            delete Stream;
            return false;
        }

        PageData[i] = (BYTE *)MagmaMalloc(PageHeights[i] * PageWidths[i], 0);
        for (INT Pixel = 0; Pixel < PageHeights[i] * PageWidths[i]; Pixel++) {
            if (Header.BitsPerPixel == 32)
                Stream->Read(GSkippedColor, sizeof(GSkippedColor));
            Stream->Read(&PageData[i][Pixel], sizeof(BYTE));
        }
        Stream->Close();
        delete Stream;
    }
    return true;
}

// MgmFont::LoadPages
bool MgmFont::LoadPages(const char *Folder, MgmPackage *Package)
{
    if (Format < 0 || Format > 1)
        return false;
    return LoadPageImages(Folder);
}
