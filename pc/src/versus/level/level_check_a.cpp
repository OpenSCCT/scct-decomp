// level_check_a.cpp -- ULevel::IsControllerActor, ULevel::IsPawnActor
//
// Each tests whether an object's referenced record (+0x24) is the global record, or its counter
// (+0x110) is a multiple of the global record's period (+0x10c).

#include "../build.h"
#include "../../unreal_types.h"

struct UClass
{
    char unk_0[0x10c];
    DWORD Period;     // 0x10c
    DWORD Counter;    // 0x110
};

struct AActor
{
    char unk_0[0x24];
    UClass *Record; // 0x24
};

struct ULevel
{
    __declspec(noinline) UBOOL IsControllerActor(AActor *Obj);
    __declspec(noinline) UBOOL IsPawnActor(AActor *Obj);
};

extern UClass *GPlayerControllerClass;
extern UClass *GPawnClass;

UBOOL ULevel::IsControllerActor(AActor *Obj)
{
    if (GPlayerControllerClass)
    {
        if (Obj->Record != GPlayerControllerClass)
            return Obj->Record->Counter % GPlayerControllerClass->Period == 0;
        return 1;
    }
    return 0;
}

UBOOL ULevel::IsPawnActor(AActor *Obj)
{
    if (GPawnClass)
    {
        if (Obj->Record != GPawnClass)
            return Obj->Record->Counter % GPawnClass->Period == 0;
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Use(UBOOL);
void Driver_f8d10(ULevel *C, AActor *O, AActor *P, AActor *Q)
{
    Escape(&GPlayerControllerClass);
    Use(C->IsControllerActor(O)); Use(C->IsControllerActor(P)); Use(C->IsControllerActor(Q));
}
void Driver_f8d50(ULevel *C, AActor *O, AActor *P, AActor *Q)
{
    Escape(&GPawnClass);
    Use(C->IsPawnActor(O)); Use(C->IsPawnActor(P)); Use(C->IsPawnActor(Q));
}
