// versus_object_find_property.cpp -- finds one of a structure's fields by name

#include "versus_core_objects.h"

class UProperty : public UField {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// Walks the fields of one kind through a structure and the structures it extends.
template<class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct) : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return (T *)Field; }
    T *operator->() { return (T *)Field; }

protected:
    // Retail calls this out of line from every loop over a structure's fields.
    __declspec(noinline) void IterateToNext()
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

    UStruct *Struct;
    UField *Field;
};

// FindObjectProperty
UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name)
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It)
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
