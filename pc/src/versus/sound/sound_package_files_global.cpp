// sound_package_files_global.cpp -- the sound package files, constructed at startup
#include "../static_mesh/static_mesh_arrays.h"

class FString : public TArray<TCHAR> {
public:
    FString() {}
    ~FString();                         // RVA 0x48b0
};

#include "sound_packages.h"

FSoundPackageFiles GSoundPackageFiles;       // RVA 0x397bf0
