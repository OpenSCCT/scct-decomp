// base_archive_global.cpp -- the archive that stores nothing, constructed at startup
//
// The pointer
#include "../core/archive_bytes.h"

// FBaseSavingArchive (invented name)
class FBaseSavingArchive : public FArchive {
public:
    FBaseSavingArchive() { ArIsSaving = 1; }
};

FBaseSavingArchive GBaseSavingArchive;
