// bitmap_files.cpp -- reads a bitmap file into a bitmap of the display
#include "window_api.h"
#include "../core/files.h"

#define CBM_INIT 4
#define DIB_RGB_COLORS 0

#pragma pack(push, 2)
struct tagBITMAPFILEHEADER {
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1;
    WORD bfReserved2;
    DWORD bfOffBits;
};
#pragma pack(pop)
typedef tagBITMAPFILEHEADER BITMAPFILEHEADER;

struct tagBITMAPINFOHEADER {
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
};
typedef tagBITMAPINFOHEADER BITMAPINFOHEADER;
typedef tagBITMAPINFO BITMAPINFO;

// LoadFileToBitmap: returns the bitmap and its size, or no bitmap when the file cannot be read. The name is that of
// the same function in Versus.
HBITMAP LoadFileToBitmap(const TCHAR *Filename, INT &SizeX, INT &SizeY)
{
    TArray<BYTE> File;
    if (appLoadFileToArray(File, Filename)) {
        HDC DC = GetDC(0);
        const BITMAPFILEHEADER *Header = (const BITMAPFILEHEADER *)&File(0);
        const BITMAPINFOHEADER *Info = (const BITMAPINFOHEADER *)(Header + 1);
        const BYTE *Bits = &File(0) + Header->bfOffBits;
        SizeX = Info->biWidth;
        SizeY = Info->biHeight;
        HBITMAP Bitmap = CreateDIBitmap(DC, Info, CBM_INIT, Bits, (const BITMAPINFO *)Info,
            DIB_RGB_COLORS);
        ReleaseDC(0, DC);
        return Bitmap;
    }
    return 0;
}
