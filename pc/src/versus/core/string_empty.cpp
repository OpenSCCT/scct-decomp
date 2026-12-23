// string_empty.cpp -- InitArchive, FString::operator+, FString::Empty
//
// FString / FArray helpers from Unreal Engine 2 (Core/UnTemplate.h).

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"

// FString::operator+
FString FString::operator+(const FString& Str) const
{
    return operator+(*Str);
}

// TArray::Empty() with no slack (ArrayMax left untouched).
void FString::Empty()
{
    if (Data)
    {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = 0;
}

// Default initializer for a 0x40-byte record with a vtable.
extern const void* const FArchive_vtable[];

struct FArchiveState {
    const void* const* Methods;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
    INT unk_20;
    INT unk_24;
    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT unk_34;
    INT unk_38;
    INT unk_3c;
};

static __declspec(noinline) void InitArchive(FArchiveState* Obj)
{
    Obj->unk_4 = 0xaf;
    Obj->unk_8 = 2000;
    Obj->unk_c = 0;
    Obj->unk_10 = 0;
    Obj->unk_18 = 0;
    Obj->unk_1c = 0;
    Obj->unk_20 = 1;
    Obj->unk_24 = 1;
    Obj->unk_28 = 1;
    Obj->unk_2c = 0;
    Obj->unk_30 = 0;
    Obj->unk_34 = 3;
    Obj->unk_38 = 0;
    Obj->unk_3c = -1;
    Obj->Methods = FArchive_vtable;
    Obj->unk_14 = 1;
}

void CallInitArchive(FArchiveState* Obj) { InitArchive(Obj); }
