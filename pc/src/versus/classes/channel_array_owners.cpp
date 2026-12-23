// channel_array_owners.cpp -- destructors of three objects that own arrays
//
// The arrays are ordinary TArray members. The link gives their destructors a convention of its
// own, with the array on the stack, in the destructors and in their exception clean-up alike.
// UActorChannel is a script class. The other two are not identified and are named after the
// address of the destructor. An element type is named after its size.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// The base of UActorChannel. Its destructor is at 0xe1de0.
class UChannel : public UObject {
public:
    virtual ~UChannel();
    BYTE unk_28[0x80 - 0x28];
};

class UActorChannel : public UChannel {
public:
    virtual ~UActorChannel();
    TArray<FName> unk_80;
    TArray<BYTE> unk_8c;
    TArray<FElement_c> unk_98;
};

class UnnamedClass_e30b0 : public UObject {
public:
    virtual ~UnnamedClass_e30b0();
    BYTE unk_28[0x4];
    TArray<FElement_4> unk_2c;
};

struct FElement_1c { BYTE unk_0[0x1c]; };

struct FRecord_40 {
    BYTE unk_0[0x34];
    TArray<FElement_8> unk_34;
};

class UnnamedClass_3e450 : public UObject {
public:
    virtual ~UnnamedClass_3e450();
    BYTE unk_28[0x4];
    FRecord_40 unk_2c;
    TArray<FName> unk_6c;
    TArray<FElement_18> unk_78;
    TArray<FElement_1c> unk_84;
    BYTE unk_90[0x4];
    FString unk_94;
};

// UActorChannel::~UActorChannel
UActorChannel::~UActorChannel()
{
    ConditionalDestroy();
}

// UnnamedClass_e30b0::~UnnamedClass_e30b0
UnnamedClass_e30b0::~UnnamedClass_e30b0()
{
    ConditionalDestroy();
}

// UnnamedClass_3e450::~UnnamedClass_3e450
UnnamedClass_3e450::~UnnamedClass_3e450()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_ArrayOwners(UActorChannel *Channel, UnnamedClass_e30b0 *First,
    UnnamedClass_3e450 *Second)
{
    Channel->UActorChannel::~UActorChannel();
    First->UnnamedClass_e30b0::~UnnamedClass_e30b0();
    Second->UnnamedClass_3e450::~UnnamedClass_3e450();
}
