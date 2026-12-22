// versus_actor_destroy.cpp -- takes an actor out of the projector lists, the octree and the render data
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void appFree(void *Memory) { GMalloc->Free(Memory); }

class FArray {
public:
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    INT RemoveItem(const T &Item);
};

template<class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

// What a projector draws on the things it touches. Counted by its users.
struct FProjectorRenderInfo {
    void operator delete(void *Memory) { appFree(Memory); }
    void RemoveReference()
    {
        if (--RefCount == 0)
            delete this;
    }

    INT unk_00;
    INT RefCount;
};

struct FStaticProjectorInfo {
    ~FStaticProjectorInfo();
    void operator delete(void *Memory) { appFree(Memory); }

    FProjectorRenderInfo *RenderInfo;
};

class AActor;

class FCollisionOctree {
public:
    void __stdcall RemoveActor(AActor *Actor);
};

class ULevel {
public:
    BYTE unk_00[0x3a48];
    FCollisionOctree *Hash;                                         // +0x3a48
    BYTE unk_3a4c[0x4abc - 0x3a4c];
    TArray<TArray<FStaticProjectorInfo *> *> StaticProjectorLists;  // +0x4abc
    TArray<TArray<FProjectorRenderInfo *> *> ProjectorLists;        // +0x4ac8
};

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void Destroy();
};

class AActor : public UObject {
public:
    virtual void Destroy();

    BYTE unk_04[0x12c - 4];
    void *unk_12c;
    void *unk_130;
    BYTE unk_134[0x16c - 0x134];
    void *unk_16c;
    BYTE unk_170[0x1a4 - 0x170];
    ULevel *XLevel;                                     // +0x1a4
    BYTE unk_1a8[0x1ec - 0x1a8];
    INT CollisionTag;                                   // +0x1ec
    BYTE unk_1f0[0x210 - 0x1f0];
    TArray<FProjectorRenderInfo *> Projectors;          // +0x210
    TArray<FStaticProjectorInfo *> StaticProjectors;    // +0x21c
};

// AActor::Destroy
void AActor::Destroy()
{
    XLevel->ProjectorLists.RemoveItem(&Projectors);
    while (1) {
        INT Num = Projectors.Num();
        if (Num <= 0)
            break;
        Projectors(Num - 1)->RemoveReference();
        Projectors.Remove(Num - 1);
    }

    XLevel->StaticProjectorLists.RemoveItem(&StaticProjectors);
    for (INT i = 0; i < StaticProjectors.Num(); i++) {
        TArray<TArray<FStaticProjectorInfo *> *> &Lists = XLevel->StaticProjectorLists;
        for (INT j = 0; j < Lists.Num(); j++) {
            if (Lists(j) == &StaticProjectors)
                Lists.Remove(j--);
        }
        StaticProjectors(i)->RenderInfo->RemoveReference();
        delete StaticProjectors(i);
    }
    StaticProjectors.Empty();

    if (unk_130) {
        appFree(unk_130);
        unk_130 = 0;
    }
    if (unk_12c) {
        appFree(unk_12c);
        unk_12c = 0;
    }
    if (unk_16c) {
        appFree(unk_16c);
        unk_16c = 0;
    }
    if (CollisionTag > 0 && XLevel && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    UObject::Destroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
enum EInternal { EC_Internal };
inline void *operator new(unsigned int Size, EInternal *Where) { return Where; }
void Driver_ActorDestroy(EInternal *Where, TArray<TArray<FStaticProjectorInfo *> *> *A,
                         TArray<TArray<FProjectorRenderInfo *> *> *B,
                         TArray<FStaticProjectorInfo *> *C, TArray<FProjectorRenderInfo *> *D)
{
    Escape(new (Where) AActor);
}
