// Archive interface shared by Versus property and asset serialization.
#ifndef VERSUS_ARCHIVE_H
#define VERSUS_ARCHIVE_H

#include "unreal_types.h"
#include "versus_core_archive.h"

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

class FLazyLoader;
class UObject;
class FName;

#endif
