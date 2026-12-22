// versus_sound_destroy.h -- the classes USound::Destroy and its link context share
//
// The source file of the sounds is compiled without optimisation. Its frames keep the locals of
// every inline function they call, inlined or not, so the inline bodies below matter.
#ifndef VERSUS_SOUND_DESTROY_H
#define VERSUS_SOUND_DESTROY_H

typedef unsigned short TCHAR;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef int INT;
typedef float FLOAT;

class FArray {
public:
    void Empty(INT ElementSize, INT Slack);
    __forceinline INT Num() const { return ArrayNum; }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

class UObject;
class UClass;

// The array of object pointers whose element access every array of objects shares.
class FObjectArray : public FArray {
public:
    UObject *&operator()(INT i);
};

template <class T> class TArray : public FObjectArray {
public:
    T &operator()(INT i) { return (T &)FObjectArray::operator()(i); }

    // FAKEMATCH: the original names no UnusedA and UnusedB. The frame of USound::Destroy holds two
    // slots for them that nothing reads or writes, from an inline step that is not known. The
    // indexing without effect stands for the destructor call a pointer does not need.
    void Empty(INT Slack = 0)
    {
        if (1)
            for (INT i = 0; i < ArrayNum; i++) {
                INT UnusedA;
                INT UnusedB;
                FObjectArray::operator()(i);
            }
        FArray::Empty(sizeof(T), Slack);
    }
};

// TArray<FLOAT>::Empty, 0x1ef90
// FAKEMATCH: the original is the plain template. Retail links the copy another, optimised source
// file made of it. A specialisation ahead of the unoptimised code stands in for that copy.
template <> inline void TArray<FLOAT>::Empty(INT Slack)
{
    INT UnusedA;
    INT UnusedB;
    for (INT i = 0; i < ArrayNum; i++)
        ;
    FArray::Empty(sizeof(FLOAT), Slack);
}

class UObject {
public:
    virtual void Destroy();
    UBOOL IsA(UClass *Base) const;
    const TCHAR *GetName();

    DWORD   unk_04[8];
    UClass *Class; // 0x24
};

class UClass : public UObject {
public:
    UClass *SuperField; // 0x28
};

// UObject::IsA, 0x4bc0
inline UBOOL UObject::IsA(UClass *Base) const
{
    if (!Base)
        return 1;
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == Base)
            return 1;
    return 0;
}

class USound : public UObject {
public:
    virtual void Destroy();
    static UClass *StaticClass();

    DWORD            unk_28[14];
    DWORD            Flags;           // 0x60
    DWORD            unk_64[2];
    TArray<USound *> SubSounds;       // 0x6c
    TArray<FLOAT>    SubSoundWeights; // 0x78
};

FObjectArray *GetObjectArray();
extern FObjectArray GObjObjects;

// Takes the class name, the number of objects and the last index. Empty in this build.
void LogVisits(const TCHAR *Name, INT Num, INT Index);

// A place in the array of all objects.
class FObjectIteratorBase {
public:
    void Init(FObjectArray *InObjects, INT InIndex);
    operator UBOOL();

    FObjectArray *Objects;
    INT           Index;
};

// Visits every live object of a class.
template <class T> class TObjectIterator : public FObjectIteratorBase {
public:
    TObjectIterator()
    {
        FObjectArray *AllObjects = GetObjectArray();
        Init(AllObjects, -1);
        ++*this;
    }
    ~TObjectIterator() { ReportVisits(); }
    void ReportVisits() { LogVisits(T::StaticClass()->GetName(), Objects->Num(), Index); }
    // FAKEMATCH: the original names no Unused. The frames of this function, 0xe5a40, and of its
    // callers hold a slot for it that nothing reads or writes.
    TObjectIterator &operator++()
    {
        UBOOL    bSkip;
        UObject *Unused;
        do {
            Index++;
            bSkip = Index < Objects->Num() &&
                    (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass()));
        } while (bSkip);
        return *this;
    }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }
};

class UAudioSubsystem {
public:
#define SLOT(n) virtual void VirtualSlot##n();
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26)
#undef SLOT
    virtual void UnregisterSound(USound *Sound); // slot 27
};
extern UAudioSubsystem *GAudio;

void RemoveListedSound(USound *Sound);

#endif // VERSUS_SOUND_DESTROY_H
