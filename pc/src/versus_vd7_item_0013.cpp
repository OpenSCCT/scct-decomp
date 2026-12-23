// w4_item_0013.cpp -- AActor::execSetVoiceChatVolume (Versus RVA 0x125680)

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef unsigned short TCHAR;

struct FGuid;
struct FFrame;
class UObject;
class UStruct;
class UAudioSubsystem;
class UEngine;
class ULevel;

enum EName {
    NAME_None = 0
};

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

// Core.Object: 0x28 bytes, 22 virtual functions in Versus.
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();

    BYTE unk_4[0x24];
};

// Core.Subsystem: 0x28 bytes, 23 virtual functions in Versus.
class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick();
};

// Engine.AudioSubsystem: slot 59 (0xec) is SetVoiceChatVolume.
class UAudioSubsystem : public USubsystem {
public:
    virtual ~UAudioSubsystem();
    virtual void Init();
    virtual void SetViewport();
    virtual void VirtualSlot25();
    virtual void RegisterSound();
    virtual void UnregisterSound();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void PlayMusic();
    virtual void StopMusic();
    virtual void StopAllMusic();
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
    virtual void NoteDestroy();
    virtual void VirtualSlot49();
    virtual void CleanUp();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual FLOAT GetVoiceChatVolume();
    virtual void SetVoiceChatVolume(FLOAT Volume);
};

class UEngine : public USubsystem {
public:
    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event) = 0;
};

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class AActor : public UObject {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;

    DECLARE_NATIVE(execSetVoiceChatVolume)
};

// AActor::execSetVoiceChatVolume
void AActor::execSetVoiceChatVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Volume);
    P_FINISH;
    if (XLevel->Engine->Audio) {
        XLevel->Engine->Audio->SetVoiceChatVolume(Volume);
    }
}
