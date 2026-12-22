// versus_actor_owned_sound.h -- what AActor::execPlayOwnedSound reads (Versus)
//
// Member names and offsets come from the script class index and the recorded execPlaySound.
#ifndef VERSUS_ACTOR_OWNED_SOUND_H
#define VERSUS_ACTOR_OWNED_SOUND_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

#define RESULT_DECL void *const Result

enum EName {
    NAME_None = 0
};

enum ENetMode {
    NM_Standalone = 0,
    NM_DedicatedServer = 1,
    NM_ListenServer = 2,
    NM_Client = 3
};

enum ESoundSlot {
    SLOT_None = 0,
    SLOT_Misc = 1
};

struct FName {
    INT Index;
    FName() {}
    FName(EName N) : Index(N) {}
    INT GetIndex() const { return Index; }
    UBOOL operator!=(EName N) const { return Index != N; }
};

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

template<class T> struct TArray {
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

struct FGuid;
struct FFrame;
class UClass;
class UStruct;
class UFunction;
class USound;
class USkeletalMeshInstance;
class APawn;
class ALevelInfo;
class AController;
class APlayerController;
class ULevel;
class UEngine;
class UClient;
class UViewport;

class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event) = 0;
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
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

    INT     Index;
    BYTE    unk_08[0x1c];
    UClass *Class;

    INT GetIndex() const { return Index; }
    UClass *GetClass() const { return Class; }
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

#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME_OPTX(Var, Def) FName Var = Def; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UStruct : public UObject {
public:
    UStruct *SuperField;    // 0x28

    UStruct *GetSuperStruct() const { return SuperField; }
};

class UClass : public UStruct {
};

// Object, if it is of class T or of a class made from it.
template<class T> T *Cast(UObject *Object);

class USkeletalMeshInstance : public UObject {
public:
    INT FindAnimIndex(FName SeqName);
};

class AActor : public UObject {
public:
    virtual ~AActor();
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

    BYTE                   unk_28[0xdc];
    AActor                *Owner;                // 0x104
    BYTE                   unk_108[0x8c];
    APawn                 *Instigator;           // 0x194
    BYTE                   unk_198[0x8];
    ALevelInfo            *Level;                // 0x1a0
    ULevel                *XLevel;               // 0x1a4
    BYTE                   unk_1a8[0x2c];
    USkeletalMeshInstance *MeshInstance;         // 0x1d4
    BYTE                   unk_1d8[0x9c];
    FLOAT                  TransientSoundVolume; // 0x274
    FLOAT                  TransientSoundRadius; // 0x278
    BYTE                   unk_27c[0x78];
    DWORD                  unk_2f4_0 : 17;       // 0x2f4
    DWORD                  bIsAPawn : 1;

    void execPlayOwnedSound(FFrame &Stack, RESULT_DECL);
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE         unk_2f8[0x94];
    AController *Controller;     // 0x38c
    BYTE         unk_390[0xb0];
    FLOAT        SoundDampening; // 0x440

    UBOOL IsLocallyControlled(); // name invented
};

class ALevelInfo : public AActor {
public:
    BYTE         unk_2f8[0x1b0];
    BYTE         NetMode;        // 0x4a8
    BYTE         unk_4a9[0x67];
    AController *ControllerList; // 0x510
};

class AController : public AActor {
public:
    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *S, FVector &Parameters,
                                FLOAT Radius, UBOOL Attenuate, INT AnimIndex);
    virtual void VirtualSlot79();
    virtual UBOOL LocalPlayerController(); // name from the sibling engine symbols

    BYTE         unk_2f8[0x4];
    APawn       *Pawn;           // 0x2fc
    BYTE         unk_300[0x10];
    DWORD        bIsPlayer : 1;  // 0x310
    BYTE         unk_314[0x10];
    AController *nextController; // 0x324
};

class APlayerController : public AController {
public:
};

class UViewport : public UObject {
public:
    BYTE               unk_28[0x8];
    APlayerController *Actor; // 0x30
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports; // 0x2c
};

class UEngine : public UObject {
public:
    BYTE     unk_28[0x8];
    UClient *Client; // 0x30
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine; // 0xf0
};

extern FLOAT GAudioDefaultRadius;

#endif
