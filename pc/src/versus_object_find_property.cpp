// versus_object_find_property.cpp -- finds one of a structure's fields by name

#include "versus_core_objects.h"
#include "versus_core_field_iterator.h"

class UProperty : public UField {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->IsA(T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// FindObjectProperty
UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name)
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It)
        if (appStricmp(It->GetName(), Name) == 0)
            return *It;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1fc60(UStruct *Struct, const TCHAR *Name)
{
    Escape(FindObjectProperty(Struct, Name));
}
