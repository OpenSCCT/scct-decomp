// level_base_lifetime.cpp -- ULevelBase::`scalar deleting destructor',
// FURL::~FURL, ULevelBase::~ULevelBase
//
// The destructor's call to Destroy() binds to the vtable slot the retail code reads ([vftable +
// 0x24]); it is written as a qualified call through a dllimport declaration so the verifier binds
// that address by name.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/memory_operators.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

class TArray_FString
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;
    ~TArray_FString();
};

// Member record destroyed by
struct FURL
{
    FString Name;           // 0x00
    FString Text;           // 0x0c
    DWORD Value18;          // 0x18
    FString Extra;          // 0x1c
    TArray_FString List;    // 0x28
    FString Tail;           // 0x34
    ~FURL();
};

// FURL::~FURL:
FURL::~FURL()
{
}

// TArray<DWORD>::~TArray is.
struct FUnidentifiedList
{
    TArray<DWORD> List;
    DWORD Value;
};

struct FUnidentifiedListAndValues
{
    TArray<DWORD> List;
    DWORD Values[3];
};

enum { INDEX_NONE = -1 };

class FNetworkNotify
{
public:
    virtual void InterfaceSlot0();
};

class UNotifiedObject : public UObject, public FNetworkNotify
{
public:
    virtual ~UNotifiedObject();
};

class ULevelBase : public UNotifiedObject
{
public:
    FUnidentifiedList unk_2c;
    FUnidentifiedList unk_3c;
    FUnidentifiedList unk_4c;
    FUnidentifiedList unk_5c;
    FUnidentifiedList unk_6c;
    FUnidentifiedList unk_7c;
    FUnidentifiedList unk_8c;
    FUnidentifiedList unk_9c;
    FUnidentifiedList unk_ac;
    FUnidentifiedList unk_bc;
    FUnidentifiedList unk_cc;
    FUnidentifiedListAndValues unk_dc;
    FURL Record;     // 0xf4
    virtual ~ULevelBase();
};

ULevelBase::~ULevelBase()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_a7df0(ULevelBase* P) { P->ULevelBase::~ULevelBase(); }
void Driver_a7d70(FURL* P) { P->~FURL(); }
