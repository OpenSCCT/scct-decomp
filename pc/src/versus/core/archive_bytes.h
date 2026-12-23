// Archive interface shared by Versus property and asset serialization.
#ifndef VERSUS_CORE_ARCHIVE_BYTES_H
#define VERSUS_CORE_ARCHIVE_BYTES_H

#include "../../unreal_types.h"
#include "archive.h"

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

class FLazyLoader;
class UObject;
class FName;

#endif
