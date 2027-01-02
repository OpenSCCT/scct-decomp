// event_name_converter.cpp -- finds the identifier of a sound event by its name

#include "event_name_converter.h"

extern "C" {
#include "sndstr.h"
}

#include <stdio.h>
#include <string.h>

// CEventNameConverter and bGetEventListOffsetAndNbOfEvent are names from an error message. The rest is invented.

// The start of an event table file.
struct EventTableHeader {
    unsigned long size;
    unsigned long map_count;
};

// EventName::EventName: starts without a name
EventName::EventName() : id(-1), checksum(0xffffffff) {}

// EventName::EventName: keeps the identifier and the checksum of a name
EventName::EventName(long id, unsigned long checksum) : id(id), checksum(checksum) {}

// EventName::EventName: copies a name
EventName::EventName(const EventName &other) : id(other.id), checksum(other.checksum) {}

// EventName::~EventName: does nothing
EventName::~EventName() {}

// EventName::operator=: copies a name
EventName &EventName::operator=(const EventName &other)
{
    id = other.id;
    checksum = other.checksum;
    return *this;
}

// EventName::operator<: orders names by their checksum
int EventName::operator<(const EventName &other) const
{
    return checksum < other.checksum;
}

// EventName::operator!=: whether two names differ
bool EventName::operator!=(const EventName &other) const
{
    return !(*this == other);
}

// EventName::operator==: whether two names are the same
int EventName::operator==(const EventName &other) const
{
    return checksum == other.checksum;
}

// EventName::GetId: the identifier of the event
long EventName::GetId() const
{
    return id;
}

// EventName::SetChecksum: replaces the checksum of the name
void EventName::SetChecksum(unsigned long value)
{
    checksum = value;
}

template struct EventNameNode<EventName>;
template class EventNameTree<EventName>;

// CEventNameConverter::operator new: takes the memory of the converter from the sound library
void *CEventNameConverter::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// CEventNameConverter::operator delete: gives the memory of the converter back
void CEventNameConverter::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// CEventNameConverter::bOpenEventTable: opens the file with the names of the events
int CEventNameConverter::bOpenEventTable(const char *file_name, SndFile *file)
{
    char message[0x400];

    *file = SND_FILE_INVALID;
    *file = SND_fn_hOpenFileReadSnd(file_name);
    if (*file == SND_FILE_INVALID) {
        sprintf(message, "Event table file name is invalid ! Cannot find the following file : %s",
                file_name);
        SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
        return 0;
    }
    return 1;
}

// CEventNameConverter::bGetEventListOffsetAndNbOfEvent: reads the names of the events of one map
int CEventNameConverter::bGetEventListOffsetAndNbOfEvent(SndFile file, const char *map,
                                                         unsigned long *count,
                                                         unsigned long **list)
{
    unsigned long offset = 0;
    int is_found = 0;
    EventTableHeader *header;
    unsigned char *data;
    unsigned long size;
    unsigned long map_count;
    unsigned long i;
    char name[0x24];
    char message[0x400];

    if (SND_fn_ulSeekFileSnd(file, 0, 0) != 0) {
        return 0;
    }
    header = (EventTableHeader *)SND_fn_pvMallocSnd(sizeof(*header));
    if (!header) {
        return 0;
    }
    if (!SND_fn_ulReadFileSnd(file, sizeof(*header), header)) {
        SND_fn_vFreeSnd(header);
        return 0;
    }
    size = header->size;
    map_count = header->map_count;
    header = (EventTableHeader *)SND_fn_pvReAllocSnd(header, size);
    if (!header) {
        return 0;
    }
    if (SND_fn_ulSeekFileSnd(file, 0, 0) != 0) {
        SND_fn_vFreeSnd(header);
        return 0;
    }
    if (SND_fn_ulReadFileSnd(file, size, header) != size) {
        SND_fn_vFreeSnd(header);
        return 0;
    }
    data = (unsigned char *)(header + 1);
    for (i = 0; i < map_count; i++) {
        unsigned short length = *(unsigned short *)data;

        data += sizeof(length);
        memcpy(name, data, length);
        data += length;
        name[length] = 0;
        if (SND_fn_lStriCmp(map, name) == 0) {
            offset = *(unsigned long *)data;
            *count = ((unsigned long *)data)[1];
            is_found = 1;
            break;
        }
        data += 2 * sizeof(unsigned long);
    }
    SND_fn_vFreeSnd(header);
    if (!is_found) {
        sprintf(message, "CEventNameConverter::bGetEventListOffsetAndNbOfEvent> Map %s not found.",
                map);
        return 0;
    }
    if (SND_fn_ulSeekFileSnd(file, offset, 0) != offset) {
        return 0;
    }
    size = *count * 2 * sizeof(unsigned long);
    if (size == 0) {
        *list = 0;
        return 1;
    }
    *list = (unsigned long *)SND_fn_pvMallocSnd(size);
    if (!*list) {
        SND_fn_vFreeSnd(*list);
        return 0;
    }
    if (SND_fn_ulReadFileSnd(file, size, *list) != size) {
        SND_fn_vFreeSnd(*list);
        return 0;
    }
    return 1;
}

// CEventNameConverter::CEventNameConverter: starts without any name
CEventNameConverter::CEventNameConverter()
{
}

// CEventNameConverter::RemoveAll: removes the names of every map
int CEventNameConverter::RemoveAll()
{
    names.Clear();
    return 1;
}

// CEventNameConverter::~CEventNameConverter: frees the names
CEventNameConverter::~CEventNameConverter()
{
    names.Clear();
}

// CEventNameConverter::AddMap: adds the names of the events of a map
int CEventNameConverter::AddMap(const char *map, const char *file_name)
{
    SndFile file = SND_FILE_INVALID;
    unsigned long count = 0;
    unsigned long *list = 0;
    unsigned long *data;

    if (!bOpenEventTable(file_name, &file)) {
        return 0;
    }
    if (!bGetEventListOffsetAndNbOfEvent(file, map, &count, &list)) {
        SND_fn_vCloseFileSnd(file);
        return 0;
    }
    data = list;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long checksum = *data++;
        long id = *data++;

        names.Insert(EventName(id, checksum));
    }
    if (list) {
        SND_fn_vFreeSnd(list);
    }
    SND_fn_vCloseFileSnd(file);
    return 1;
}

// CEventNameConverter::RemoveMap: removes the names of the events of a map
int CEventNameConverter::RemoveMap(const char *map, const char *file_name)
{
    SndFile file = SND_FILE_INVALID;
    unsigned long count = 0;
    unsigned long *list = 0;
    unsigned long *data;
    char message[0x200];

    if (!bOpenEventTable(file_name, &file)) {
        sprintf(message, "ERROR: %s is missing. We need it to work correctly", file_name);
        SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
        return 0;
    }
    if (!bGetEventListOffsetAndNbOfEvent(file, map, &count, &list)) {
        SND_fn_vCloseFileSnd(file);
        return 0;
    }
    data = list;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long checksum = *data++;
        long id = *data++;

        names.Remove(EventName(id, checksum));
    }
    if (list) {
        SND_fn_vFreeSnd(list);
    }
    SND_fn_vCloseFileSnd(file);
    return 1;
}
