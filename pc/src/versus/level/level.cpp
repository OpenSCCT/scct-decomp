// level.cpp -- ULevel: helpers that sort the actors of a level
// Each tells whether an actor belongs to one class or to a class derived from it. Every class has a
// prime number, and the product of the primes of all its bases.

#include "../build.h"
#include "../../unreal_types.h"

struct UClass
{
    char unk_0[0x10c];
    DWORD Prime;        // 0x10c
    DWORD PrimeProduct; // 0x110
};

struct AActor
{
    char unk_0[0x24];
    UClass *Class; // 0x24
};

extern UClass *GPawnClass;
extern UClass *GPlayerControllerClass;
extern UClass *GGamePlayObjectClass;
extern UClass *GInfoClass;
extern UClass *GAlarmClass;
extern UClass *GProjectileClass;
extern UClass *GMoverClass;
extern UClass *GObjectiveClass;

struct FActorList { AActor **Data; INT Num, Max; INT Add(INT Count, INT Size); };

struct ULevel
{
    char unk_0[0x5c];
    FActorList Lists[8];

    UBOOL IsPawnActor(AActor *Obj);
    UBOOL IsPlayerControllerActor(AActor *Obj);
    UBOOL IsObjectiveActor(AActor *Obj);
    UBOOL IsMoverActor(AActor *Obj);
    UBOOL IsProjectileActor(AActor *Obj);
    UBOOL IsAlarmActor(AActor *Obj);
    UBOOL IsInfoActor(AActor *Obj);
    UBOOL IsGamePlayObjectActor(AActor *Obj);
};

#define DEFINE_CLASS_TEST(Name, Global) \
UBOOL ULevel::Name(AActor *Obj) \
{ \
    if (Global) \
    { \
        if (Obj->Class != Global) \
            return Obj->Class->PrimeProduct % Global->Prime == 0; \
        return 1; \
    } \
    return 0; \
}

DEFINE_CLASS_TEST(IsPawnActor, GPawnClass)
DEFINE_CLASS_TEST(IsPlayerControllerActor, GPlayerControllerClass)
DEFINE_CLASS_TEST(IsObjectiveActor, GObjectiveClass)
DEFINE_CLASS_TEST(IsMoverActor, GMoverClass)
DEFINE_CLASS_TEST(IsProjectileActor, GProjectileClass)
DEFINE_CLASS_TEST(IsAlarmActor, GAlarmClass)
DEFINE_CLASS_TEST(IsInfoActor, GInfoClass)
DEFINE_CLASS_TEST(IsGamePlayObjectActor, GGamePlayObjectClass)

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void AddTo(FActorList &A, AActor *O) { A.Data[A.Add(1, 4)] = O; }
void Driver_f5100(ULevel *L, AActor *O)
{
    Escape(&GPawnClass); Escape(&GPlayerControllerClass); Escape(&GObjectiveClass);
    Escape(&GMoverClass); Escape(&GProjectileClass); Escape(&GAlarmClass);
    Escape(&GInfoClass); Escape(&GGamePlayObjectClass);
    if (L->IsPawnActor(O)) AddTo(L->Lists[0], O);
    else if (L->IsPlayerControllerActor(O)) AddTo(L->Lists[1], O);
    else if (L->IsGamePlayObjectActor(O)) AddTo(L->Lists[2], O);
    else if (L->IsInfoActor(O)) AddTo(L->Lists[3], O);
    else if (L->IsAlarmActor(O)) AddTo(L->Lists[4], O);
    else if (L->IsProjectileActor(O)) AddTo(L->Lists[5], O);
    else if (L->IsMoverActor(O)) AddTo(L->Lists[6], O);
    else if (L->IsObjectiveActor(O)) AddTo(L->Lists[7], O);
}
void Driver_f8cd0(ULevel *L, AActor *O)
{
    Escape(&GPawnClass); Escape(&GPlayerControllerClass); Escape(&GObjectiveClass);
    Escape(&GMoverClass); Escape(&GProjectileClass); Escape(&GAlarmClass);
    Escape(&GInfoClass); Escape(&GGamePlayObjectClass);
    if (L->IsPawnActor(O)) AddTo(L->Lists[0], O);
    else if (L->IsPlayerControllerActor(O)) AddTo(L->Lists[1], O);
    else if (L->IsObjectiveActor(O)) AddTo(L->Lists[7], O);
    else if (L->IsMoverActor(O)) AddTo(L->Lists[6], O);
    else if (L->IsProjectileActor(O)) AddTo(L->Lists[5], O);
    else if (L->IsAlarmActor(O)) AddTo(L->Lists[4], O);
    else if (L->IsInfoActor(O)) AddTo(L->Lists[3], O);
    else if (L->IsGamePlayObjectActor(O)) AddTo(L->Lists[2], O);
}
