// comdlg32.h -- what the program takes from comdlg32.dll, named by the import table
#ifndef CAMPAIGN_LIB_WIN32_COMDLG32_H
#define CAMPAIGN_LIB_WIN32_COMDLG32_H

#include "../../core/platform_windows.h"

#define CC_RGBINIT 0x0001
#define CC_FULLOPEN 0x0002

// The colour dialog's input and result.
struct CHOOSECOLORA {
    DWORD lStructSize;
    HWND hwndOwner;
    HWND hInstance;
    DWORD rgbResult;
    DWORD *lpCustColors;
    DWORD Flags;
    LONG lCustData;
    void *lpfnHook;
    const char *lpTemplateName;
};

extern "C" __declspec(dllimport) INT __stdcall ChooseColorA(CHOOSECOLORA *Choose);

#endif // CAMPAIGN_LIB_WIN32_COMDLG32_H
