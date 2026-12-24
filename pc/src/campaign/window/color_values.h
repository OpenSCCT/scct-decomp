// color_values.h -- the parts of a colour as the Windows dialogs pack them
#ifndef CAMPAIGN_WINDOW_COLOR_VALUES_H
#define CAMPAIGN_WINDOW_COLOR_VALUES_H

#include "../lib/win32/comdlg32.h"

#define RGB(R, G, B) ((DWORD)(((BYTE)(R) | ((_WORD)((BYTE)(G)) << 8)) | (((DWORD)(BYTE)(B)) << 16)))
#define GetRValue(Rgb) ((BYTE)(Rgb))
#define GetGValue(Rgb) ((BYTE)(((_WORD)(Rgb)) >> 8))
#define GetBValue(Rgb) ((BYTE)((Rgb) >> 16))

#endif // CAMPAIGN_WINDOW_COLOR_VALUES_H
