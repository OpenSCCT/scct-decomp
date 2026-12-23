// versus_window_objects.h -- windows, their arrays and the services the Window package uses
//
// Companion of versus_window_message_dispatch.h for the units that take windows out of the
// global lists: its arrays have the search and removal functions those units link with. Names of
// virtual functions are ours, taken from the message or caller that reaches them.
#ifndef VERSUS_WINDOW_OBJECTS_H
#define VERSUS_WINDOW_OBJECTS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "windows_dispatch_types.h"
#include "versus_malloc.h"
#include "versus_core_notify_hook.h"
#include "versus_core_config_cache.h"
#include "versus_app_instance.h"
#include "versus_core_names.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_globals.h"

extern "C" {
__declspec(dllimport) BOOL __stdcall GetWindowRect(HWND Window, RECT *Rect);
__declspec(dllimport) BOOL __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) BOOL __stdcall ClientToScreen(HWND Window, POINT *Point);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) BOOL __stdcall IsZoomed(HWND Window);
__declspec(dllimport) BOOL __stdcall DestroyWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    BOOL bRepaint);
__declspec(dllimport) BOOL __stdcall SetWindowPos(HWND Window, HWND After, INT X, INT Y, INT Width,
    INT Height, UINT Flags);
__declspec(dllimport) INT __stdcall GetSystemMetrics(INT Index);
__declspec(dllimport) BOOL __stdcall DeleteObject(HANDLE Object);
__declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD ExStyle, const TCHAR *ClassName,
    const TCHAR *WindowName, DWORD Style, INT X, INT Y, INT Width, INT Height, HWND Parent,
    HMENU Menu, HINSTANCE Instance, void *Param);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
void *__cdecl _alloca(unsigned int Size);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

// The executable makes only the wide call of each pair. All it shows of the other half is the ebp
// frame that an _alloca leaves in functions like 0x2155f0, so that half is a guess. No evidence is
// on file for the names GUnicodeOS, winGetSizeANSI, winToANSI, TCHAR_TO_ANSI and TCHAR_CALL_OS.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

class FArray {
public:
    void *Data;
    INT ArrayNum, ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    ~TArray()
    {
        for (INT i = 0; i < ArrayNum; ++i)
            ((T *)Data)[i].~T();
        FArray::Remove(0, ArrayNum, sizeof(T));
    }
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT i = FArray::Add(1, sizeof(T));
        (*this)(i) = Item;
        return i;
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    INT RemoveItem(const T &Item);
};

#include "versus_core_name_table.h"

// Takes every copy of Item out of the array; returns how many there were.
template<class T> INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT i = 0; i < ArrayNum; i++)
        if ((*this)(i) == Item)
            Remove(i--, 1, sizeof(T));
    return OriginalNum - ArrayNum;
}

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return Num() ? &(*this)(0) : L""; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

class FArchive;
class WWindow;

#include "versus_window_types.h"

// Every window that exists, and those waiting to be deleted by the window manager.

#endif // VERSUS_WINDOW_OBJECTS_H
