/* versus_d3dx_trace.cpp -- DXTraceW of dxerr8.lib */

#include <stdio.h>
#include <string.h>
#include "windows_dispatch_types.h"

typedef long HRESULT;

extern "C" {
__declspec(dllimport) void __stdcall OutputDebugStringW(LPCWSTR text);
const WCHAR *__stdcall DXGetErrorString8W(HRESULT hr);
}
extern int (__stdcall *pMessageBox)(HWND, LPCWSTR, LPCWSTR, UINT);

enum { MB_ICONERROR = 0x10 };

/* DXTraceW */
extern "C" HRESULT __stdcall DXTraceW(
    const char *file, DWORD line, HRESULT hr, const WCHAR *message, BOOL bPopMessageBox)
{
    WCHAR buffer[3000];
    WCHAR errorText[200];
    WCHAR lineText[50];

    swprintf(lineText, L"%ld", line);
    if (file && strlen(file) + 200 < 3000) {
        swprintf(buffer, L"%S(%s): ", file, lineText);
        OutputDebugStringW(buffer);
    }
    if (message)
        OutputDebugStringW(message);
    swprintf(errorText, L"%s (0x%0.8x)", DXGetErrorString8W(hr), hr);
    swprintf(buffer, L" (hr=%s)", errorText);
    OutputDebugStringW(buffer);
    OutputDebugStringW(L"\n");

    if (bPopMessageBox) {
        if (strlen(file) + wcslen(message) + wcslen(errorText) + wcslen(lineText) + 200 < 3000) {
            swprintf(buffer, L"File: %S\nLine: %s\nError Code: %s\nCalling: %s", file, lineText,
                errorText, message);
            pMessageBox(0, buffer, L"Unexpected error encountered", MB_ICONERROR);
        }
    }
    return hr;
}
