// versus_window_controls.h -- the Window package's window, dialog and control classes
//
// Layouts as the Versus constructors show them. Class names follow what each window is used for;
// members nothing identifies keep their offsets.
//
// The units recorded from each source are tied to the exact declarations it was linked with, so
// what only the property windows, the wizard pages or the error handler use is under
// WINDOW_PROPERTIES, WINDOW_WIZARD or WINDOW_ERROR_HANDLER, which their sources define.
#ifndef VERSUS_WINDOW_CONTROLS_H
#define VERSUS_WINDOW_CONTROLS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_names.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_delegate.h"

typedef unsigned short WORD;
typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
#ifdef WINDOW_PROPERTIES
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
#endif
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
    TArray() {}
    __declspec(noinline) ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
#endif
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

class WControl;

class WTerminal;

class FString
{
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const TCHAR *In);
    ~FString();
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    FString(const FString &Other);
#endif
    FString &operator=(const TCHAR *Other);
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    FString operator+(const TCHAR *Str) const;
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
#endif
};

#include "versus_window_terminals.h"
#include "versus_window_dialogs.h"

inline WEditTerminal::WEditTerminal(WTerminal *InOwner, INT InId)
    : WEdit(InOwner, InId), OwnerTerminal(InOwner) {}

#endif // VERSUS_WINDOW_CONTROLS_H
