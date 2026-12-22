// versus_sbase_object_lookup.h -- finding a script function by name, for units that inline it
#ifndef VERSUS_SBASE_OBJECT_LOOKUP_H
#define VERSUS_SBASE_OBJECT_LOOKUP_H

#include "versus_sbase_actor_layout.h"

// Set while script functions may be looked up. Descriptive name.
extern UBOOL GScriptFunctionLookupEnabled;

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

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
    return Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

inline UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindInStateOrClass(InName, Global));
}

#endif // VERSUS_SBASE_OBJECT_LOOKUP_H
