// windows_bitmap.h -- a picture from a file for a window
//
// The names of the class and its members are those of Versus. The offsets are those of the picture in the wizard of the
// launcher (0x13680, 0x135b0, 0x13720).
#ifndef CAMPAIGN_WINDOW_WINDOWS_BITMAP_H
#define CAMPAIGN_WINDOW_WINDOWS_BITMAP_H

#include "window_api.h"

HBITMAP LoadFileToBitmap(const TCHAR *Filename, INT &SizeX, INT &SizeY);    // 0x4079a0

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

#endif // CAMPAIGN_WINDOW_WINDOWS_BITMAP_H
