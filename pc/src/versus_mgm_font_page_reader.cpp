// versus_mgm_font_page_reader.cpp -- the loader of a Magma font's page images, arranged so that its
// unwind code finds the stream buffer's address in retail's stack slot

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include <sstream>

// Class and member names are invented.

// Where a font is read from.
class MgmReader {
public:
    virtual ~MgmReader();
    virtual bool Open(const char *Path);
    virtual void Close();
    virtual void Read(void *Buffer, INT Bytes);

    // FAKEMATCH: the original is not known. An inlined delete at one place and the local Bytes in
    // LoadPageImages only give the unwind code its stack slot. A plain delete everywhere with the
    // reader declared before the loop gives the same bytes.
    void Release() { delete this; }
};

// What the program around the library supplies.
class MgmHostObject {
public:
    virtual void VirtualSlot0();
    virtual MgmReader *CreateReader();
};

MgmHostObject *GetMgmHost();

// A named part of a package.
class MgmResource {
public:
    virtual ~MgmResource();
    void SetName(const char *InName);

protected:
    INT References;
    char Name[0x40];
};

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

class MgmFont : public MgmResource {
public:
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual bool CreateTextures();
    virtual bool LoadPages(const char *Folder, INT Set);

    bool Load(const char *Folder, const char *InName, INT Set);
    bool LoadPageImages(const char *Folder);
    bool Read(MgmReader *Reader, INT &Version);
    void ReleasePageData();

private:
    BYTE unk_48[0x464 - 0x48];
    INT PageFormat;
    _WORD *PageWidths;
    _WORD *PageHeights;
    BYTE PageCount;
    BYTE **PageData;
};

// The colour of a pixel that is read past.
static BYTE GSkippedColor[3];

// What stands between a font's name and a page's number: one space, in writable data.
extern char GMgmPageSeparator[];

// MgmFont::LoadPageImages
bool MgmFont::LoadPageImages(const char *Folder)
{
    for (INT i = 0; i < PageCount; i++) {
        PageData[i] = 0;
        std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> > Path;
        Path << Folder << Name << GMgmPageSeparator << i << ".tga";
        MgmReader *Reader = GetMgmHost()->CreateReader();
        if (!Reader)
            return false;
        if (!Reader->Open(Path.str().c_str())) {
            delete Reader;
            return false;
        }

        MgmTgaHeader Header;
        Reader->Read(&Header.CommentLength, sizeof(Header.CommentLength));
        Reader->Read(&Header.PaletteType, sizeof(Header.PaletteType));
        Reader->Read(&Header.ImageType, sizeof(Header.ImageType));
        Reader->Read(&Header.PaletteStart, sizeof(Header.PaletteStart));
        Reader->Read(&Header.PaletteCount, sizeof(Header.PaletteCount));
        Reader->Read(&Header.PaletteBits, sizeof(Header.PaletteBits));
        Reader->Read(&Header.Left, sizeof(Header.Left));
        Reader->Read(&Header.Top, sizeof(Header.Top));
        Reader->Read(&Header.Width, sizeof(Header.Width));
        Reader->Read(&Header.Height, sizeof(Header.Height));
        Reader->Read(&Header.BitsPerPixel, sizeof(Header.BitsPerPixel));
        Reader->Read(&Header.Descriptor, sizeof(Header.Descriptor));
        if (Header.CommentLength != 0 || Header.PaletteType != 0
            || (Header.ImageType != 3 && Header.ImageType != 2) || Header.PaletteStart != 0
            || Header.PaletteCount != 0 || Header.PaletteBits != 0 || Header.Left != 0
            || Header.Top != 0 || Header.Width != PageWidths[i] || Header.Height != PageHeights[i]
            || (Header.BitsPerPixel != 8 && Header.BitsPerPixel != 32)) {
            Reader->Close();
            delete Reader;
            return false;
        }

        INT Bytes = PageHeights[i] * PageWidths[i];
        PageData[i] = (BYTE *)MagmaMalloc(Bytes, 0);
        for (INT Pixel = 0; Pixel < PageHeights[i] * PageWidths[i]; Pixel++) {
            if (Header.BitsPerPixel == 32)
                Reader->Read(GSkippedColor, sizeof(GSkippedColor));
            Reader->Read(&PageData[i][Pixel], sizeof(BYTE));
        }
        Reader->Close();
        Reader->Release();
    }
    return true;
}

// MgmFont::LoadPages
bool MgmFont::LoadPages(const char *Folder, INT Set)
{
    if (PageFormat < 0 || PageFormat > 1)
        return false;
    return LoadPageImages(Folder);
}
