// Work item 0094: Versus RVA 0xad440, AHUD::~AHUD.
// Placed directly after @delete_AHUD@8 (0xad410), whose deleting destructor
// calls it; the class derives from AActor. Member names are neutral: an
// array of 8 records (0x1c bytes each, destructor at 0xa79000) at 0x2fc and
// an FString at 0x40c.
#include "../../build.h"
#include "../../core/containers.h"
#include "../../core/memory_operators.h"
#include "../../object/object.h"
#include "../../object/object_destroy.h"
#include "../../actor/hud.h"

enum { INDEX_NONE = -1 };

struct FHUDRecord_1c {
    INT Fields[7];
    ~FHUDRecord_1c();                     // 0xa79000
};

AHUD::~AHUD() { ConditionalDestroy(); }
