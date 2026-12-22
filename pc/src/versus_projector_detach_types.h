// versus_projector_detach_types.h -- what a projector reaches when it is taken off a level
//
// Members and offsets come from the Projector, LevelInfo and Actor script classes in the retail
// packages and from the functions that include this header. Classes hold only what those
// functions read.
#ifndef VERSUS_PROJECTOR_DETACH_TYPES_H
#define VERSUS_PROJECTOR_DETACH_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

#define NULL 0

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;
inline void operator delete(void *Memory) { GMalloc->Free(Memory); }

class FArray {
public:
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x119c0

protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    INT RemoveItem(const T &Item);                          // RVA 0x10bd60
};

class AProjector;
class ULevel;

// The part of a projector the renderer keeps, shared by reference count.
class FProjectorRenderInfo {
public:
    void Detach(ULevel *Level, UBOOL Force, UBOOL bDynamicAttach);      // RVA 0xc9830
    void RemoveReference()
    {
        if (--ReferenceCount == 0)
            delete this;
    }

    AProjector *Projector;
    INT ReferenceCount;
    DOUBLE LastRenderTime;
    DOUBLE Expires;
};

// One projector on one primitive.
struct FStaticProjectorInfo {
    ~FStaticProjectorInfo();                                // RVA 0x8ffe0

    FProjectorRenderInfo *RenderInfo;
};

// Only what projectors reach. The names of the projector lists are invented.
class ULevel {
public:
    BYTE unk_0[0x190];
    DOUBLE unk_190;                                         // a clock; zero while the level loads
    BYTE unk_198[0x4a98 - 0x198];
    TArray<FProjectorRenderInfo *> DynamicAttachProjectors;
    TArray<FProjectorRenderInfo *> AttachedProjectors;
    BYTE unk_4ab0[0x4abc - 0x4ab0];
    TArray<TArray<FStaticProjectorInfo *> *> PrimitiveProjectors;
    TArray<TArray<FProjectorRenderInfo *> *> ActorProjectors;
};

class ALevelInfo {
public:
    BYTE unk_0[0x3b0];
    FLOAT TimeSeconds;
};

// The actor's virtual functions; only the one used here is named.
class AActor {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void Detach(UBOOL Force);                       // slot 79

    BYTE unk_4[0x1a0 - 0x4];
    ALevelInfo *Level;
    ULevel *XLevel;
};

class AProjector : public AActor {
public:
    virtual void Detach(UBOOL Force);

    BYTE unk_1a8[0x464 - 0x1a8];
    FProjectorRenderInfo *RenderInfo;
    BYTE unk_468[0x478 - 0x468];
    DWORD bProjectBSP : 1;
    DWORD bProjectTerrain : 1;
    DWORD bProjectStaticMesh : 1;
    DWORD bProjectParticles : 1;
    DWORD bProjectActor : 1;
    DWORD bLevelStatic : 1;
    DWORD bClipBSP : 1;
    DWORD bClipStaticMesh : 1;
    DWORD bProjectOnUnlit : 1;
    DWORD bGradient : 1;
    DWORD bProjectOnBackfaces : 1;
    DWORD bProjectOnAlpha : 1;
    DWORD bProjectOnParallelBSP : 1;
    DWORD bDynamicAttach : 1;
};

#endif
