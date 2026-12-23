#ifndef VERSUS_LIB_D3DX_SETTINGS_H
#define VERSUS_LIB_D3DX_SETTINGS_H

#include "../unicows/windows_dispatch_types.h"

BOOL GetD3DRegValue(DWORD expectedType, LPSTR name, LPVOID data, DWORD size);
BOOL isMMXprocessor();

#endif
