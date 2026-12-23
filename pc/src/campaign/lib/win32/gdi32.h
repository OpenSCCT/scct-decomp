// gdi32.h -- imports by DLL, with the handle types they take.
#ifndef CAMPAIGN_LIB_WIN32_GDI32_H
#define CAMPAIGN_LIB_WIN32_GDI32_H

// The Win32 GDI object handle type, as windef.h declares it.

typedef void* HGDIOBJ;

// A function imported from GDI32.dll. The retail import table names it DeleteObject.

extern "C" __declspec(dllimport) int __stdcall DeleteObject(HGDIOBJ Object);

#endif
