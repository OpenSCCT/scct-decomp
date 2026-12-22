// versus_mgm_persistent_data.cpp -- the persistent data object for the MGM pages
#include "versus_build.h"
#include "unreal_types.h"

class USPersistentData;

struct FGlobalContext {
    BYTE unk_0[0x184];
    USPersistentData *PersistentData;
};
extern FGlobalContext *GGlobalContext;

// GetMgmPersistentData
USPersistentData *GetMgmPersistentData()
{
    return GGlobalContext->PersistentData;
}
