// kept_variables.cpp -- FKeptVariables: the variables of the player that the game keeps from one map to the next
#include "../core/fstring_split_into.h"
#include "../object/field_iterator.h"
#include "../object/property.h"
#include "../game/mission/variable.h"
#include "game_flow_screens.h"
#include "game_info_class.h"

// The name of a property. The original has the body of UObject::GetName in line here.
inline const TCHAR *GetPropertyName(const UProperty *Property)
{
    return *Property->Name;
}

// FKeptVariables::SetSaved: keeps the values of a saved game until the map is there. The name is invented.
INT FKeptVariables::SetSaved(const BYTE *Source, INT Size)
{
    appMemcpy(Saved, Source, Min(Size, (INT)sizeof(Saved)));
    return (DWORD)Min(Size, (INT)sizeof(Saved)) / sizeof(INT);
}

// GetScriptVariable: the value of a whole number that a script object has under a name, or 0. The name is invented.
INT GetScriptVariable(const TCHAR *Name, UObject *Object)
{
    UProperty *Property = FindField<UProperty>(Object->GetClass(), Name);
    return Property ? *(INT *)((BYTE *)Object + Property->Offset) : 0;
}

// SetScriptVariable: sets a whole number that a script object has under a name. The name is invented.
void SetScriptVariable(const TCHAR *Name, UObject *Object, INT Value)
{
    UProperty *Property = FindField<UProperty>(Object->GetClass(), Name);
    if (Property)
        *(INT *)((BYTE *)Object + Property->Offset) = Value;
}

// FKeptVariables::Apply: gives the player the kept values of a group, or of all groups for -1. Returns their count.
// The group is the number behind the first letter of a variable. The name is invented.
INT FKeptVariables::Apply(INT Group)
{
    INT Count = 0;
    FString GroupText = FString::Printf(L"%02i", Group);
    for (INT i = 0; i < Values.Num(); i++) {
        FKeptVariable &Variable = Values(i);
        if (Group == -1 || GroupText == FString(GetPropertyName(Variable.Property)).Mid(1, 2)) {
            Count++;
            SetScriptVariable(GetPropertyName(Variable.Property), Owner, Variable.Value);
        }
    }
    return Count;
}

// FKeptVariables::Fetch: takes the values of a group from the player, or of all groups for -1. Returns their count.
// The name is invented.
INT FKeptVariables::Fetch(INT Group)
{
    INT Count = 0;
    FString GroupText = FString::Printf(L"%02i", Group);
    for (INT i = 0; i < Values.Num(); i++) {
        FKeptVariable &Variable = Values(i);
        if (Group == -1 || GroupText == FString(GetPropertyName(Variable.Property)).Mid(1, 2)) {
            Count++;
            Variable.Value = GetScriptVariable(GetPropertyName(Variable.Property), Owner);
        }
    }
    return Count;
}

// FKeptVariables::Clear: sets the values of a group to 0, or those of all groups for -1. Returns their count. The
// name is invented.
INT FKeptVariables::Clear(INT Group)
{
    INT Count = 0;
    FString GroupText = FString::Printf(L"%02i", Group);
    for (INT i = 0; i < Values.Num(); i++) {
        FKeptVariable &Variable = Values(i);
        if (Group == -1 || GroupText == FString(GetPropertyName(Variable.Property)).Mid(1, 2)) {
            Count++;
            Variable.Value = 0;
        }
    }
    return Count;
}

// CollectKeptVariables: lists the variables of a class whose names start with g and two digits. The name is invented.
INT CollectKeptVariables(UStruct *Class, UObject *Owner, TArray<FKeptVariable> *Values);       // 0x176ea0

// FKeptVariables::SetOwner: takes the object with the variables of the game as the source. Returns how many it has.
// The name is invented.
INT FKeptVariables::SetOwner(AGameInfo *Game)
{
    Owner = Game->GetGameVarObject();
    if (Owner)
        CollectKeptVariables(Owner->GetClass(), Owner, &Values);
    return Values.Num();
}
