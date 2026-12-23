// lan_server_array.cpp -- the destructor of the array that lists the servers a LAN client
// has found
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/memory_allocator.h"
#include "../../core/containers.h"
#include "../../core/array_free.h"
#include "../../core/array_destroy.h"
#include "../../core/array_remove.h"

// One server a client link has heard of; game/lan/lan_links.h names its members.
struct FLanServer {
    BYTE unk_0[0xa8];
};

// The servers the client links of this process have found.
TArray<FLanServer> GLanServers;

// Scaffolding for the link, not part of the unit.
void Driver_LanServerArray(TArray<FLanServer> *Arrays)
{
    Arrays[0].~TArray<FLanServer>();
    Arrays[1].~TArray<FLanServer>();
}
