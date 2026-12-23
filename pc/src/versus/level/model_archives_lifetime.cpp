// model_archives_lifetime.cpp -- FBspSection::FBspSection, FNamedRecord::FNamedRecord, FNamedRecord::~FNamedRecord
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"

#pragma pack(push, 4)   /* Unreal builds use 4-byte packing (/Zp4) */

inline void *operator new(unsigned int, void *Mem) { return Mem; }

template <class T> TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

struct FBspVertex { BYTE unk_0[0x28]; };   /* its array's destructor is 0xc0e20 */

// 0x10a250: render-resource base constructor (vtable, cache id from a global counter).
extern unsigned __int64 GCacheIdCounter;
class FBspVertexStream
{
public:
    virtual void V00();
    TArray<FBspVertex> Items;  /* +0x04 */
    unsigned __int64 CacheId;        /* +0x10 */
    INT Revision;                    /* +0x18 */
    __declspec(noinline) FBspVertexStream()
    {
        CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
        Revision = 0;
    }
};

class UMaterial
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual UBOOL Test80();                          /* vtable +0x80 */
};

struct FSectionLightData
{
    INT A, B;
    FSectionLightData() : A(0), B(0) {}
    ~FSectionLightData();
};

class __declspec(novtable) FBspSection : public FBspVertexStream
{
public:
    INT                  unk_1c;
    UMaterial  *Object;     /* +0x20 */
    DWORD                Flags;      /* +0x24 */
    INT                  unk_28;
    INT                  unk_2c;
    FSectionLightData   Member;     /* +0x30 */

    FBspSection(UMaterial *InObject, DWORD InFlags, INT In28, INT In2c);
};

/* 0x10a730 */
FBspSection::FBspSection(UMaterial *InObject, DWORD InFlags, INT In28, INT In2c)
    : unk_1c(0), Object(InObject), Flags(InFlags), unk_28(In28), unk_2c(In2c)
{
    if (Object->Test80())
        Flags |= 0x80000;
    else
        Flags &= ~0x80000;
}

/* 0x10a7c0 / 0x10a7e0 */
class FNamedRecord
{
public:
    DWORD   unk_0[5];
    FString S14;
    FString S20;
    FString S2c;
    __declspec(noinline) FNamedRecord() {}
    ~FNamedRecord() {}
};

#pragma pack(pop)

/* Scaffolding for the link, not part of the unit. */
void Escape(void *);
void Driver_10a730(void *Mem, UMaterial *O, DWORD F, INT A, INT B)
{
    new (Mem) FBspSection(O, F, A, B);
}
void Driver_10a7c0(void *Mem) { new (Mem) FNamedRecord; }
void Driver_10a7e0(FNamedRecord *S) { S->~FNamedRecord(); }
