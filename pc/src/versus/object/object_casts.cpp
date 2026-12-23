// object_casts.cpp -- checked casts from UObject to a property, package or class type
//
// Each function is one instantiation of the engine's Cast template: it follows the super-class
// chain of the object's class and returns the object, or 0 when it is not of the asked type.
#include "objects.h"

#define DECLARE_CAST_TARGET(Name)                                  \
    class Name : public UObject {                                  \
    public:                                                        \
        static UClass PrivateStaticClass;                          \
        static UClass *StaticClass() { return &PrivateStaticClass; } \
    };

DECLARE_CAST_TARGET(UArrayProperty)
DECLARE_CAST_TARGET(UObjectProperty)
DECLARE_CAST_TARGET(UStructProperty)
DECLARE_CAST_TARGET(UFloatProperty)
DECLARE_CAST_TARGET(UIntProperty)
DECLARE_CAST_TARGET(UBoolProperty)
DECLARE_CAST_TARGET(UNameProperty)

template UArrayProperty *Cast<UArrayProperty>(UObject *Src);
template UObjectProperty *Cast<UObjectProperty>(UObject *Src);
template UStructProperty *Cast<UStructProperty>(UObject *Src);
template UFloatProperty *Cast<UFloatProperty>(UObject *Src);
template UIntProperty *Cast<UIntProperty>(UObject *Src);
template UBoolProperty *Cast<UBoolProperty>(UObject *Src);
template UNameProperty *Cast<UNameProperty>(UObject *Src);
template UPackage *Cast<UPackage>(UObject *Src);
template UClass *Cast<UClass>(UObject *Src);

// UnnamedClass_4bc0: neutral name. Holds a singly linked list whose head is at
// +0x24; each node links to the next at +0x28 (same layout as the node type).
class UnnamedClass_4bc0
{
public:
    char unk_0[0x24];
    UnnamedClass_4bc0* Children; // +0x24
    UnnamedClass_4bc0* Next;     // +0x28

    int Contains(UnnamedClass_4bc0* Other);
};

// RVA 0x4bf0: the compiler's `vector constructor iterator' shape: run a
// thiscall callback over Count elements of Size bytes each.
class UnnamedElement_4bf0
{
public:
    void Construct();
};
typedef void (UnnamedElement_4bf0::*ElementCallback)();

// RVA 0x4c20 (not written): FDist-style |A - B| for two 3-float vectors, with
// A in EAX and B in ECX. That register pair is a link-time-generated custom
// calling convention, which plain cl /c cannot reproduce.

// RVA 0x4bc0: true when Other is null or appears in the list.
int UnnamedClass_4bc0::Contains(UnnamedClass_4bc0* Other)
{
    if (Other)
    {
        for (UnnamedClass_4bc0* Node = Children; ; Node = Node->Next)
        {
            if (!Node)
                return 0;
            if (Node == Other)
                break;
        }
    }
    return 1;
}

void __stdcall VectorIterator_4bf0(void* Ptr, unsigned Size, int Count, ElementCallback Callback)
{
    while (--Count >= 0)
    {
        (((UnnamedElement_4bf0*)Ptr)->*Callback)();
        Ptr = (char*)Ptr + Size;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_Casts(UObject **Objects)
{
#define USE_CAST(T)               \
    Escape(Cast<T>(Objects[0]));  \
    Escape(Cast<T>(Objects[1]));  \
    Escape(Cast<T>(Objects[2]));  \
    Escape(Cast<T>(Objects[3]));
    USE_CAST(UArrayProperty)
    USE_CAST(UObjectProperty)
    USE_CAST(UStructProperty)
    USE_CAST(UFloatProperty)
    USE_CAST(UIntProperty)
    USE_CAST(UBoolProperty)
    USE_CAST(UNameProperty)
    USE_CAST(UPackage)
    USE_CAST(UClass)
}
