// controls.h -- the Window package's window, dialog and control classes
//
// Layouts as the Versus constructors show them. Class names follow what each window is used for;
// members nothing identifies keep their offsets.
//
// The units recorded from each source are tied to the exact declarations it was linked with, so
// what only the property windows, the wizard pages or the error handler use is under
// WINDOW_PROPERTIES, WINDOW_WIZARD or WINDOW_ERROR_HANDLER, which their sources define.
#ifndef VERSUS_WINDOW_CONTROLS_H
#define VERSUS_WINDOW_CONTROLS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/windows_gdi_types.h"
#include "delegate.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_empty_all.h"
#include "../core/array_add_item.h"

typedef unsigned short WORD;
typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;

template<class T> __declspec(noinline) TArray<T>::~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }

class WControl;

class WTerminal;

#include "terminal.h"
#include "dialog.h"

inline WEditTerminal::WEditTerminal(WTerminal *InOwner, INT InId)
    : WEdit(InOwner, InId), OwnerTerminal(InOwner) {}

#endif // VERSUS_WINDOW_CONTROLS_H
