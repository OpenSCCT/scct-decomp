// windows_gdi_types.h -- the Windows structures and handles of the windows and their drawing
#ifndef VERSUS_CORE_WINDOWS_GDI_TYPES_H
#define VERSUS_CORE_WINDOWS_GDI_TYPES_H

#include "../lib/unicows/windows_dispatch_types.h"

typedef struct HBRUSH__ *HBRUSH;
typedef struct HBITMAP__ *HBITMAP;
typedef HANDLE HGDIOBJ;
typedef HANDLE HFONT;

struct tagRECT {
    LONG left, top, right, bottom;
};
typedef tagRECT RECT;

struct tagPOINT {
    LONG x, y;
};
typedef tagPOINT POINT;

struct tagSIZE {
    LONG cx, cy;
};
typedef tagSIZE SIZE;

struct tagMSG {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    POINT pt;
};

struct tagDRAWITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
    HDC hDC;
    RECT rcItem;
    DWORD itemData;
};
typedef tagDRAWITEMSTRUCT DRAWITEMSTRUCT;

struct tagMEASUREITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemWidth, itemHeight;
    DWORD itemData;
};
typedef tagMEASUREITEMSTRUCT MEASUREITEMSTRUCT;

struct tagWINDOWPOS {
    HWND hwnd, hwndInsertAfter;
    INT x, y, cx, cy;
    UINT flags;
};
typedef tagWINDOWPOS WINDOWPOS;

struct tagPAINTSTRUCT {
    HDC hdc;
    BOOL fErase;
    RECT rcPaint;
    BOOL fRestore;
    BOOL fIncUpdate;
    BYTE rgbReserved[32];
};
typedef tagPAINTSTRUCT PAINTSTRUCT;

#endif
