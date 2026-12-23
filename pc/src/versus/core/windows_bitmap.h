// windows_bitmap.h -- a picture loaded from a file for a window
#ifndef VERSUS_CORE_WINDOWS_BITMAP_H
#define VERSUS_CORE_WINDOWS_BITMAP_H

#include "../../unreal_types.h"
#include "windows_gdi_types.h"

extern "C" __declspec(dllimport) INT __stdcall DeleteObject(HGDIOBJ Object);

HBITMAP LoadFileToBitmap(const TCHAR *Filename, INT &SizeX, INT &SizeY);

class FWindowsBitmap {
public:
    INT SizeX, SizeY, Keep;
    HBITMAP hBitmap;

    FWindowsBitmap(UBOOL InKeep = 0) : SizeX(0), SizeY(0), Keep(InKeep), hBitmap(0) {}
    ~FWindowsBitmap()
    {
        if (hBitmap && !Keep)
            DeleteObject(hBitmap);
    }
    UBOOL LoadFile(const TCHAR *Filename)
    {
        if (hBitmap)
            DeleteObject(hBitmap);
        hBitmap = LoadFileToBitmap(Filename, SizeX, SizeY);
        return hBitmap != 0;
    }
    HBITMAP GetBitmapHandle() { return hBitmap; }
};

#endif
