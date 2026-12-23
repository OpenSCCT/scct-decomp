// Work item 0094: Versus RVA 0xad440, AHUD::~AHUD.
// Placed directly after @delete_AHUD@8 (0xad410), whose deleting destructor
// calls it; the class derives from AActor. Member names are neutral: an
// array of 8 records (0x1c bytes each, destructor at 0xa79000) at 0x2fc and
// an FString at 0x40c.
#include "../../build.h"
#include "../../../unreal_containers.h"
#include "../../core/memory_operators.h"
#include "../../object/object.h"
#include "../../object/object_destroy.h"

enum { INDEX_NONE = -1 };

class AActor : public UObject {
public:
    virtual ~AActor();                    // 0x925d0
    BYTE unk_28[0x2fc - 0x28];
};

struct FHUDRecord_1c {
    INT Fields[7];
    ~FHUDRecord_1c();                     // 0xa79000
};

class AHUD : public AActor {
public:
    virtual ~AHUD();
    FHUDRecord_1c Records[8];             // 0x2fc
    unsigned char unk_3dc[0x40c - 0x3dc];
    FString Text;                         // 0x40c
};

AHUD::~AHUD() { ConditionalDestroy(); }
