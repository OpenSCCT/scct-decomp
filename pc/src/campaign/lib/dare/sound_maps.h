// sound_maps.h -- the sound data of the maps, as the maps file holds it and as it is kept in memory
#ifndef CAMPAIGN_LIB_DARE_SOUND_MAPS_H
#define CAMPAIGN_LIB_DARE_SOUND_MAPS_H

#include "sound3d_player.h"

extern "C" {
#include "bank_layout.h"
#include "sndfile.h"
}

// All names are invented. The older C units know parts of these structures as tdstMapMem and tdstMapHeader.

#define NO_MAP (-2)
#define NO_RESOURCE (-2)
#define FIXED_SUB_MAP (-1)
#define MAP_NAME_SIZE 0x21

// A resource as the maps file describes it.
struct ResourceDisk {
    tdstBlockResourceDisk block;
    unsigned long unk_44[7];
};

// A resource whose data belongs to a sub-map.
struct SubMapResource {
    long resource;                  // the number of the resource, with the bits below
    unsigned long offset;           // where its data lies in its block
};

#define RESOURCE_IS_FIXED(resource) ((unsigned long)(resource) >> 31)
#define RESOURCE_IS_LOCALISED(resource) (((unsigned long)(resource) >> 30) & 1)
#define RESOURCE_INDEX(resource) ((resource) & 0xffff)

// A piece of the file that holds the data of several resources.
struct BlockDisk {
    long kind;
    unsigned long size;
    unsigned long disk_size;
    unsigned long offset;
};

struct SubMap {
    long id;
    SubMapResource *resources;
    long resource_count;
    BlockDisk *blocks;
    long block_count;
};

struct MapBlock {
    long kind;
    unsigned char *data;
};

struct BlockList {
    MapBlock *items;
    long count;
};

struct EventList {
    SoundEvent *items;
    long count;
};

struct ResourceDiskList {
    ResourceDisk *items;
    long count;
};

struct SubMapList {
    SubMap *items;
    long count;
};

struct MapHeader {
    long id;
    EventList events;
    ResourceDiskList resources;
    SubMapList sub_maps;
    long data_offset;
    long data_size;
};

struct ResourceList {
    tdstBlockResourceMem *items;
    long count;
};

// The part of a map that holds for every language or for the current one.
struct MapPart {
    long id;
    long sub_map;
    int is_fixed_sub_map_loaded;
    MapHeader *header;
    ResourceList resources;
    BlockList fixed_blocks;
    BlockList blocks;
};

struct SoundMap {
    MapPart common;
    MapPart localised;
    int is_loaded;
    char name[MAP_NAME_SIZE];
};

// Where the maps file holds a map.
struct MapDescriptor {
    int is_fixed;                   // it stays loaded beside the current map
    long id;
    long offset;
    long size;
    char name[MAP_NAME_SIZE];
};

struct MapDescriptorList {
    MapDescriptor *items;
    long count;
};

// The start of the maps file.
struct MapDirectory {
    long version;
    MapDescriptorList maps;
};

class CEventNameConverter;

// The state of the loaded maps. The directories list the maps of the two maps files.
extern int GIsMapDirectoryLoaded;
extern int GIsLocalisedMapDirectoryLoaded;
extern MapDirectory GMapDirectory;
extern MapDirectory GLocalisedMapDirectory;
extern SoundMap GCurrentMap;
extern SoundMap GFixedMap;
extern int GMapsReady;
extern CEventNameConverter *GEventNames;

int InitMaps();
int EndMaps();
int LoadMaps(const char *name, void *memory, long size, void *localised_memory,
             long localised_size);
int __stdcall ChangeSubMap(long id);
void ReloadMaps();
long GetMapEventCount();
int __stdcall GetMapEventIds(unsigned long *ids, unsigned long size);

#endif
