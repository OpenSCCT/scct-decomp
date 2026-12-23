// versus_property_items.h -- the property windows' tree items, with all their virtual functions
//
// The slots and offsets are the ones the retail vtables (0x10bf2298, 0x10bf2440, 0x10bf24e8,
// 0x10bf2590) and code show. Functions and members nothing identifies keep their slot numbers and
// offsets.
//
// The executable holds the names of many of these window and item classes as text, and the script
// packages have EdFindable and the EditInline flags. No evidence is recorded for the other names
// here. SubEval, GrabChar, _Offset, PersistentName, MdiChild, NotifyHook and PerformCreateWindowEx
// say more than the code shows, and the executable and the script packages have none of them. Where
// they came from is an open question: do not cite them as evidence. NextControlId is invented.
#ifndef VERSUS_PROPERTY_ITEMS_H
#define VERSUS_PROPERTY_ITEMS_H

#include "versus_property_core.h"
#include "versus_property_classes.h"
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_notify_hook.h"
#include "versus_core_archive.h"
#include "versus_app_instance.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_delegate.h"
#include "versus_window_globals.h"

typedef unsigned __int64 QWORD;
typedef unsigned int UINT;
typedef long LONG;
typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef struct HMENU__ *HMENU;
typedef struct HINSTANCE__ *HINSTANCE;

struct tagDRAWTEXTPARAMS;
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

#define EM_SETSEL 0x00b1
#define EM_SETMODIFY 0x00b9
#define WM_SETREDRAW 0x000b
#define WM_SETFONT 0x0030
#define TBM_GETPOS 0x0400
#define TBM_SETPOS 0x0405
#define LB_ADDSTRING 0x0180
#define LB_INSERTSTRING 0x0181
#define LB_DELETESTRING 0x0182
#define LB_GETCOUNT 0x018b
#define LB_FINDSTRING 0x018f
#define LB_GETITEMRECT 0x0198
#define LB_GETITEMDATA 0x0199
#define LB_GETCARETINDEX 0x019f
#define DEFAULT_GUI_FONT 17
#define TRANSPARENT 1
#define DT_WINDOW_TEXT 0x8024       // end ellipsis, vertical centre, single line
#define WS_EX_TOOLWINDOW 0x0080
#define WS_EX_CLIENTEDGE 0x0200
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_VSCROLL 0x00200000
#define CBS_DROPDOWNLIST 0x0003
#define CBS_SORT 0x0100
#define CW_USEDEFAULT ((INT)0x80000000)

extern "C" {
__declspec(dllimport) INT __stdcall FillRect(HDC DC, const RECT *Rect, HBRUSH Brush);
__declspec(dllimport) INT __stdcall SetBkMode(HDC DC, INT Mode);
__declspec(dllimport) DWORD __stdcall SetTextColor(HDC DC, DWORD Color);
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC DC);
__declspec(dllimport) HANDLE __stdcall GetStockObject(INT Object);
__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(DWORD Color);
__declspec(dllimport) INT __stdcall DeleteObject(HANDLE Object);
__declspec(dllimport) INT __stdcall UpdateWindow(HWND Window);
__declspec(dllimport) INT __stdcall InvalidateRect(HWND Window, const RECT *Rect, INT Erase);
__declspec(dllimport) INT __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    INT bRepaint);
__declspec(dllimport) INT __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) INT __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) INT __stdcall GetClientRect(HWND Window, RECT *Rect);
__declspec(dllimport) INT __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) INT __stdcall DestroyWindow(HWND Window);
__declspec(dllimport) INT __stdcall GetTextExtentPoint32W(HDC DC, const TCHAR *Text, INT Count,
    SIZE *Size);
__declspec(dllimport) INT __stdcall TextOutW(HDC DC, INT X, INT Y, const TCHAR *Text, INT Count);
__declspec(dllimport) INT __stdcall DrawTextExW(HDC DC, TCHAR *Text, INT Count, RECT *Rect,
    UINT Format, tagDRAWTEXTPARAMS *Params);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

// guess: each text call also had an ANSI form that is never made here. Retail does not show that
// call, only the stack frame its _alloca needs: without it the item drawing functions do not match.
// No evidence is recorded for the names of these macros and conversion functions.
#define GUnicodeOS 1
extern "C" {
__declspec(dllimport) LONG __stdcall SendMessageA(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) INT __stdcall TextOutA(HDC DC, INT X, INT Y, const ANSICHAR *Text,
    INT Count);
__declspec(dllimport) INT __stdcall DrawTextExA(HDC DC, ANSICHAR *Text, INT Count, RECT *Rect,
    UINT Format, tagDRAWTEXTPARAMS *Params);
void *__cdecl _alloca(unsigned int Size);
}
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
#define TextOutX(DC, X, Y, Text, Count) \
    TCHAR_CALL_OS(TextOutW(DC, X, Y, Text, Count), \
        TextOutA(DC, X, Y, TCHAR_TO_ANSI(Text), Count))
#define DrawTextExX(DC, Text, Count, Rect, Format, Params) \
    TCHAR_CALL_OS(DrawTextExW(DC, Text, Count, Rect, Format, Params), \
        DrawTextExA(DC, TCHAR_TO_ANSI(Text), Count, Rect, Format, Params))

extern HBRUSH BrushBlack;
extern HBRUSH BrushGrayA0;
extern HBRUSH BrushGrayC5;
extern HBRUSH BrushGrayB4;
extern HBRUSH BrushGray40;
extern HBRUSH BrushGrayA0Alternate;

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

class FTreeItem;
class WControl;
struct FVector;

#include "versus_window_tree_items.h"

inline FRect WWindow::GetClientRect() const
{
    RECT R;
    ::GetClientRect(hWnd, &R);
    return FRect(R.left, R.top, R.right, R.bottom);
}

inline void WWindow::MoveWindow(FRect Rect, UBOOL bRepaint)
{
    ::MoveWindow(hWnd, Rect.Min.X, Rect.Min.Y, Rect.Width(), Rect.Height(), bRepaint);
}

inline void WLabel::OpenWindow(UBOOL bVisible)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0), 0, 0, 0, 0,
        Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WCoolButton::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height,
    const TCHAR *Text)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(0, L"BUTTON", WS_CHILD | (bVisible ? WS_VISIBLE : 0), X, Y, Width,
        Height, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
    SetText(Text);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WEdit::OpenWindow(DWORD Style)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, Style, 0, 0, 0, 0, Parent->hWnd, (HMENU)ControlId,
        (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WEdit::SetSelection(INT First, INT Last)
{
    SendMessageX(*this, EM_SETSEL, First, Last);
}

inline void WEdit::SetModify(UBOOL bModified)
{
    SendMessageX(*this, EM_SETMODIFY, bModified, 0);
}

inline INT WTrackBar::GetPos()
{
    return SendMessageX(*this, TBM_GETPOS, 0, 0);
}

inline void WTrackBar::SetPos(INT Pos)
{
    SendMessageX(*this, TBM_SETPOS, 1, Pos);
}

inline void WComboBox::OpenWindow(UBOOL bVisible, UBOOL bSort)
{
    WWindow *Parent = OwnerWindow;
    PerformCreateWindowEx(0, 0,
        WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST | (bSort ? CBS_SORT : 0)
            | (bVisible ? WS_VISIBLE : 0),
        0, 0, 64, 384, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

inline void WItemBox::OpenWindow(DWORD Style)
{
    bMultiSelect = 0;
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, Style, 0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId,
        hInstanceWindow);
    SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// Loops that test this count are not turned over, which only a choice in the text explains.
inline INT WItemBox::GetCount()
{
    return TCHAR_CALL_OS(SendMessageX(*this, LB_GETCOUNT, 0, 0),
        SendMessageA(*this, LB_GETCOUNT, 0, 0));
}

inline INT WItemBox::GetCurrent()
{
    return SendMessageX(*this, LB_GETCARETINDEX, 0, 0);
}

inline INT WItemBox::FindItem(FTreeItem *Item)
{
    return SendMessageX(*this, LB_FINDSTRING, -1, (LONG)Item);
}

inline FTreeItem *WItemBox::GetItem(INT Index)
{
    return (FTreeItem *)SendMessageX(*this, LB_GETITEMDATA, Index, 0);
}

inline void WItemBox::AddItem(FTreeItem *Item)
{
    SendMessageX(*this, LB_ADDSTRING, 0, (LONG)Item);
}

inline void WItemBox::DeleteItem(INT Index)
{
    SendMessageX(*this, LB_DELETESTRING, Index, 0);
}

inline void WItemBox::InsertItemAfter(FTreeItem *Previous, FTreeItem *Item)
{
    INT Index = FindItem(Previous);
    SendMessageX(*this, LB_INSERTSTRING, Index + 1, (LONG)Item);
}

void ResetConfig(UClass *Class);

#endif // VERSUS_PROPERTY_ITEMS_H
