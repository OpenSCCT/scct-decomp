// file_output.h -- D3DX 9: the kernel32.dll import through which images go to a file
#ifndef CAMPAIGN_LIB_D3DX_FILE_OUTPUT_H
#define CAMPAIGN_LIB_D3DX_FILE_OUTPUT_H

#include "../../core/windows_api.h"

extern "C" __declspec(dllimport) BOOL __stdcall WriteFile(HANDLE file, LPCVOID buffer,
                                                          DWORD byteCount, LPDWORD written,
                                                          struct _OVERLAPPED *overlapped);

#endif
