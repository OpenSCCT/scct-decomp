// new_native.cpp -- script native: new
#include "script_params.h"
#include "../object/class.h"

// UObject::execNew: makes an object
void UObject::execNew(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT_OPTX(UObject, Outer, GetIndex() == -1 ? 0 : this);
    P_GET_STR_OPTX(Name, L"");
    P_GET_INT(Flags);
    P_GET_OBJECT(UClass, Cls);
    if (Flags & ~0x784085)
        Stack.Logf(L"new: Flags %08X not allowed", Flags & ~0x784085);
    if (!Outer)
        Outer = GetTransientPackage();
    *(UObject **)Result = StaticConstructObject(Cls, Outer, Name.Len() ? FName(*Name) : FName(NAME_None),
                                                Flags & 0x784085, 0, &Stack, 0);
}
