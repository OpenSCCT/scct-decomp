// settings.h -- what the registry and the processor allow the library
#ifndef CAMPAIGN_LIB_D3DX_SETTINGS_H
#define CAMPAIGN_LIB_D3DX_SETTINGS_H

#include "../../core/windows_types.h"

BOOL GetD3DRegValue(DWORD expectedType, LPSTR name, LPVOID data, DWORD size);
BOOL isMMXprocessor();

#endif
