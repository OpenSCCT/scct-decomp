// native_exports.cpp -- the addresses of native script functions and of other things by name
#include "../core/app_strings.h"
#include "class.h"
#include "package.h"

typedef void *(*NativeLookup)(const TCHAR *Name);

extern NativeLookup GNativeLookups[32];         // 0x11312338

UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);      // 0x3cbae0
const TCHAR *appCmdLine();                                      // 0x3ccbd0

// FindNative (0x3d7630): asks the tables of the program one after the other. The name is invented.
void *FindNative(const TCHAR *Name)
{
    for (INT i = 0; i < ARRAY_COUNT(GNativeLookups); i++) {
        if (GNativeLookups[i]) {
            void *Result = GNativeLookups[i](Name);
            if (Result)
                return Result;
        }
    }
    return 0;
}

// UPackage::GetNativeExport (0x3d82b0): the package itself is not asked. An export that is missing could have been an
// error, the switch -nobind of the command line could have turned that off. This program does nothing either way.
void *UPackage::GetNativeExport(const TCHAR *ExportName, UBOOL Checked)
{
    void *Result = FindNative(ExportName);
    if (!Result && Checked)
        ParseParam(appCmdLine(), L"nobind");
    return Result;
}
