// field_unmerged.h -- UField and the script structure classes built on it
#ifndef VERSUS_OBJECT_FIELD_UNMERGED_H
#define VERSUS_OBJECT_FIELD_UNMERGED_H

#include "object_unmerged.h"
#include "field.h"

// Core.Struct: 0x68 bytes, 34 virtual functions
class UStruct : public UField {
public:
    virtual ~UStruct();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();

    BYTE unk_30[0x38];
};

// Core.State: 0x88 bytes, 34 virtual functions
class UState : public UStruct {
public:
    virtual ~UState();

    BYTE unk_68[0x20];
};

#endif // VERSUS_UNREAL_FIELD_H
