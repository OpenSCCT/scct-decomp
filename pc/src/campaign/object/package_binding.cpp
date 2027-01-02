// package_binding.cpp -- the library with the native code of a package
#include "../core/app_strings.h"
#include "../core/platform_windows.h"
#include "class.h"
#include "package.h"

void *appGetDllHandle(const TCHAR *Filename);       // 0x3d16a0

// BindPackage (0x3dba30): loads the library of an outermost package once. Its native classes register themselves. The
// name is invented.
void BindPackage(UPackage *Package)
{
    if (!Package->unk_28 && !Package->GetOuter() && !Package->unk_2c) {
        TCHAR PathName[256];
        appSprintf(PathName, L"%s%s", appBaseDir(), Package->GetName());
        Package->unk_2c = 1;
        UObject::GObjNoRegister = 0;
        Package->unk_28 = (INT)appGetDllHandle(PathName);
        UObject::GObjNoRegister = 1;
        if (Package->unk_28)
            UObject::ProcessRegistrants();
    }
}
