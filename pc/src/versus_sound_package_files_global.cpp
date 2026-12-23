// versus_sound_package_files_global.cpp -- the sound package files, constructed at startup
#include "versus_static_mesh_arrays.h"

class FString : public TArray<TCHAR> {
public:
    FString() {}
    ~FString();                         // RVA 0x48b0
};

#include "versus_sound_packages.h"

FSoundPackageFiles GSoundPackageFiles;       // RVA 0x397bf0
