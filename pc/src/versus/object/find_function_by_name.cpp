// find_function_by_name.cpp -- the function of a structure that has a given name
#include "../script/core_natives.h"
#include "field_iterator.h"

class UFunction : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL IsA(const UObject *Object, const UStruct *Base)
{
    for (const UField *Type = Object->Class; Type; Type = Type->SuperField)
        if (Type == Base)
            return 1;
    return 0;
}

// The copy at 0x57690.
template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (IsA(Field, T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// FindField: the first field of class T that has the given name.
template <class T> __declspec(noinline) T *FindField(UStruct *Owner, const TCHAR *FieldName)
{
    for (TFieldIterator<T> It(Owner); It; ++It)
        if (appStricmp(*It->Name, FieldName) == 0)
            return *It;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
void Driver_576f0(UStruct *const *Owners, const TCHAR *const *Names)
{
    Escape(FindField<UFunction>(Owners[0], Names[0]));
    Escape(FindField<UFunction>(Owners[1], Names[1]));
}
