// versus_window_load_bitmap.cpp -- reads a bitmap file into a device bitmap
#include "versus_core_misc.h"
#include "windows_dispatch_types.h"
#include "versus_core_file_manager.h"
#include "versus_windows_gdi_types.h"

#pragma pack(push, 2)
struct BITMAPFILEHEADER {
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1, bfReserved2;
    DWORD bfOffBits;
};
#pragma pack(pop)
struct BITMAPINFOHEADER {
    DWORD biSize;
    LONG biWidth, biHeight;
    WORD biPlanes, biBitCount;
    DWORD biCompression, biSizeImage;
    LONG biXPelsPerMeter, biYPelsPerMeter;
    DWORD biClrUsed, biClrImportant;
};
struct RGBQUAD {
    BYTE rgbBlue, rgbGreen, rgbRed, rgbReserved;
};
struct BITMAPINFO {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD bmiColors[1];
};

extern "C" {
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC DC);
__declspec(dllimport) HBITMAP __stdcall CreateDIBitmap(HDC DC, const BITMAPINFOHEADER *Header,
    DWORD Flags, const void *Bits, const BITMAPINFO *Info, UINT Usage);
}

template <> class TArray<BYTE> : public FArray {
public:
    TArray()
    {
        Data = 0;
        ArrayNum = 0;
        ArrayMax = 0;
    }
    ~TArray();
    BYTE &operator()(INT Index) { return static_cast<BYTE *>(Data)[Index]; }
};

class FFileManager;
UBOOL appLoadFileToArray(TArray<BYTE> &Result, const TCHAR *Filename, FFileManager *FileManager);

// LoadFileToBitmap: returns the bitmap and its size, or no bitmap when the file cannot be read.
HBITMAP LoadFileToBitmap(const TCHAR *Filename, INT &SizeX, INT &SizeY)
{
    enum { CBM_INIT = 4, DIB_RGB_COLORS = 0 };
    TArray<BYTE> Bitmap;
    if (appLoadFileToArray(Bitmap, Filename, GFileManager)) {
        HDC DC = GetDC(0);
        const BITMAPFILEHEADER *File = (BITMAPFILEHEADER *)&Bitmap(0);
        const BITMAPINFO *Info = (BITMAPINFO *)(File + 1);
        const BITMAPINFOHEADER *Header = (BITMAPINFOHEADER *)(File + 1);
        const RGBQUAD *Colors = (RGBQUAD *)(Header + 1);
        const void *Bits = Colors + (1 << Header->biBitCount);
        SizeX = Header->biWidth;
        SizeY = Header->biHeight;
        HBITMAP Result = CreateDIBitmap(DC, Header, CBM_INIT, Bits, Info, DIB_RGB_COLORS);
        ReleaseDC(0, DC);
        return Result;
    }
    return 0;
}
