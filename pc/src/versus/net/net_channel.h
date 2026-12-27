#ifndef VERSUS_NET_NET_CHANNEL_H
#define VERSUS_NET_NET_CHANNEL_H

#include "channels.h"

// Network objects used by native property replication.
#if !defined(VERSUS_GAME_PAWN_PAWN_ACTION_EVENTS_H)
#include "../object/object_unmerged.h"
#endif

// Core.PackageMap: 0x70 bytes.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();
    virtual UBOOL CanSerializeObject(UObject *Object);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();

    BYTE unk_28[0x48];
};

#endif
