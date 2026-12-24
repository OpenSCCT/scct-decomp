// package.h -- UPackage
#ifndef CAMPAIGN_OBJECT_PACKAGE_H
#define CAMPAIGN_OBJECT_PACKAGE_H

#include "object.h"

// Core.Package: 0x38 bytes, 24 virtual functions (table at 0x11132ad8)
class UPackage : public UObject {
public:
    void Destroy();                     // 0x3d99e0
    void Serialize(FArchive &Ar);       // 0x3d99d0

    INT unk_28;
    INT unk_2c;
    INT unk_30;
    UBOOL bDirty;                       // set when an object inside has been changed; the name is invented

    // The address that the program registered under this name, or 0. With Checked a missing one is an
    // error. The package itself is not asked. The name is invented.
    void *GetNativeExport(const TCHAR *ExportName, UBOOL Checked);      // 0x3d82b0

    DECLARE_LAZY_CLASS_IN(UPackage, L"Core")
};

#endif // CAMPAIGN_OBJECT_PACKAGE_H
