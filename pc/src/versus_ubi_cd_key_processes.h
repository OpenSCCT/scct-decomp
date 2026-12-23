// versus_ubi_cd_key_processes.h -- the map of every CCDKeyProcess that exists
//
// The names of the type and of the global are invented.
#ifndef VERSUS_UBI_CD_KEY_PROCESSES_H
#define VERSUS_UBI_CD_KEY_PROCESSES_H

#include "versus_ubi_cd_key_process.h"
#include "versus_ubi_pointer_map.h"

typedef clPointerMap<void*, CCDKeyProcess*> CdKeyProcessMap;

extern CdKeyProcessMap* GCdKeyProcesses;    // 0x10c74e84

#endif
