// sound_maps.cpp -- loads and unloads the sound data of the maps

#include "sound_maps.h"
#include "event_name_converter.h"
#include "project_info.h"
#include "resource_voice.h"
#include "sound_transfer.h"

#include <stdio.h>

// All names are invented. The error texts are the program's.

#define SNDLDMAP_C_FILE                                                                            \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private"      \
    "\\engine\\common\\src\\sndldmap.c"

#define PATH_SIZE 0x100
#define SHOW_ERROR(number, text) SND_fn_vDisplayError(number, text)

extern int GIsMapDirectoryLoaded;
extern int GIsLocalisedMapDirectoryLoaded;
extern MapDirectory GMapDirectory;
extern MapDirectory GLocalisedMapDirectory;
extern SoundMap GCurrentMap;
extern SoundMap GFixedMap;
extern int GMapsReady;
extern CEventNameConverter *GEventNames;

extern "C" {
void __stdcall SND_fn_vResolveFileName(const char *name, char *path, unsigned long size);
void __stdcall SND_fn_vStopBeforeUnLoadResSnd(tdstBlockResourceMem *resource);
void __stdcall SND_fn_vUnLoadResBinarySnd(tdstBlockResourceMem *resource);
unsigned long __cdecl sound_get_event_name_support();
}

int GetPlatformLetter(char *letter);
const char *GetProjectName();
int __stdcall InitEvent(SoundEvent *event, unsigned char *data);
unsigned long GetDiskResourceSize(const tdstBlockResourceDisk *disk);
int IsResourceLoaded(tdstBlockResourceMem *resource);
int LoadResourceNow(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file,
                    unsigned char *data);
void ResetMap(SoundMap *map);
int AddSubMap(long id, int is_fixed);

// GetMapsFileName: the name of the file that holds the maps
int GetMapsFileName(char *name, int localised)
{
    unsigned int length;

    strcpy(name, "MAPS");
    length = strlen(name);
    name[length++] = '.';
    if (localised) {
        name[length++] = 'L';
    } else {
        name[length++] = 'S';
    }
    name[length++] = 'M';
    if (!GetPlatformLetter(&name[length])) {
        return 0;
    }
    name[length + 1] = 0;
    return 1;
}

// GetEventNamesFileName: the name of the file that holds the names of the events
void GetEventNamesFileName(char *name)
{
    char letter[2];

    strcpy(name, GetProjectName());
    strcat(name, ".ET");
    GetPlatformLetter(letter);
    letter[1] = 0;
    strcat(name, letter);
}

// LoadEventNames: adds the names of the events of a map
int LoadEventNames(const char *map)
{
    char name[0x28];
    char path[PATH_SIZE];

    if (!sound_get_event_name_support()) {
        return 1;
    }
    GetEventNamesFileName(name);
    SND_fn_vResolveFileName(name, path, sizeof(path));
    if (!GEventNames) {
        GEventNames = new CEventNameConverter;
        if (!GEventNames) {
            return 0;
        }
    }
    return GEventNames->AddMap(map, path);
}

// FreeMapDirectory: forgets where the maps lie in the file
__forceinline int FreeMapDirectory(int localised)
{
    MapDirectory *directory;
    int *is_loaded;

    if (localised) {
        directory = &GLocalisedMapDirectory;
        is_loaded = &GIsLocalisedMapDirectoryLoaded;
    } else {
        directory = &GMapDirectory;
        is_loaded = &GIsMapDirectoryLoaded;
    }
    if (*is_loaded) {
        if (directory->maps.items) {
            SND_fn_vFreeSnd(directory->maps.items);
        }
        directory->maps.items = 0;
        directory->maps.count = 0;
        *is_loaded = 0;
    } else if (directory->maps.items) {
        return 0;
    }
    return 1;
}

// GetMapDescriptors: reads where the maps lie in the file unless that is known already
MapDescriptorList *GetMapDescriptors(int localised)
{
    MapDirectory *directory;
    int *is_loaded;
    SndFile file = SND_FILE_INVALID;
    MapDescriptor *items = 0;
    unsigned long size;
    unsigned long offset;
    int major;
    int minor;
    int build;
    char name[0x28];
    char path[PATH_SIZE];
    char message[0x400];

    if (localised) {
        directory = &GLocalisedMapDirectory;
        is_loaded = &GIsLocalisedMapDirectoryLoaded;
    } else {
        directory = &GMapDirectory;
        is_loaded = &GIsMapDirectoryLoaded;
    }
    if (!*is_loaded) {
        if (!GetMapsFileName(name, localised)) {
            SHOW_ERROR(E_uwSndCannotOpenFile,
                       "ERROR: Cannot open maps file, maps file name invalid.");
            goto failed;
        }
        SND_fn_vResolveFileName(name, path, sizeof(path));
        file = SND_fn_hOpenFileReadSnd(path);
        if (file == SND_FILE_INVALID) {
            sprintf(message, "ERROR: Cannot open maps file %s.", path);
            SHOW_ERROR(E_uwSndCannotOpenFile, message);
            goto failed;
        }
        if (SND_fn_ulReadFileSnd(file, sizeof(*directory), directory) != sizeof(*directory)) {
            sprintf(message, "ERROR: Error reading, project file is corrupted %s.", path);
            SHOW_ERROR(E_uwSndErrorReadingFile, message);
            goto failed;
        }
        GetEngineVersion(&major, &minor, &build);
        if (directory->version != (major << 16) + minor) {
            SHOW_ERROR(E_uwSndErrorReadingFile, "ERROR: Invalid Maps BigFile version number.");
            goto failed;
        }
        size = directory->maps.count * sizeof(MapDescriptor);
        items = (MapDescriptor *)SND_fn_pvMallocSnd(size);
        if (!items) {
            SHOW_ERROR(E_uwSndMemoryAllocError,
                       "ERROR: Cannot get maps descriptors, memory allocation failed.");
            goto failed;
        }
        offset = (unsigned long)directory->maps.items;
        if (SND_fn_ulSeekFileSnd(file, offset, 0) != offset) {
            SHOW_ERROR(E_uwSndErrorReadingFile, "ERROR: Maps file is corrupted.");
            goto failed;
        }
        if (SND_fn_ulReadFileSnd(file, size, items) != size) {
            SHOW_ERROR(E_uwSndErrorReadingFile, "ERROR: Error reading, project file is corrupted.");
            goto failed;
        }
        SND_fn_vCloseFileSnd(file);
        directory->maps.items = items;
        *is_loaded = 1;
    }
    return &directory->maps;

failed:
    if (items) {
        SND_fn_vFreeSnd(items);
    }
    directory->maps.items = 0;
    directory->maps.count = 0;
    if (file != SND_FILE_INVALID) {
        SND_fn_vCloseFileSnd(file);
    }
    *is_loaded = 0;
    return 0;
}

// FindMap: where a map lies in the file, by its name
MapDescriptor *FindMap(const char *name, int localised)
{
    MapDescriptor *found = 0;
    MapDescriptorList *list = GetMapDescriptors(localised);

    if (list) {
        MapDescriptor *item = list->items;

        for (long i = 0; i < list->count; i++, item++) {
            if (SND_fn_lStriCmp(item->name, name) == 0) {
                found = item;
                break;
            }
        }
        return found;
    }
    SHOW_ERROR(E_uwSndGenericWarning,
               "ERROR: Cannot get Map description, Maps description list is invalid.");
    return 0;
}

// GetResourceMemory: a resource in memory by its number
static __forceinline tdstBlockResourceMem *GetResourceMemory(unsigned long resource)
{
    SoundMap *map;
    int localised;
    ResourceList *list;
    tdstBlockResourceMem *memory;

    if (resource == NO_RESOURCE) {
        return 0;
    }
    map = RESOURCE_IS_FIXED(resource) ? &GFixedMap : &GCurrentMap;
    localised = RESOURCE_IS_LOCALISED(resource);
    resource = RESOURCE_INDEX(resource);
    list = localised ? &map->localised.resources : &map->common.resources;
    memory = &list->items[resource];
    if (!memory) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot find block resource memory");
    }
    return memory;
}

// HasDataInMap: whether the data of a resource comes with the map itself and not with a sub-map
static __forceinline int HasDataInMap(const ResourceDisk *disk)
{
    switch (disk->block.eType) {
    case TYPE_SAMPLE:
    case TYPE_MULTITRACK:
        return GetDiskResourceSize(&disk->block);
    }
    return 1;
}

// ReadMap: loads the common or the localised part of a map
int ReadMap(MapDescriptor *descriptor, int localised, void *memory, unsigned long memory_size)
{
    SndFile file = SND_FILE_INVALID;
    tdstBlockResourceMem *resources = 0;
    SoundMap *map;
    MapHeader **header_link;
    MapHeader *header;
    unsigned char *data;
    ResourceList *list;
    unsigned long size;
    unsigned long offset;
    long loaded;
    int is_fixed_loaded;
    long i;
    char name[0x28];
    char message[0x80];
    char path[PATH_SIZE];

    if (!descriptor) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot find map in project.");
        return 0;
    }
    map = descriptor->is_fixed ? &GFixedMap : &GCurrentMap;
    size = descriptor->size;
    offset = descriptor->offset;
    if (localised) {
        loaded = map->localised.id;
        list = &map->localised.resources;
        header_link = &map->localised.header;
        is_fixed_loaded = GFixedMap.localised.id != NO_MAP;
    } else {
        loaded = map->common.id;
        list = &map->common.resources;
        header_link = &map->common.header;
        is_fixed_loaded = GFixedMap.common.id != NO_MAP;
    }
    if (descriptor->is_fixed && is_fixed_loaded) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Map fix is already loaded.");
        return 0;
    }
    if (loaded != NO_MAP) {
        SHOW_ERROR(E_uwSndGenericWarning,
                   "ERROR: A map is already loaded, cannot load more than one map at a time.");
        return 0;
    }
    if (!memory) {
        *header_link = (MapHeader *)SND_fn_pvMallocSnd(size);
    } else {
        *header_link = memory_size == size ? (MapHeader *)memory : 0;
    }
    header = *header_link;
    if (!header) {
        SHOW_ERROR(E_uwSndMemoryAllocError,
                   "ERROR: Cannot allocate sufficient memory to load map descriptor.");
        goto failed;
    }
    if (!GetMapsFileName(name, localised)) {
        SHOW_ERROR(E_uwSndCannotOpenFile, "ERROR: Cannot open maps file, maps file name invalid.");
        goto failed;
    }
    SND_fn_vResolveFileName(name, path, sizeof(path));
    file = SND_fn_hOpenFileReadSnd(path);
    if (file == SND_FILE_INVALID) {
        SHOW_ERROR(E_uwSndCannotOpenFile, "ERROR: Cannot open maps file.");
        goto failed;
    }
    if (SND_fn_ulSeekFileSnd(file, offset, 0) != offset) {
        SHOW_ERROR(E_uwSndErrorReadingFile, "ERROR: Maps file is corrupted.");
        goto failed;
    }
    if (SND_fn_ulReadFileSnd(file, size, header) != size) {
        SHOW_ERROR(E_uwSndErrorReadingFile, "ERROR: Maps file is corrupted.");
        goto failed;
    }
#define RELOCATE(list, base)                                                                       \
    if ((list).count > 0) {                                                                        \
        *(unsigned long *)&(list).items += (unsigned long)(base);                                  \
    } else {                                                                                       \
        (list).items = 0;                                                                          \
    }
    RELOCATE(header->events, header);
    RELOCATE(header->resources, header);
    RELOCATE(header->sub_maps, header);
    {
        SubMap *base = header->sub_maps.items;
        SubMap *sub_map = base;

        for (i = 0; i < header->sub_maps.count; i++, sub_map++) {
            if (sub_map->block_count > 0) {
                *(unsigned long *)&sub_map->blocks += (unsigned long)base;
            } else {
                sub_map->blocks = 0;
            }
            if (sub_map->resource_count > 0) {
                *(unsigned long *)&sub_map->resources += (unsigned long)base;
            } else {
                sub_map->resources = 0;
            }
        }
    }
    {
        long count = header->resources.count;
        ResourceDisk *disk;
        tdstBlockResourceMem *resource;

        if (count) {
            resources = (tdstBlockResourceMem *)SND_fn_pvMallocSnd(count * sizeof(*resources));
            if (!resources) {
                SHOW_ERROR(E_uwSndMemoryAllocError,
                           "ERROR: Cannot load map information, memory allocation failed.");
                goto failed;
            }
        } else {
            resources = 0;
        }
        disk = header->resources.items;
        resource = resources;
        for (i = 0; i < header->resources.count; resource++, i++, disk++) {
            resource->bIsLoaded = 0;
            resource->Id = disk->block.Id;
        }
        list->items = resources;
        list->count = count;
    }
    data = header->data_size ? (unsigned char *)header + header->data_offset : 0;
    {
        SoundEvent *event = header->events.items;

        for (i = 0; i < header->events.count; i++, event++) {
            InitEvent(event, data);
        }
    }
    {
        ResourceDisk *disk = header->resources.items;

        for (i = 0; i < header->resources.count; i++, disk++) {
            if (HasDataInMap(disk)) {
                tdstBlockResourceMem *resource = &list->items[i];

                if (!LoadResourceNow(&disk->block, resource, 0, data)) {
                    sprintf(message, "ERROR: Resource %d from the group %d cannot be loaded.",
                            disk->block.Id & 0xffff, disk->block.Id >> 16);
                    SHOW_ERROR(E_uwSndGenericWarning, message);
                    goto failed;
                }
            }
        }
    }
    SND_fn_vCloseFileSnd(file);
    if (localised) {
        map->localised.id = descriptor->id;
    } else {
        map->common.id = descriptor->id;
    }
    return 1;

failed:
    if (*header_link && !memory) {
        SND_fn_vFreeSnd(*header_link);
        *header_link = 0;
    }
    if (resources) {
        SND_fn_vFreeSnd(resources);
    }
    if (file != SND_FILE_INVALID) {
        SND_fn_vCloseFileSnd(file);
    }
    return 0;
}

// ReadMapFromFile: loads a part of a map into memory of its own
int ReadMapFromFile(MapDescriptor *descriptor, int localised)
{
    return ReadMap(descriptor, localised, 0, 0);
}

// FreeMap: unloads the common or the localised part of a map
int FreeMap(MapDescriptor *descriptor, int localised, int keep_memory)
{
    SoundMap *map;
    MapHeader **header_link;
    MapHeader *header;
    ResourceList *list;
    ResourceDisk *disk;
    long id;
    long loaded;
    long fixed;
    int is_fixed_loaded;
    long i;

    if (!descriptor) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot find map in project.");
        return 0;
    }
    map = descriptor->is_fixed ? &GFixedMap : &GCurrentMap;
    if (localised) {
        id = map->localised.id;
        list = &map->localised.resources;
        fixed = GFixedMap.localised.id;
        header_link = &map->localised.header;
        is_fixed_loaded = fixed != NO_MAP;
        loaded = map->localised.id;
    } else {
        id = map->common.id;
        list = &map->common.resources;
        fixed = GFixedMap.common.id;
        header_link = &map->common.header;
        is_fixed_loaded = fixed != NO_MAP;
        loaded = map->common.id;
    }
    if (id == fixed) {
        if (is_fixed_loaded && loaded != NO_MAP && loaded != fixed) {
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload MapFix because another Map is loaded.");
            return 0;
        }
    } else {
        if (id == NO_MAP) {
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload Map, map Id specified is invalid.");
            return 0;
        }
        if (id != loaded) {
            if (loaded != NO_MAP) {
                SHOW_ERROR(E_uwSndGenericWarning,
                           "ERROR: Can't unload Map, another map is loaded.");
                return 0;
            }
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload Map, there's no map currently loaded.");
            return 0;
        }
    }
    header = *header_link;
    disk = header->resources.items;
    for (i = 0; i < header->resources.count; i++, disk++) {
        if (HasDataInMap(disk)) {
            tdstBlockResourceMem *resource = &list->items[i];

            if (IsResourceLoaded(resource)) {
                SND_fn_vStopBeforeUnLoadResSnd(resource);
            }
        }
    }
    for (i = 0; i < header->resources.count; i++) {
        tdstBlockResourceMem *resource = &list->items[i];

        if (IsResourceLoaded(resource)) {
            SND_fn_vUnLoadResBinarySnd(resource);
        }
    }
    {
        SoundEvent *event = header->events.items;

        for (i = 0; i < header->events.count; i++, event++) {
            event->loaded = 0;
        }
    }
    if (!keep_memory && *header_link) {
        SND_fn_vFreeSnd(*header_link);
        *header_link = 0;
    }
    if (list->items) {
        SND_fn_vFreeSnd(list->items);
        list->items = 0;
        list->count = 0;
    }
    if (keep_memory) {
        header->resources.items = 0;
        header->resources.count = 0;
        header->events.items = 0;
        header->events.count = 0;
        header->sub_maps.items = 0;
        header->sub_maps.count = 0;
        header->data_offset = 0;
        header->data_size = 0;
    }
    if (localised) {
        map->localised.id = NO_MAP;
    } else {
        map->common.id = NO_MAP;
    }
    return 1;
}

// FreeMapMemory: unloads a part of a map with its memory
int FreeMapMemory(MapDescriptor *descriptor, int localised)
{
    return FreeMap(descriptor, localised, 0);
}

// FindMapEvent: an event of a loaded map by its identifier
SoundEvent *FindMapEvent(unsigned long id, int is_fixed, int localised)
{
    SoundMap *map = is_fixed ? &GFixedMap : &GCurrentMap;
    MapHeader *header = localised ? map->localised.header : map->common.header;

    if (header) {
        EventList *list = &header->events;

        if (list) {
            SoundEvent *event = list->items;

            for (long i = 0; i < list->count; i++, event++) {
                if (event->id == id) {
                    return event;
                }
            }
        }
    }
    return 0;
}

// EndMapDirectory: forgets the maps of the file for good
void EndMapDirectory(int localised)
{
    MapDirectory *directory;
    int *is_loaded;

    if (GMapsReady) {
        if (localised) {
            directory = &GLocalisedMapDirectory;
            is_loaded = &GIsLocalisedMapDirectoryLoaded;
        } else {
            directory = &GMapDirectory;
            is_loaded = &GIsMapDirectoryLoaded;
        }
        *is_loaded = 0;
        directory->version = NO_MAP;
        if (directory->maps.items) {
            SND_fn_vFreeSnd(directory->maps.items);
            directory->maps.items = 0;
            directory->maps.count = 0;
        }
    }
}

// InitMaps: starts without any map
int InitMaps()
{
    ResetMap(&GCurrentMap);
    ResetMap(&GFixedMap);
    GIsMapDirectoryLoaded = 0;
    GMapDirectory.version = NO_MAP;
    GMapDirectory.maps.items = 0;
    GMapDirectory.maps.count = 0;
    GIsLocalisedMapDirectoryLoaded = 0;
    GLocalisedMapDirectory.version = NO_MAP;
    GLocalisedMapDirectory.maps.items = 0;
    GLocalisedMapDirectory.maps.count = 0;
    GMapsReady = 1;
    return 1;
}

// GetMapEventCount: the number of events of the loaded maps
long GetMapEventCount()
{
    long count = 0;

    if (GFixedMap.common.header) {
        count = GFixedMap.common.header->events.count;
    }
    if (GFixedMap.localised.header) {
        count += GFixedMap.localised.header->events.count;
    }
    if (GCurrentMap.common.header) {
        count += GCurrentMap.common.header->events.count;
    }
    if (GCurrentMap.localised.header) {
        count += GCurrentMap.localised.header->events.count;
    }
    return count;
}

#define COPY_EVENT_IDS(part)                                                                       \
    if ((part).header) {                                                                           \
        event = (part).header->events.items;                                                       \
        for (i = 0; i < (part).header->events.count; i++, event++) {                               \
            if (count >= size) {                                                                   \
                goto too_short;                                                                    \
            }                                                                                      \
            *id++ = event->id;                                                                     \
            count++;                                                                               \
        }                                                                                          \
    }

// GetMapEventIds: the identifiers of the events of the loaded maps
int __stdcall GetMapEventIds(unsigned long *ids, unsigned long size)
{
    unsigned long *id = ids;
    unsigned long count = 0;
    SoundEvent *event;
    long i;

    COPY_EVENT_IDS(GFixedMap.common);
    COPY_EVENT_IDS(GFixedMap.localised);
    COPY_EVENT_IDS(GCurrentMap.common);
    COPY_EVENT_IDS(GCurrentMap.localised);
    return 1;

too_short:
    SHOW_ERROR(E_uwSndGenericWarning, "Cannot get whole list of events (array is too short).");
    return 0;
}

// GetMapEvents: the events of a loaded map
SoundEvent *GetMapEvents(int is_fixed, int localised)
{
    SoundMap *map = is_fixed ? &GFixedMap : &GCurrentMap;
    MapHeader *header = localised ? map->localised.header : map->common.header;

    if (header) {
        return header->events.items;
    }
    return 0;
}

// CountMapEvents: the number of events of a loaded map
long CountMapEvents(int is_fixed, int localised)
{
    SoundMap *map = is_fixed ? &GFixedMap : &GCurrentMap;
    MapHeader *header = localised ? map->localised.header : map->common.header;

    if (header) {
        return header->events.count;
    }
    return 0;
}

// UnloadEventNames: removes the names of the events of a map
int UnloadEventNames(const char *map)
{
    char name[0x28];
    char path[PATH_SIZE];
    int removed;

    if (!sound_get_event_name_support()) {
        return 1;
    }
    GetEventNamesFileName(name);
    SND_fn_vResolveFileName(name, path, sizeof(path));
    if (!GEventNames) {
        return 1;
    }
    removed = GEventNames->RemoveMap(map, path);
    if (GEventNames->IsEmpty()) {
        delete GEventNames;
        GEventNames = 0;
    }
    return removed;
}

// UnloadSubMap: unloads the resources of a sub-map and frees its blocks
int UnloadSubMap(long id, int is_fixed, int localised)
{
    int result = 1;
    SoundMap *map;
    MapPart *part;
    BlockList *list;
    Block *block;
    SubMap *sub_map;
    int is_found = 0;
    SubMapResource *entry;
    long i;
    char message[0x80];

    map = is_fixed ? &GFixedMap : &GCurrentMap;
    part = localised ? &map->localised : &map->common;
    if (id == FIXED_SUB_MAP) {
        list = &part->fixed_blocks;
        if (part->is_fixed_sub_map_loaded && part->sub_map != NO_MAP) {
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload SubMapFix because another SubMap is loaded.");
            return 0;
        }
    } else {
        list = &part->blocks;
        if (id == NO_MAP) {
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload SubMap, SubMap Id specified is invalid.");
            return 0;
        }
        if (id != part->sub_map) {
            if (part->sub_map != NO_MAP) {
                SHOW_ERROR(E_uwSndGenericWarning,
                           "ERROR: Can't unload SubMap, another SubMap is loaded.");
                return 0;
            }
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Can't unload SubMap, there's no SubMap currently loaded.");
            return 0;
        }
    }
    if (!part->header) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Invalid Map header.");
        return 0;
    }
    sub_map = part->header->sub_maps.items;
    for (i = 0; i < part->header->sub_maps.count; i++, sub_map++) {
        if (sub_map->id == id) {
            is_found = 1;
            break;
        }
    }
    if (!is_found) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot find SubMap.");
        return 0;
    }
    block = list->items;
    for (i = 0; i < list->count; i++, block++) {
        if (block->data) {
            FreeBlock(block->data, block->kind);
            block->data = 0;
        }
    }
    if (list->items) {
        SND_fn_vFreeSnd(list->items);
    }
    list->items = 0;
    list->count = 0;
    entry = sub_map->resources;
    for (i = 0; i < sub_map->resource_count; i++, entry++) {
        if (entry->resource != NO_RESOURCE) {
            tdstBlockResourceMem *resource = GetResourceMemory(entry->resource);

            if (resource->eType == TYPE_SAMPLE || resource->eType == TYPE_MULTITRACK) {
                if (IsResourceLoaded(resource)) {
                    SND_fn_vUnLoadResBinarySnd(resource);
                } else {
                    sprintf(message,
                            "ERROR: Can't unload resource %d from %d group which is not loaded.",
                            resource->Id & 0xffff, resource->Id >> 16);
                    SHOW_ERROR(E_uwSndGenericWarning, message);
                    result = 0;
                }
            }
        }
    }
    if (id == FIXED_SUB_MAP) {
        part->is_fixed_sub_map_loaded = 0;
    } else {
        part->sub_map = NO_MAP;
    }
    return result;
}

// StopSubMap: stops the sounds that play a resource of a sub-map
void StopSubMap(long id, int is_fixed, int localised)
{
    MapPart *part = is_fixed ? &GFixedMap.common : &GCurrentMap.common;
    SubMap *sub_map;
    int is_found = 0;
    SubMapResource *entry;
    long i;

    if (localised) {
        part++;
    }
    if (!part->header) {
        SHOW_ERROR(E_uwSndGenericWarning,
                   "ERROR: Cannot stop sounds of SubMap, invalid Map header.");
        return;
    }
    sub_map = part->header->sub_maps.items;
    for (i = 0; i < part->header->sub_maps.count; i++, sub_map++) {
        if (sub_map->id == id) {
            is_found = 1;
            break;
        }
    }
    if (!is_found) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot stop sounds of SubMap, SubMap not found.");
        return;
    }
    entry = sub_map->resources;
    for (i = 0; i < sub_map->resource_count; i++, entry++) {
        if (entry->resource != NO_RESOURCE) {
            tdstBlockResourceMem *resource = GetResourceMemory(entry->resource);

            if (IsResourceLoaded(resource)) {
                SND_fn_vStopBeforeUnLoadResSnd(resource);
            }
        }
    }
}

// StopMapPart: stops the sounds that play a resource of a part of a map
void StopMapPart(int is_fixed, int localised)
{
    SoundMap *map = is_fixed ? &GFixedMap : &GCurrentMap;
    MapPart *part = localised ? &map->localised : &map->common;
    ResourceDisk *disk;
    MapHeader *header;
    long i;

    if (part->sub_map != NO_MAP) {
        StopSubMap(part->sub_map, is_fixed, localised);
    }
    if (part->is_fixed_sub_map_loaded) {
        StopSubMap(FIXED_SUB_MAP, is_fixed, localised);
    }
    header = part->header;
    if (header) {
        disk = header->resources.items;
        for (i = 0; i < header->resources.count; i++, disk++) {
            if (HasDataInMap(disk) && part->resources.count > i) {
                tdstBlockResourceMem *resource = &part->resources.items[i];

                if (IsResourceLoaded(resource)) {
                    SND_fn_vStopBeforeUnLoadResSnd(resource);
                }
            }
        }
    }
}

// StopMap: stops the sounds that play a resource of a map
void StopMap(int is_fixed)
{
    StopMapPart(is_fixed, 0);
    if (g_stProjectDesc.bLocalised) {
        StopMapPart(is_fixed, 1);
    }
    SynchronizeSound();
}

// StopMaps: stops the sounds that play a resource of any map
void StopMaps()
{
    StopMap(0);
    StopMap(1);
}

// RemoveSubMap: stops and unloads a sub-map
int RemoveSubMap(long id, int is_fixed)
{
    if (!GMapsReady) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Project has not been initialized yet.");
        return 0;
    }
    StopSubMap(id, is_fixed, 0);
    if (g_stProjectDesc.bLocalised) {
        StopSubMap(id, is_fixed, 1);
    }
    SynchronizeSound();
    if ((!g_stProjectDesc.bLocalised || UnloadSubMap(id, is_fixed, 1)) && UnloadSubMap(id, is_fixed,
                                                            0)) {
        return 1;
    }
    return 0;
}

// RemoveMap: unloads a map by its name
int RemoveMap(const char *name, int keep_memory)
{
    MapDescriptor *descriptor = 0;
    MapDescriptor *localised = 0;
    int is_found = 0;
    int removed = 1;

    if (!GMapsReady) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Project has not been initialized yet.");
        return 0;
    }
    descriptor = FindMap(name, 0);
    if (descriptor && (!g_stProjectDesc.bLocalised || (localised = FindMap(name, 1)) != 0)) {
        is_found = 1;
    }
    if (!is_found) {
        SHOW_ERROR(E_uwSndGenericWarning,
                   "ERROR: Cannot load map, can't find map in Maps BigFile.");
        FreeMapDirectory(0);
        if (g_stProjectDesc.bLocalised) {
            FreeMapDirectory(1);
        }
        return 0;
    }
    if (!descriptor->is_fixed) {
        if (GCurrentMap.common.sub_map != NO_MAP) {
            removed = RemoveSubMap(GCurrentMap.common.sub_map, 0);
        }
    } else {
        if (GFixedMap.common.sub_map != NO_MAP) {
            removed = RemoveSubMap(GFixedMap.common.sub_map, 1);
        }
    }
    removed = removed && RemoveSubMap(FIXED_SUB_MAP, descriptor->is_fixed) && FreeMap(descriptor, 0,
                                                            keep_memory);
    if (g_stProjectDesc.bLocalised) {
        removed = removed && FreeMap(localised, 1, keep_memory);
    }
    return removed;
}

// RemoveMapWithMemory: unloads a map and frees its memory
int RemoveMapWithMemory(const char *name)
{
    return RemoveMap(name, 0);
}

// UnloadCurrentMap: unloads the map that is not the fixed one
int UnloadCurrentMap(int keep_memory)
{
    if (GCurrentMap.is_loaded) {
        int removed = RemoveMap(GCurrentMap.name, keep_memory);

        GCurrentMap.is_loaded = 0;
        if (!removed) {
            SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Error while unloading current map.");
            return 0;
        }
    }
    return 1;
}

// EndCurrentMap: unloads the current map with the names of its events
int EndCurrentMap()
{
    if (!UnloadCurrentMap(0)) {
        return 0;
    }
    return UnloadEventNames(GCurrentMap.name);
}

// UnloadFixedMap: unloads the fixed map with the names of its events
int UnloadFixedMap(int keep_memory)
{
    if (GCurrentMap.is_loaded) {
        SHOW_ERROR(E_uwSndGenericWarning,
                   "ERROR: Cannot unload Map Fix, Current Map must be unloaded first.");
        return 0;
    }
    if (GFixedMap.is_loaded) {
        int removed = RemoveMap(GFixedMap.name, keep_memory) && UnloadEventNames(GFixedMap.name);

        GFixedMap.is_loaded = 0;
        if (!removed) {
            SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Error while unloading map fix.");
            return 0;
        }
    }
    return 1;
}

// EndFixedMap: unloads the fixed map and frees its memory
int EndFixedMap()
{
    return UnloadFixedMap(0);
}

// LoadMaps: loads a map with its fixed sub-map
int LoadMaps(const char *name, void *memory, long size, void *localised_memory, long localised_size)
{
    MapDescriptor *descriptor = 0;
    MapDescriptor *localised = 0;

    if (!GMapsReady) {
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Project has not been initialized yet.");
        return 0;
    }
    if (SND_fn_lStriCmp(name, "Fix") != 0 && GCurrentMap.is_loaded) {
        StopMap(0);
    }
    do {
        descriptor = FindMap(name, 0);
        if (!descriptor) {
            SHOW_ERROR(E_uwSndGenericWarning,
                       "ERROR: Cannot load map, can't find map in Maps BigFile.");
            break;
        }
        if (g_stProjectDesc.bLocalised) {
            localised = FindMap(name, 1);
            if (!localised) {
                SHOW_ERROR(E_uwSndGenericWarning,
                           "ERROR: Cannot load map, can't find map in localised Maps BigFile.");
                break;
            }
        }
        if (descriptor->is_fixed) {
            if (GFixedMap.is_loaded) {
                return 1;
            }
            if (GCurrentMap.is_loaded) {
                SHOW_ERROR(E_uwSndGenericWarning,
                           "ERROR: Cannot load Map Fix, another Map is already loaded.");
                return 0;
            }
        } else if (GCurrentMap.is_loaded) {
            if (SND_fn_lStriCmp(GCurrentMap.name, descriptor->name) == 0) {
                return 1;
            }
            if (!EndCurrentMap()) {
                SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot unload current Map.");
                break;
            }
        }
        if (!ReadMap(descriptor, 0, memory, size)) {
            break;
        }
        if (g_stProjectDesc.bLocalised && !ReadMap(localised, 1, localised_memory,
                                                   localised_size)) {
            FreeMap(descriptor, 0, 0);
            break;
        }
        if (!AddSubMap(FIXED_SUB_MAP, descriptor->is_fixed)) {
            FreeMap(descriptor, 0, 0);
            if (g_stProjectDesc.bLocalised) {
                FreeMap(localised, 1, 0);
            }
            break;
        }
        if (descriptor->is_fixed) {
            GFixedMap.is_loaded = 1;
            SND_fn_vStrncpy(GFixedMap.name, descriptor->name, sizeof(descriptor->name));
        } else {
            GCurrentMap.is_loaded = 1;
            SND_fn_vStrncpy(GCurrentMap.name, descriptor->name, sizeof(descriptor->name));
        }
        if (!LoadEventNames(name)) {
            break;
        }
        ResolveNamedResources();
        return 1;
    } while (0);
    FreeMapDirectory(0);
    if (g_stProjectDesc.bLocalised) {
        FreeMapDirectory(1);
    }
    return 0;
}

// EndMaps: unloads the maps and the names of the events
int EndMaps()
{
    int unloaded;

    if (!GMapsReady) {
        SHOW_ERROR(E_uwSndGenericWarning,
                   "ERROR: Cannot unload project, project has not been initialized yet.");
        return 0;
    }
    unloaded = EndCurrentMap() && UnloadFixedMap(0);
    EndMapDirectory(0);
    EndMapDirectory(1);
    if (GEventNames) {
        GEventNames->RemoveAll();
        delete GEventNames;
        GEventNames = 0;
    }
    GMapsReady = 0;
    return unloaded;
}

// LoadMap: loads a map by its name
int __stdcall LoadMap(const char *name)
{
    int loaded;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDMAP_C_FILE, 2473);
    loaded = LoadMaps(name, 0, 0, 0, 0);
    SND_fn_vQuitCriticalSectionThreadSnd();
    return loaded;
}

// ChangeSubMap: replaces the loaded sub-map
int __stdcall ChangeSubMap(long id)
{
    long loaded;
    int is_fixed;
    int result = 1;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDMAP_C_FILE, 2510);
    if (GCurrentMap.is_loaded) {
        loaded = GCurrentMap.common.sub_map;
        is_fixed = 0;
    } else if (GFixedMap.is_loaded) {
        loaded = GFixedMap.common.sub_map;
        is_fixed = 1;
    } else {
        SHOW_ERROR(E_uwSndGenericWarning, "No map is currenlty loaded; cannot change SubMap.");
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    if (id == loaded && id != NO_MAP) {
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 1;
    }
    if (loaded != NO_MAP) {
        result = RemoveSubMap(loaded, is_fixed);
    }
    if (result) {
        result = AddSubMap(id, is_fixed);
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return result;
}

// UnloadMap: unloads the current map
int UnloadMap()
{
    int unloaded;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDMAP_C_FILE, 2598);
    if (GCurrentMap.is_loaded) {
        if (!EndCurrentMap()) {
            SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot unload current Map.");
            unloaded = 0;
        } else {
            unloaded = 1;
        }
    } else {
        unloaded = 0;
        SHOW_ERROR(E_uwSndGenericWarning, "ERROR: Cannot unload Map Fix.");
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return unloaded;
}
