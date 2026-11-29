// versus_pawn_notify_bump.cpp -- APawn::NotifyBump

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned __int64 QWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;

enum EName {
    NAME_None     = 0,
    NAME_PROBEMIN = 300,
    NAME_Bump     = 315,
    NAME_PROBEMAX = 364
};

struct FName {
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    INT GetIndex() const { return Index; }
};

struct FGuid;
class UFunction;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
    INT   LatentAction;
};
#pragma pack(pop)

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;
    BYTE         unk_10[0x18];

    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);

    UBOOL IsProbing(FName ProbeName)
    {
        return (ProbeName.GetIndex() < NAME_PROBEMIN ||
                ProbeName.GetIndex() >= NAME_PROBEMAX ||
                !StateFrame ||
                (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_PROBEMIN))));
    }
};

class AActor : public UObject {
public:
    BYTE    unk_28[0xe0];
    AActor *Owner;

    void eventBump(AActor *Other);
};

class AController : public AActor {
public:
    BITFIELD eventNotifyBump(AActor *Other);
};

class APawn : public AActor {
public:
    BYTE         unk_10c[0x280];
    AController *Controller;

    void NotifyBump(AActor *Other);
};

struct AActor_eventBump_Parms {
    AActor *Other;
};

// AActor::eventBump
inline void AActor::eventBump(AActor *Other)
{
    AActor_eventBump_Parms Parms;
    if (IsProbing(NAME_Bump)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Bump), &Parms);
    }
}

// APawn::NotifyBump
void APawn::NotifyBump(AActor *Other)
{
    if (!Controller || !Controller->eventNotifyBump(Other)) {
        eventBump(Other);
    }
}
