// versus_viewport_classes.h -- a player and the viewport it looks through
//
// Offsets come from the retail code at 0x1064b0 and 0x10ab40-0x10bee0. The members of the player,
// the canvas, the input and the interaction master are the script packages'. Members named
// unk_<offset> are not identified, and names marked invented are ours.
#ifndef VERSUS_VIEWPORT_CLASSES_H
#define VERSUS_VIEWPORT_CLASSES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_name.h"

enum ENoInit { E_NoInit };
enum { INDEX_NONE = -1 };

struct FVector {
    FLOAT X, Y, Z;
};
extern const FVector *GMath_Zero;

double appSeconds();
inline void *operator new(unsigned int, void *Mem) { return Mem; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(ENoInit) {}
    FArray(INT InNum, INT ElementSize, const TCHAR *Tag) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, Tag);
    }
    FArray(INT InMax) : Data(0), ArrayNum(0), ArrayMax(InMax) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(ENoInit) : FArray(E_NoInit) {}
    TArray(INT InMax) : FArray(InMax) {}
    TArray(const TArray &Other);
    ~TArray();
    TArray &operator=(const TArray &Other);
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

// An array whose constructor leaves the memory of the zeroed object alone.
template <class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// The members of the string are recorded units of their own.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(ENoInit) : TArray<TCHAR>(E_NoInit) {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush() {}
};
extern FOutputDevice *GError;
extern FOutputDevice *GLog;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

class UClass;

class FUnknown {
public:
    FUnknown() {}
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

enum EObjectFlags { RF_Destroyed = 0x00800000, RF_DebugDestroy = 0x80000000 };

class UObject : public FUnknown {
public:
    UObject() {}
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(class FArchive &Ar);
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

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
                                   FName GroupName, FName ObjectName, const TCHAR *Filename,
                                   DWORD LoadFlags, class UPackageMap *Sandbox);
    static inline UObject *StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                                 DWORD SetFlags, UObject *Template,
                                                 FOutputDevice *Error, UObject *SubobjectRoot);

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    DWORD GetIndex() const { return Index; }
    UBOOL ConditionalDestroy()
    {
        if (Index != INDEX_NONE && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
            Destroy();
            return 1;
        }
        return 0;
    }

    INT Index;
    BYTE unk_08[0x18 - 0x8];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *);
};

inline UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                               DWORD SetFlags, UObject *Template,
                                               FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}

class UPlayer;
class UViewport;

// Something that receives the player's messages and keys: a console, a menu.
class UInteraction : public UObject {
public:
    virtual void Message(FString Msg, FLOAT MsgLife);       // slot 22

    DWORD bActive : 1;
    DWORD bVisible : 1;
    DWORD bRequiresTick : 1;
    DWORD bNativeEvents : 1;
};

// Shares the players' messages and keys out among the interactions.
class UInteractionMaster : public UObject {
public:
    UInteraction *eventAddInteraction(FName PackageName, FName InteractionName, UPlayer *AttachTo);
    void eventProcess_Message(const FString &Msg, FLOAT MsgLife,
                              TArray<UInteraction *> InteractionArray);
    void MasterProcessMessage(const FString &Msg, FLOAT MsgLife);       // name invented

    class UClient *Client;
    UInteraction *BaseMenu;
    UInteraction *Console;                  // +0x30
    TArray<UInteraction *> GlobalInteractions;
};

class UCanvas : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void Init(UViewport *InViewport);
};

// Turns keys into commands; only the slot the viewport calls is named.
class UInput : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);
};

// The driver's client, which owns the viewports.
class UClient : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;
    BYTE unk_38[0xa4 - 0x38];
    UInteractionMaster *InteractionMaster;  // +0xa4
};

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    UPlayer() {}
    virtual ~UPlayer();
    virtual void ReadInput(FLOAT DeltaSeconds) = 0;
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    class AActor *Actor;                    // +0x30
    UInteraction *Console;
    DWORD unk_38;
    FLOAT WindowsMouseX, WindowsMouseY;
    INT CurrentNetSpeed;
    INT ConfiguredInternetSpeed;
    INT ConfiguredLanSpeed;
    BYTE SelectedCursor;                    // +0x50
    UInteractionMaster *InteractionMaster;
    TArrayNoInit<UInteraction *> LocalInteractions;
    UObject *GUIController;                 // +0x64
};

#pragma pack(push, 4)
class FRenderTarget {
public:
    virtual unsigned __int64 GetCacheId() = 0;
};

// The viewport as something to draw into. Name invented.
class FViewportRenderTarget : public FRenderTarget {
public:
    FViewportRenderTarget(UViewport *InViewport);
    virtual unsigned __int64 GetCacheId();

    UViewport *Viewport;
    unsigned __int64 CacheId;
};

// A 16-byte record of the viewport's array at +0x80; its use is not established.
struct FViewportRecord {
    DWORD unk_0, unk_4, unk_8, unk_c;
};

// Starts with room for four records. Name invented.
class FViewportRecords : public TArray<FViewportRecord> {
public:
    FViewportRecords();                     // 0x10bda0
};

class UViewport : public UPlayer {
public:
    UViewport();
    virtual ~UViewport();
    virtual void Destroy();
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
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
    virtual void UpdateInput(UBOOL bReset, FLOAT DeltaSeconds);

    UCanvas *Canvas;                        // +0x68
    UInput *Input;
    class URenderDevice *RenDev;
    BYTE unk_74;
    BYTE unk_78[0x80 - 0x78];
    FViewportRecords unk_80;
    BYTE unk_8c[0x94 - 0x8c];
    double unk_94;
    INT unk_9c;
    INT SizeX, SizeY;                       // +0xa0
    FLOAT unk_a8, unk_ac;
    BYTE unk_b0[0xb8 - 0xb0];
    INT ColorBytes;                         // +0xb8
    BYTE unk_bc[0xe0 - 0xbc];
    INT unk_e0;
    FViewportRenderTarget RenderTarget;     // +0xe4
    FVector unk_f4;
    FVector unk_100;
    INT unk_10c;
    INT unk_110;
    INT unk_114;
    FLOAT unk_118;
    INT unk_11c;
    FString unk_120;
    BYTE unk_12c[0x130 - 0x12c];
    double unk_130;
    BYTE unk_138[0x168 - 0x138];
    TArray<FName> unk_168;
    BYTE unk_174[0x18c - 0x174];
    INT unk_18c;
};
#pragma pack(pop)

typedef char UPlayer_size[sizeof(UPlayer) == 0x68 ? 1 : -1];
typedef char UViewport_size[sizeof(UViewport) == 0x190 ? 1 : -1];

#endif
