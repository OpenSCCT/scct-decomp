// base_archive_global.cpp -- the archive that stores nothing, constructed at startup
//
// The object at RVA 0x3cac78 adds nothing to FArchive except that it reports saving. The pointer
// at RVA 0x371af8 selects it. Its class name is invented.
#include "../core/archive_bytes.h"

// FBaseSavingArchive (invented name)
class FBaseSavingArchive : public FArchive {
public:
    FBaseSavingArchive() { ArIsSaving = 1; }
};

FBaseSavingArchive GBaseSavingArchive;
