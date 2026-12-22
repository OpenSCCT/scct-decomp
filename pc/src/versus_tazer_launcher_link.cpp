// versus_tazer_launcher_link.cpp -- what the tazer launcher's shot calls, linked in as context
//
// Never a unit of its own: the shot takes the register conventions the link gives it from these
// bodies. They follow the units recorded at the offsets given.
#include "versus_tazer_launcher_layout.h"

// FVector::SafeNormal, 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    if (Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

// UObject::FindFunctionChecked, 0x16830
UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindInStateOrClass(InName, Global));
}

struct ASGadTazerLauncher_eventDamagePawn_Parms {
    APawn  *Touched;
    APawn  *PawnDef;
    FVector HitLocation;
    FVector StartTrace;
    INT     PillTag;
};

// ASGadTazerLauncher::eventDamagePawn, 0x1a2df0
__declspec(noinline) void ASGadTazerLauncher::eventDamagePawn(APawn *Touched, APawn *PawnDef,
                                                              FVector HitLocation,
                                                              FVector StartTrace, INT PillTag)
{
    ASGadTazerLauncher_eventDamagePawn_Parms Parms;
    Parms.Touched = Touched;
    Parms.PawnDef = PawnDef;
    Parms.HitLocation = HitLocation;
    Parms.StartTrace = StartTrace;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_DamagePawn, 0), &Parms, 0);
}

// FindFieldInHash, 0x158d0
UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.Index];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UState *Super = Struct->SuperField;
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &Struct->FieldHash;
    }
}

// Other callers of the lookup, as in retail.
void Driver_FunctionLookup(UObject **Objects, UFunction **Functions, FName *Names)
{
    Functions[0] = Objects[0]->FindFunctionChecked(Names[0], 0);
    Functions[1] = Objects[1]->FindFunctionChecked(Names[1], 0);
    Functions[2] = Objects[2]->FindFunctionChecked(Names[2], 1);
}

FCheckResult *TraceLine(ULevel *Level, FVector End, const FVector *Start, const FVector *Extent,
                        DWORD TraceFlags, AActor *SourceActor);

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200. This body only shows that End is
// copied, that Start and Extent are passed on and that Hit is filled in, none of them kept.
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    FCheckResult *Test = TraceLine(this, End, &Start, &Extent, TraceFlags, SourceActor);
    if (Test) {
        Hit = *Test;
    } else {
        Hit.Time = 1.f;
        Hit.Actor = 0;
    }
    return Test == 0;
}
