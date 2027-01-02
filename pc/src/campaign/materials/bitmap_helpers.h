// bitmap_helpers.h -- the readers of image files that the texture factory imports
//
// BitmapHelper, PCXHelper, TGAHelper and DDSHelper are the names of the allocation tags at VA 0x110beafc to 0x110beba4.
// The name of the base class, of its functions and of all members is invented, the file headers are named after the
// formats.
#ifndef CAMPAIGN_MATERIALS_BITMAP_HELPERS_H
#define CAMPAIGN_MATERIALS_BITMAP_HELPERS_H

#include "texture_object.h"

#pragma pack(push, 1)
// The head of a BMP file: 0xe bytes
struct FBitmapFile {
    _WORD Type;             // "BM"
    DWORD Size;
    _WORD Reserved1;
    _WORD Reserved2;
    DWORD OffBits;          // 0xa: where the picture starts
};

// What follows it: 0x28 bytes
struct FBitmapInfo {
    DWORD Size;
    DWORD Width;            // 0x4
    DWORD Height;           // 0x8
    _WORD Planes;           // 0xc
    _WORD BitCount;         // 0xe
    DWORD Compression;      // 0x10
    DWORD SizeImage;
    DWORD XPelsPerMeter;
    DWORD YPelsPerMeter;
    DWORD ClrUsed;          // 0x20
    DWORD ClrImportant;
};

// The head of a TGA file: 0x12 bytes
struct FTGAFile {
    BYTE  IdFieldLength;
    BYTE  ColorMapType;
    BYTE  ImageType;        // 0x2
    _WORD ColorMapOrigin;
    _WORD ColorMapLength;   // 0x5
    BYTE  ColorMapEntrySize;
    _WORD XOrigin;
    _WORD YOrigin;
    _WORD Width;            // 0xc
    _WORD Height;           // 0xe
    BYTE  BitsPerPixel;     // 0x10
    BYTE  ImageDescriptor;
};

// The head of a PCX file: 0x80 bytes
struct FPCXFile {
    BYTE  Manufacturer;
    BYTE  Version;
    BYTE  Encoding;
    BYTE  BitsPerPixel;     // 0x3
    _WORD XMin;             // 0x4
    _WORD YMin;
    _WORD XMax;
    _WORD YMax;
    _WORD XDPI;
    _WORD YDPI;
    BYTE  ColorMap[0x30];
    BYTE  Reserved1;
    BYTE  NumPlanes;        // 0x41
    _WORD BytesPerLine;     // 0x42
    _WORD PaletteType;
    BYTE  Filler[0x3a];
};

// The head of a DDS file: 0x80 bytes
struct FDDSFile {
    DWORD Magic;            // "DDS "
    DWORD Size;
    DWORD Flags;            // 0x8
    INT   Height;           // 0xc
    INT   Width;            // 0x10
    DWORD Pitch;
    INT   Depth;            // 0x18
    DWORD MipMapCount;      // 0x1c
    DWORD Reserved1[11];
    DWORD FormatSize;       // 0x4c
    DWORD FormatFlags;      // 0x50
    DWORD FourCC;           // 0x54
    DWORD RGBBitCount;      // 0x58
    DWORD RBitMask;         // 0x5c
    DWORD GBitMask;         // 0x60
    DWORD BBitMask;         // 0x64
    DWORD ABitMask;
    DWORD Caps[4];
    DWORD Reserved2;
};
#pragma pack(pop)

// One image file in memory. Table 0x110be874
class FTextureFile {
public:
    FTextureFile(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat)                  // 0x65840
        : Buffer(InBuffer), Length(InLength), Format(0), bKeepsFormat(bInKeepsFormat)
    {
    }
    virtual ~FTextureFile() {}
    virtual void FillTexture(UTexture *Texture, INT Option2) = 0;       // 1: the second parameter is not used
    virtual bool IsValid(FOutputDevice &Ar) = 0;                        // 2: says what is wrong
    virtual bool HasPalette() { return false; }                         // 3: 0x65880
    virtual bool FillPalette(UPalette *Palette) { return false; }       // 4: 0x65890, whether it has alpha
    virtual INT IsVolume() { return 0; }                                // 5: 0x658a0

    BYTE GetFormat() const { return Format; }
    void SetFormat(BYTE InFormat) { Format = InFormat; }
    void SetSize(INT InWidth, INT InHeight)
    {
        USize = InWidth;
        VSize = InHeight;
    }

    const BYTE *Buffer;         // 0x4
    DWORD       Length;         // 0x8
    BYTE        Format;         // 0xc ETextureFormat
    INT         USize;          // 0x10
    INT         VSize;          // 0x14
    UBOOL       bKeepsFormat;   // 0x18: the texture has its format and its size already
};

// Table 0x110be88c, 0x20 bytes
class FBitmapHelper : public FTextureFile {
public:
    FBitmapHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat);
    virtual ~FBitmapHelper() {}
    virtual void FillTexture(UTexture *Texture, INT Option2);
    virtual bool IsValid(FOutputDevice &Ar);
    virtual bool HasPalette();
    virtual bool FillPalette(UPalette *Palette);

    FBitmapInfo *Info;          // 0x1c
};

// Table 0x110bea34, 0x28 bytes
class FPCXHelper : public FTextureFile {
public:
    FPCXHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat);
    virtual ~FPCXHelper() {}
    virtual void FillTexture(UTexture *Texture, INT Option2);
    virtual bool IsValid(FOutputDevice &Ar);
    virtual bool HasPalette();
    virtual bool FillPalette(UPalette *Palette);

    INT       Width;            // 0x1c
    INT       Height;           // 0x20
    FPCXFile *File;             // 0x24
};

// Table 0x110be9cc, 0x1c bytes
class FTGAHelper : public FTextureFile {
public:
    FTGAHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat);
    virtual ~FTGAHelper() {}
    virtual void FillTexture(UTexture *Texture, INT Option2);
    virtual bool IsValid(FOutputDevice &Ar);
};

// Table 0x110beaa0, 0x20 bytes
class FDDSHelper : public FTextureFile {
public:
    FDDSHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat);
    virtual ~FDDSHelper() {}
    virtual void FillTexture(UTexture *Texture, INT Option2);
    virtual bool IsValid(FOutputDevice &Ar);
    virtual INT IsVolume();

    FDDSFile *File;             // 0x1c
};

// The reader that knows the file, or 0. The name is the one of an allocation tag.
FTextureFile *MakeBitmapHelper(const BYTE *Buffer, INT Length, FOutputDevice &Ar);      // 0x66340

// The bytes that a number of texels takes in a format. The name is invented.
INT GetTextureBytes(INT Format, INT NumTexels);     // 0x66010, in texture_bytes.h

#endif // CAMPAIGN_MATERIALS_BITMAP_HELPERS_H
