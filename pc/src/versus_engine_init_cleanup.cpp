// versus_engine_init_cleanup.cpp -- UEngine::Init with the engine's global operator new
//
// The code is that of versus_engine_start.cpp, which has the function's own record. There the two
// new expressions name the allocation tag, so the exception clean-up frees through a tagged delete
// that the compiler expands. Retail's clean-up calls the global operator delete (0x150880): the new
// expressions are plain ones.
#include "versus_engine_math.h"
#include "versus_script_object_types.h"

struct LARGE_INTEGER {
    DWORD LowPart;
    INT HighPart;
};
extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);
extern "C" __declspec(dllimport) void __cdecl srand(unsigned int Seed);

extern UBOOL GTimestamp;        // non-zero when the performance counter stands in for rdtsc
extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;
// The array of all live objects, with the accessors the iterator uses.
class FObjectArray : public TArray<UObject *> {
public:
    INT Num() const { return ArrayNum; }
    UObject *&operator()(INT Index) { return ((UObject **)Data)[Index]; }
};
extern FObjectArray GObjObjects;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

#pragma warning(disable : 4035)

// The processor clock. The retail function reads the time stamp counter itself.
inline DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *Super = Class; Super; Super = Super->SuperField) {
        if (Super == SomeBase)
            return 1;
    }
    return 0;
}

// The objects that garbage collection keeps.
class FRootArray : public TArray<UObject *> {
public:
    INT Add(INT Count, INT ElementSize);    // the engine's FArray::Add
    INT AddItem(UObject *const &Item)
    {
        INT Index = Add(1, sizeof(UObject *));
        ((UObject **)Data)[Index] = Item;
        return Index;
    }
};
extern FRootArray GObjRoot;

inline void AddToRoot(UObject *Object) { GObjRoot.AddItem(Object); }

// Visits every live object.
class FObjectIterator {
public:
    FObjectIterator() : Objects(&GObjObjects), Index(-1) { ++*this; }
    void operator++()
    {
        while (++Index < Objects->Num() && !(*Objects)(Index))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    UObject *operator*() { return (*Objects)(Index); }
    UObject *operator->() { return (*Objects)(Index); }

protected:
    FObjectArray *Objects;
    INT Index;
};

class UClassObject : public UClass {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
extern UClass *GClassPrimeRoot;
void AssignAllPrimes();

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// An object made in a package: StaticAllocateObject gives the memory.
template<class T> struct TNewObject {
    static void *Allocate(UObject *Outer = GObjTransientPkg, FName Name = NAME_None,
                          DWORD SetFlags = 0)
    {
        return UObject::StaticAllocateObject(T::StaticClass(), Outer, Name, SetFlags, 0, GError,
                                             0, 0);
    }
};
inline void *operator new(unsigned int Size, void *Where) { return Where; }

extern FVector *GMath_UnitX;
extern FVector *GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBoundingBox {
    FVector Min;
    FVector Max;

    FBoundingBox() : Min(*GMath_UnitX), Max(*GMath_Zero) {}
};

struct FSphere : public FVector {
    FLOAT W;

    FSphere() {}
    FSphere(INT) : FVector(0, 0, 0), W(0) {}
};

class UPrimitive : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    __forceinline UPrimitive() : BoundingSphere(0) {}
    virtual ~UPrimitive();

    FBoundingBox Box;              // +0x28
    FSphere BoundingSphere;        // +0x40
};

class UGlobalTempObjects : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGlobalTempObjects();

    BYTE GlobalObjectPtrs[0xc];    // +0x28
};
extern UGlobalTempObjects *GGlobalTempObjects;

// Recorded on its own as a unit whose types clash with the ones here. The constructor's body is
// repeated so that the link gives the call the register convention of the executable.
class FTravelListener {
public:
    FTravelListener(bool bInLetIn);
    virtual ~FTravelListener();

    INT unk_04;
    bool bLetIn;
    struct FRequests {
        void *Data;
        INT ArrayNum;
        INT ArrayMax;

        FRequests() : Data(0), ArrayNum(0), ArrayMax(0) {}
        ~FRequests();
        void Empty()
        {
            ArrayNum = 0;
            if (Data) {
                GMalloc->Free(Data);
                Data = 0;
                ArrayMax = 0;
            }
        }
    } Requests;
};
__declspec(noinline) FTravelListener::FTravelListener(bool bInLetIn)
{
    bLetIn = bInLetIn;
    Requests.Empty();
}

class FURL {
public:
    static void StaticInit();
};

struct FMemStack {
    void Init(INT InDefaultChunkSize)
    {
        DefaultChunkSize = InDefaultChunkSize;
        TopChunk = 0;
        End = 0;
        Top = 0;
    }

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    void *TopChunk;
};

class FEngineStats {
public:
    void Init();
};

class FStatGraph {
public:
    FStatGraph();

    BYTE unk_00[0x60];
};

// Globals of the engine. The names are invented except GEngineStats.
extern FMemStack GEngineMem;
extern FTravelListener *GTravelListener;
extern INT GUnknown_10c8bbf4;
extern FEngineStats GEngineStats;
extern FStatGraph *GStatGraph;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UEngine : public UObject, public FExec {
public:
    virtual void VirtualSlot22();
    virtual void Init();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    UPrimitive *Cylinder;          // +0x2c
};

// UEngine::Init
void UEngine::Init()
{
    GUnknown_10c8bbf4 = 0;
    GTravelListener = new FTravelListener(false);
    FURL::StaticInit();
    GEngineMem.Init(65536);
    GEngineStats.Init();
    srand(appCycles());
    if (!GStatGraph)
        GStatGraph = new FStatGraph;

    Cylinder = new(TNewObject<UPrimitive>::Allocate()) UPrimitive;
    AddToRoot(this);
    GGlobalTempObjects = new(TNewObject<UGlobalTempObjects>::Allocate()) UGlobalTempObjects;

    for (FObjectIterator It; It; ++It) {
        if (!It->Linker && It->IsA(UClassObject::StaticClass()))
            StaticLoadObject(UClassObject::StaticClass(), It->Outer, FName(NAME_None),
                             FName(NAME_None), FName(It->Name), 0, 0x2002, 0);
    }
    GClassPrimeRoot = AActor::StaticClass();
    AssignAllPrimes();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_EngineInit(void *Where)
{
    Escape(new (Where) UEngine);
    Escape(&GMath_UnitX);
}
