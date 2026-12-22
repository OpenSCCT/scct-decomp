// versus_model_empty.cpp -- the function that empties a model
//
// The record types are not identified. Each is named after its size; its members are the ones
// its destructor destroys.
#include "versus_primitive_construction.h"

class FOutputDevice;
extern FOutputDevice *GError;

UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// An array that can be emptied, with or without room for later elements.
template<class T> class TModelArray : public FArray {
public:
    TModelArray() {}
    explicit TModelArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TModelArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    INT RemoveItem(const T &Item);
    void Empty(INT Slack);
    void Empty()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template<class T> TModelArray<T>::~TModelArray()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Remove(0, ArrayNum, sizeof(T));
}

template<class T> INT TModelArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if (((T *)Data)[Index] == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

void EmptyArray(FArray *Array, INT ElementSize, INT Slack);

template<class T> void TModelArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    EmptyArray(this, sizeof(T), Slack);
}

template<class T> class TModelTransArray : public TModelArray<T> {
public:
    UObject *Owner;
    TModelTransArray(UObject *InOwner, INT InNum = 0) : TModelArray<T>(InNum), Owner(InOwner) {}
};

template<class T> class TModelSimpleArray : public FSimpleArray {
public:
    ~TModelSimpleArray();
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
};

// Projected geometry that several surfaces share.
struct FProjectorRenderInfo {
    void RemoveRef()
    {
        RefCount--;
        if (RefCount == 0)
            GMalloc->Free(this);
    }
    INT unk_0;
    INT RefCount;
};

struct FStaticProjectorInfo {
    ~FStaticProjectorInfo();
    void operator delete(void *Object) { GMalloc->Free(Object); }

    FProjectorRenderInfo *RenderInfo;
    TModelArray<FElement_4> unk_4;
    TModelArray<FElement_4> unk_10;
};

typedef TModelArray<FStaticProjectorInfo *> FProjectorList;

class ULevel : public UObject {
public:
    BYTE unk_28[0x4abc - 0x28];
    TModelArray<FProjectorList *> ProjectorLists;
};

// A surface of the model.
struct FModelRecord_5c {
    ~FModelRecord_5c();
    BYTE unk_0[0x40];
    FProjectorList Projectors;
    BYTE unk_4c[0x10];
};

struct FModelRecord_2c {
    ~FModelRecord_2c()
    {
        if (unk_20)
            GMalloc->Free(unk_20);
    }
    BYTE unk_0[0x20];
    void *unk_20;
    BYTE unk_24[0x8];
};

struct FModelRecord_38 {
    ~FModelRecord_38();
    BYTE unk_0[0x4];
    TModelArray<FElement_4> unk_4;
    BYTE unk_10[0x20];
    TModelSimpleArray<BYTE> unk_30;
};

struct FModelRecord_70 {
    ~FModelRecord_70();
    BYTE unk_0[0x4];
    ULevel *Level;
    TModelArray<FElement_4> unk_8;
    TModelArray<FElement_4> unk_14;
    BYTE unk_20[0x50];
};

struct FModelRecord_a4 {
    ~FModelRecord_a4();
    BYTE unk_0[0x4];
    ULevel *Level;
    BYTE unk_8[0x84];
    TModelArray<FElement_4> unk_8c;
    TModelArray<FElement_4> unk_98;
};

// The object that contains this one: the shared UObject has not named it yet.
inline UObject *GetOuter(UObject *Object) { return *(UObject **)&Object->unk_10[8]; }

class UPolys : public UObject {
public:
    UPolys();
    virtual ~UPolys();
    void *operator new(unsigned int, UObject *Outer, FName Name, DWORD Flags)
    {
        return StaticAllocateObject((UClass *)&PrivateStaticClass, Outer, Name, Flags, 0, GError, 0, 0);
    }

    static BYTE PrivateStaticClass[];
    TModelTransArray<FElement_4> Element;
};

class UModel : public UPrimitive {
public:
    UModel();
    virtual ~UModel();
    void EmptyModel(INT EmptySurfInfo, INT EmptyPolys);

    UPolys *Polys;
    TModelTransArray<FModelRecord_5c> unk_54;
    TModelTransArray<FElement_2> unk_64;
    TModelTransArray<FElement_c> unk_74;
    TModelTransArray<FElement_c> unk_84;
    TModelTransArray<FModelRecord_2c> unk_94;
    TModelArray<FElement_18> unk_a4;
    TModelArray<FElement_4> unk_b0;
    TModelArray<FElement_4> unk_bc;
    TModelArray<FElement_4> unk_c8;
    TModelArray<FModelRecord_38> unk_d4;
    TModelArray<FModelRecord_70> unk_e0;
    TModelArray<FModelRecord_a4> unk_ec;
    TModelArray<FElement_4> unk_f8;
    INT unk_104;
    BYTE unk_108[0x8];
    INT unk_110;
    TModelSimpleArray<FElement_10> unk_114;
};

// UModel::EmptyModel
void UModel::EmptyModel(INT EmptySurfInfo, INT EmptyPolys)
{
    ULevel *Level = 0;
    if (unk_e0.Num())
        Level = unk_e0(0).Level;
    if (!Level && unk_ec.Num())
        Level = unk_ec(0).Level;

    for (INT i = 0; i < unk_54.Num(); i++) {
        FModelRecord_5c &Surf = unk_54(i);
        if (Level && Surf.Projectors.Num() > 0)
            Level->ProjectorLists.RemoveItem(&Surf.Projectors);
        while (1) {
            INT Num = Surf.Projectors.Num();
            if (Num <= 0)
                break;
            Surf.Projectors(Num - 1)->RenderInfo->RemoveRef();
            delete Surf.Projectors(Num - 1);
            Surf.Projectors.Remove(Num - 1);
        }
    }
    unk_54.Empty();
    unk_a4.Empty();
    unk_b0.Empty();
    unk_bc.Empty();
    unk_64.Empty();
    unk_c8.Empty();
    unk_ec.Empty();
    unk_f8.Empty();
    unk_e0.Empty();
    unk_d4.Empty();
    if (EmptySurfInfo) {
        unk_74.Empty();
        unk_84.Empty();
        unk_94.Empty(0);
    }
    if (EmptyPolys)
        Polys = new (GetOuter(this), NAME_None, 1) UPolys;
    unk_110 = 4;
    unk_114.Empty();
}

// Scaffolding for the link, not part of the unit: the bodies below only give each call the
// register convention retail has.
FStaticProjectorInfo::~FStaticProjectorInfo() {}
FModelRecord_5c::~FModelRecord_5c() {}
FModelRecord_38::~FModelRecord_38() {}
FModelRecord_70::~FModelRecord_70() {}
FModelRecord_a4::~FModelRecord_a4() {}
UPolys::UPolys() : Element(this) {}

void Driver_ModelEmpty(void *Storage, INT EmptySurfInfo, INT EmptyPolys, INT Slack)
{
    ((UModel *)Storage)->EmptyModel(EmptySurfInfo, EmptyPolys);
    ((UModel *)Storage)->unk_94.TModelArray<FModelRecord_2c>::Empty(Slack);
}
