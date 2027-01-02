// linker_views.h -- functions of the linkers that linker.h does not declare yet
#ifndef CAMPAIGN_OBJECT_LINKER_VIEWS_H
#define CAMPAIGN_OBJECT_LINKER_VIEWS_H

#include "linker.h"

// VIEW: part of the LOAD_ flags, to be joined with object.h. Both names are invented.
enum {
    LOAD_NoImports   = 0x0080,      // the imports are not looked for
    LOAD_LeaveBroken = 0x1000       // a missing import only marks the package
};

// VIEW: part of ULinker, to be joined with linker.h. The names are invented.
class ULinkerNames : public ULinker {
public:
    FString GetImportText(INT Index);                               // 0x4033f0
    FString GetExportText(INT Index, const TCHAR *RootName);        // 0x4038e0
};

// The linker that reads the package with this name, or with this file. The name is invented.
ULinkerLoad *GetPackageLinker(UObject *Outer, const TCHAR *Filename, DWORD LoadFlags, void *Sandbox,
                              FGuid *Guid);                         // 0x3e3350

INT GetBuildNumber();                                               // 0x402f90, name invented

#endif // CAMPAIGN_OBJECT_LINKER_VIEWS_H
