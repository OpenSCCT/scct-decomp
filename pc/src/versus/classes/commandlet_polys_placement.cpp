// commandlet_polys_placement.cpp -- placement construction of commandlets and polygon lists
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../level/poly.h"
#include "../core/memory_allocator.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

enum EInternal { EC_Internal };

inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

class UCommandlet : public UObject
{
public:
    UCommandlet();
    virtual ~UCommandlet();
    virtual INT Main(const TCHAR *Parms);
    static void InternalConstructor(void *Storage);

    FStringNoInit HelpCmd;
    FStringNoInit HelpOneLiner;
    FStringNoInit HelpUsage;
    FStringNoInit HelpWebLink;
    FStringNoInit HelpParm[16];
    FStringNoInit HelpDesc[16];
    DWORD Flags;
};

UCommandlet::UCommandlet() {}

void UCommandlet::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UCommandlet;
}

class UServerCommandlet : public UCommandlet
{
public:
    virtual ~UServerCommandlet();
    virtual INT Main(const TCHAR *Parms);
    static void InternalConstructor(void *Storage);
};

void UServerCommandlet::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UServerCommandlet;
}

template <class T> class TTransArray : public TArray<T>
{
public:
    UObject *Owner;
    TTransArray(UObject *InOwner, INT Num = 0) : TArray<T>(Num), Owner(InOwner) {}
};

class UPolys : public UObject
{
public:
    UPolys() : Element(this) {}
    virtual ~UPolys();
    static void InternalConstructor(void *Storage);
    TTransArray<FPoly> Element;
};

void UPolys::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UPolys;
}

UPolys::~UPolys()
{
    ConditionalDestroy();
}
