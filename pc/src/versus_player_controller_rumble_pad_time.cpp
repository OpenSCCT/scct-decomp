// versus_player_controller_rumble_pad_time.cpp -- SBase.SPlayerController RumblePadTime native
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef float FLOAT;
typedef unsigned short TCHAR;

class UClass;
struct FFrame;

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, INT Event) = 0;
};

// UObject as far as this native reads it: 27 unnamed virtual slots and the class pointer.
class UObject {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void IsPendingKill();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void CallFunction();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void NetDirty();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();

    BYTE unk_4[0x20];
    UClass *Class;

    DWORD IsA(UClass *SomeBase) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline DWORD UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

class UViewport : public UObject {
public:
    virtual void VirtualSlot27(INT A0, FLOAT A1); // vtable offset +0x6c
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SPlayerController as far as this native reads it.
class ASPlayerController : public UObject {
public:
    void execRumblePadTime(FFrame &Stack, void *const Result);

    BYTE unk_28[0x47c];
    UObject *Player;
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASPlayerController::execRumblePadTime
// guess: the parameter is a float; the image shows only a zeroed four-byte value.
void ASPlayerController::execRumblePadTime(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Time);
    P_FINISH;
    if (Player && Player->IsA(UViewport::StaticClass()))
        ((UViewport *)Player)->VirtualSlot27(-1, Time);
}
