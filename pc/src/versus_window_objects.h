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

struct tagRECT {
    LONG left, top, right, bottom;
};
typedef tagRECT RECT;
struct tagPOINT {
    LONG x, y;
};
typedef tagPOINT POINT;
struct HBITMAP__;
typedef HBITMAP__ *HBITMAP;
struct HBRUSH__;
typedef HBRUSH__ *HBRUSH;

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

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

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

// Takes every copy of Item out of the array; returns how many there were.
template<class T> INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT i = 0; i < ArrayNum; i++)
        if ((*this)(i) == Item)
            Remove(i--, 1, sizeof(T));
    return OriginalNum - ArrayNum;
}

extern const TCHAR EmptyText[];

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return Num() ? &(*this)(0) : L""; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

enum EName {
    NAME_None = 0,
    NAME_Title = 0x245
};
struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    const TCHAR *operator*() const { return Names(Index)->Name; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
    static TArray<FNameEntry *> Names;
};

class FConfigCache {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL unk, const TCHAR *Key,
        const TCHAR *Filename);
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void SetString(const TCHAR *Section, UBOOL unk, const TCHAR *Key, const TCHAR *Value,
        const TCHAR *Filename);
};
extern FConfigCache *GConfig;

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

struct FPoint {
    INT X, Y;
    FPoint() {}
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
    FPoint(const POINT &P) : X(P.x), Y(P.y) {}
    operator POINT *() const { return (POINT *)this; }
};
struct FRect {
    FPoint Min, Max;
    FRect() {}
    FRect(INT X0, INT Y0, INT X1, INT Y1) : Min(X0, Y0), Max(X1, Y1) {}
    FRect(FPoint InMin, FPoint InMax) : Min(InMin), Max(InMax) {}
    FRect(const RECT &R) : Min(R.left, R.top), Max(R.right, R.bottom) {}
    operator RECT *() const { return (RECT *)this; }
    INT Width() const { return Max.X - Min.X; }
    INT Height() const { return Max.Y - Min.Y; }
};

class FArchive;
class WWindow;

// Told when a window it watches is destroyed.
class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Source);
};

class WWindow {
public:
    virtual void VirtualSlot0();
    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot4();
    virtual void DoDestroy();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual LONG VirtualSlot8(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual FString GetText();
    virtual void SetText(const TCHAR *Text);
    virtual INT GetLength();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void OnDestroy();

    HWND hWnd;
    FName PersistentName;
    _WORD ControlId, TopControlId;
    BITFIELD Destroyed : 1;
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;
    FNotifyHook *NotifyHook;
    DWORD unk_1c;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT LastwParam;
    LONG LastlParam;
    LONG unk_38;

    operator HWND() const { return hWnd; }
    // Destroys the window once: marks it, then calls its destroy function.
    void MaybeDestroy()
    {
        if (!Destroyed) {
            Destroyed = 1;
            DoDestroy();
        }
    }
    FRect GetWindowRect(UBOOL bConvert = 1);
    FPoint ScreenToClient(const FPoint &InP);
    FPoint ClientToScreen(const FPoint &InP);
    FRect ScreenToClient(const FRect &InR);
    FRect ClientToScreen(const FRect &InR);
    FPoint GetCursorPos();
    void MoveWindow(FRect R, UBOOL bRepaint);
    void VerifyPosition();
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);

    static LRESULT __stdcall StaticProc(HWND Window, UINT Msg, WPARAM WParam, LPARAM LParam);
};

class WControl : public WWindow {
public:
    ~WControl();

    WNDPROC WindowDefWndProc;
};

// Every window that exists, and those waiting to be deleted by the window manager.
extern TArray<WWindow *> GWindows;
extern TArray<WWindow *> GWindowsToDelete;
extern TArray<WWindow *> GUnnamedWindows;
extern HINSTANCE hInstanceWindow;

#endif // VERSUS_WINDOW_OBJECTS_H
