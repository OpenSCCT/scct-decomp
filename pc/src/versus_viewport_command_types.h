// versus_viewport_command_types.h -- the engine classes the viewport's console commands reach
//
// Class names come from the class registrations and script member names from the script packages.
// Offsets come from the function at 0x10b3b0. Members without a script name are ours or stay
// unk_<offset>.
#ifndef VERSUS_VIEWPORT_COMMAND_TYPES_H
#define VERSUS_VIEWPORT_COMMAND_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef char ANSICHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;
typedef unsigned int BITFIELD;

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    FString(const FString &Other);
    ~FString();
    FString &operator+=(const TCHAR *Text);
    static FString __cdecl Printf(const TCHAR *Format, ...);
    UBOOL operator!=(const FString &Other) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

struct FNameEntry {
    INT         Index;
    DWORD       Flags;
    FNameEntry *HashNext;
    TCHAR       Name[64];
};

enum EName { NAME_None = 0, NAME_Log = 588 };

class FName {
public:
    const TCHAR *operator*() const { return Names(Index)->Name; }

    INT Index;

    static TArray<FNameEntry *> Names;
};

struct FColor {
    FColor() {}

    BYTE B, G, R, A;
};

struct FVector {
    FLOAT X, Y, Z;
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT              iLeaf;
    INT              ZoneNumber;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();

    void Log(const TCHAR *Text);
    void __cdecl Logf(const TCHAR *Format, ...);
};

extern const TCHAR GEmptyText[];        // L"", name invented

// An output device that collects its text in a string.
class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InStr = GEmptyText);
    const FString &GetText() const { return *this; }    // name invented
    virtual void Serialize(const TCHAR *Text, EName Event);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// Memory given out from the top of a stack of chunks.
class FMemStack {
public:
    struct FTaggedMemory;

    BYTE          *Top;
    BYTE          *End;
    INT            DefaultChunkSize;
    FTaggedMemory *TopChunk;

    BYTE *AllocateNewChunk(INT MinSize);
};
extern FMemStack GMem;
void *operator new(unsigned int Size, FMemStack &Mem, INT Count = 1, INT Align = 8);

// The position of a memory stack at one moment.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop();

private:
    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class FFileManager;
extern FFileManager *GFileManager;

#define SLOT(n) virtual void VirtualSlot##n();

enum { CPF_Config = 0x4000 };

class UClass;

class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2)
    virtual ~UObject();
    SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17)
    virtual UBOOL ScriptConsoleExec(const TCHAR *Cmd, FOutputDevice &Ar, UObject *Executor);
    SLOT(19) SLOT(20) SLOT(21)

    UClass *GetClass() const { return Class; }
    const TCHAR *GetName() const { return *Name; }
    // FAKEMATCH: the original is an ordinary member (0x17010); the link passes it `this` on the
    // stack.
    void __stdcall SaveConfig(DWORD Flags = CPF_Config, const TCHAR *Filename = 0,
                              UBOOL bFlush = 1);

    BYTE    unk_4[0x20 - 0x4];
    FName   Name;                       // +0x20
    UClass *Class;
};

class UClass : public UObject {
public:
    BYTE         unk_28[0xac - 0x28];
    TArray<BYTE> Defaults;              // +0xac
};

// The object that holds the default values of a class.
template <class T> inline T *GetDefault() { return (T *)&T::StaticClass()->Defaults(0); }

class AActor : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41)
    SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51)
    SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59) SLOT(60) SLOT(61)
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69) SLOT(70) SLOT(71)
    SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79) SLOT(80) SLOT(81)
    SLOT(82)

#include "versus_script_members_actor.inl"

    class ULevel *GetLevel() const { return XLevel; }
};

class AGameInfo : public AActor {
public:
    DWORD unk_2f8;
    FLOAT GameDifficulty;               // +0x2fc
};

class APawn : public AActor {
};

struct FSnapCameraFloorStruct;

class ALevelInfo : public AActor {
public:
#include "versus_script_members_zone_info.inl"
#include "versus_script_members_level_info.inl"
};

class AController : public AActor {
public:
#include "versus_script_members_controller.inl"
};

class APlayerController : public AController {
public:
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
                                FRotator &CameraRotation, UBOOL unk_4);     // +0x14c

#include "versus_script_members_player_controller.inl"
};

// The address of a level: protocol://host:port/map?option#portal
struct FURL {
    UBOOL HasOption(const TCHAR *Test) const;
    FString String(UBOOL FullyQualified = 0) const;

    static FString DefaultProtocol;
    static FString DefaultHost;
    static INT     DefaultPort;

    FString         Protocol;           // +0x00
    FString         Host;               // +0x0c
    INT             Port;               // +0x18
    FString         Map;                // +0x1c
    TArray<FString> Op;                 // +0x28
    FString         Portal;             // +0x34
    INT             Valid;              // +0x40
};

// The owner of a player controller: a viewport or a connection. 0x68 bytes.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    SLOT(22)
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    APlayerController *Actor;                   // +0x30
    class UInteraction *Console;
    BITFIELD           bWindowsMouseAvailable : 1;
    BITFIELD           bShowWindowsMouse : 1;
    BITFIELD           bSuspendPrecaching : 1;
    BITFIELD           bIsChattingInLobby : 1;
    FLOAT              WindowsMouseX;
    FLOAT              WindowsMouseY;
    INT                CurrentNetSpeed;         // +0x44
    INT                ConfiguredInternetSpeed;
    INT                ConfiguredLanSpeed;
    BYTE               SelectedCursor;
    class UInteractionMaster *InteractionMaster;
    TArray<UInteraction *>    LocalInteractions;
    class UBaseGUIController *GUIController;    // +0x64
};

class UInteraction : public UObject {
};

class UNetConnection : public UPlayer {
public:
    class UNetDriver *Driver;           // +0x68
    INT               State;
    FURL              URL;              // +0x70
};

class UNetDriver : public UObject {
public:
    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;   // +0x38
    BYTE            unk_3c[0x64 - 0x3c];
    INT             MaxClientRate;      // +0x64, name inferred from its use
};

class FNetworkNotify {
public:
    virtual void VirtualSlot0();
};

class ULevel : public UObject, public FNetworkNotify {
public:
    TArray<AActor *> Actors;            // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;         // +0xec
    class UEngine   *Engine;            // +0xf0
    FURL             URL;               // +0xf4
};

class UViewport;

// The object that turns key states into script input.
class UInput : public UObject, public FExec {
};

class URenderDevice : public UObject, public FExec {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL bFullscreen,
                         INT ColorBytes, UBOOL bSaveSize);              // +0x70
    SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37)
    virtual void ReadPixels(UViewport *Viewport, FColor *Pixels);       // +0x98, name inferred
};

class UViewport : public UPlayer {
public:
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32)
    SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37)
    virtual UBOOL IsFullscreen();       // +0x98
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    void ExecMacro(const TCHAR *Filename, FOutputDevice &Ar);

    class UCanvas *Canvas;              // +0x68
    UInput        *Input;
    URenderDevice *RenDev;              // +0x70
    BYTE           unk_74[0xa0 - 0x74];
    INT            SizeX;               // +0xa0
    INT            SizeY;
    BYTE           unk_a8[0xe0 - 0xa8];
    UBOOL          bUseReferenceRasterizer;     // +0xe0, name inferred from its command
    BYTE           unk_e4[0x114 - 0xe4];
    UBOOL          bLetterBox;          // +0x114
    FLOAT          DesiredAspectRatio;
};
#undef SLOT

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);
TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);
void appClipboardCopy(const TCHAR *Str);
UBOOL appCreateBitmap(const TCHAR *Pattern, INT Width, INT Height, DWORD *Data,
                      FFileManager *FileManager, TCHAR *OutFilename = 0);
DOUBLE appAtof(const TCHAR *Text);

#endif // VERSUS_VIEWPORT_COMMAND_TYPES_H
