// debug_mute.h -- D3DX 9: keeps the debug runtime of Direct3D quiet, reads a setting of the registry
//
// The names are invented.
#ifndef CAMPAIGN_LIB_D3DX_DEBUG_MUTE_H
#define CAMPAIGN_LIB_D3DX_DEBUG_MUTE_H

#include "../../core/windows_types.h"

BOOL __stdcall ReadDirect3DSetting(DWORD type, LPCSTR name, void *data, DWORD size);
void __stdcall MuteDirect3D(BOOL mute);

#endif
