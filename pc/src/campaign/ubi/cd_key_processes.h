// cd_key_processes.h -- the map of every CCDKeyProcess that exists
//
// The names of the type and of the global are invented.
#ifndef CAMPAIGN_UBI_CD_KEY_PROCESSES_H
#define CAMPAIGN_UBI_CD_KEY_PROCESSES_H

#include "cd_key_process.h"
#include "pointer_map.h"

typedef clPointerMap<void*, CCDKeyProcess*> CdKeyProcessMap;

extern CdKeyProcessMap* GCdKeyProcesses;

#endif
