// versus_game_engine_exec_layout.h -- the classes the console commands of the game engine use
//
// Class and member names come from the class registrations and the script packages. The names of
// virtual functions follow what the commands do with them, as do UNetDriver::ServerConnection and
// UNetConnection::Channels. Offsets come from the commands' own code at 0xe86d0.
#ifndef VERSUS_GAME_ENGINE_EXEC_LAYOUT_H
#define VERSUS_GAME_ENGINE_EXEC_LAYOUT_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int ExitCode);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline INT appIsDigit(TCHAR c) { return c >= '0' && c <= '9'; }

extern UBOOL GIsClient;
extern UBOOL GIsServer;
extern UBOOL GIsRequestingExit;

// Asks the program to end.
inline void appRequestExit()
{
    PostQuitMessage(0);
    GIsRequestingExit = 1;
}

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FString {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    UBOOL operator!=(const TCHAR *Other) const { return appStricmp(**this, Other) != 0; }
};

enum EName { NAME_None = 0, NAME_ServerTravel = 0xc90, NAME_Broadcast = 0xd3d };

class FName {
public:
    FName() {}
    FName(EName N) : Index(N) {}
    FName(const FName &Other) : Index(Other.Index) {}

    INT Index;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Log(const TCHAR *Text);
    void Logf(const TCHAR *Format, ...);
};

// Script and command text.
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);

class UClass;
class UFunction;

class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual ~UObject();                                 // +0x0c
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);  // +0x10
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual UBOOL ScriptConsoleExec(const TCHAR *Cmd, FOutputDevice &Ar, UObject *Executor);
    virtual void VirtualSlot19(); virtual void VirtualSlot20(); virtual void VirtualSlot21();

    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *Name,
                                     UBOOL ExactClass);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);

    BYTE unk_4[0x28 - 0x4];
};

class UStruct : public UObject {
public:
    UStruct *SuperField;            // +0x28

    // Whether this structure is SomeBase or derives from it.
    UBOOL IsChildOf(const UStruct *SomeBase) const
    {
        for (const UStruct *Struct = this; Struct; Struct = Struct->SuperField)
            if (Struct == SomeBase)
                return 1;
        return 0;
    }
};

class UClass : public UStruct {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#define ANY_PACKAGE ((UObject *)-1)

template<class T> inline T *FindObject(UObject *InOuter, const TCHAR *Name, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), InOuter, Name, ExactClass);
}

// A console command handler: the second base of the engine and of what it drives.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_28[0x2f8 - 0x28];
};

class AGameInfo : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventBroadcast(AActor *Sender, const FString &Msg, FName Type = NAME_None);
};

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

class ALevelInfo : public AActor {
public:
    BYTE       unk_2f8[0x4a8 - 0x2f8];
    BYTE       NetMode;             // +0x4a8
    BYTE       unk_4a9[0x4dc - 0x4a9];
    AGameInfo *Game;                // +0x4dc

    void eventServerTravel(const FString &URL, UBOOL bItems);
};

class UChannel : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void Close();           // +0x60
};

class UNetConnection : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void FlushNet();        // +0x70

    BYTE      unk_28[0xef0 - 0x28];
    UChannel *Channels[1];          // +0xef0, more follow
};

class UNetDriver : public UObject {
public:
    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;   // +0x38
};

class ULevel : public UObject {
public:
    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;     // +0xec

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

// The address of a level: protocol://host:port/map?option#portal
class FURL {
public:
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40

    FString String(UBOOL bFullyQualified = 0) const;
};

class UViewport;

class UClient : public UObject {
public:
    BYTE                unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;  // +0x2c
};

class UAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);      // +0x60
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39();
    virtual void VirtualSlot40(); virtual void VirtualSlot41(); virtual void VirtualSlot42();
    virtual void VirtualSlot43(); virtual void VirtualSlot44(); virtual void VirtualSlot45();
    virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual UViewport *GetViewport();                   // +0xc4
};

class FTravelInfo;                  // TMap<FString, FString>, only passed on

class UEngine : public UObject, public FExec {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UViewport *Viewport, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);               // +0x98
    virtual void VirtualSlot39();
    virtual FLOAT GetMaxTickRate();                                     // +0xa0
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual void VirtualSlot44(); virtual void VirtualSlot45(); virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void InitAudio();

    BYTE             unk_2c[0x30 - 0x2c];
    UClient         *Client;            // +0x30
    UAudioSubsystem *Audio;             // +0x34
    BYTE             unk_38[0xa8 - 0x38];
    FLOAT            CurrentTickRate;   // +0xa8
    BYTE             unk_ac[0x130 - 0xac];
};

class UGameEngine : public UEngine {
public:
    virtual UBOOL Browse(FURL URL, const FTravelInfo *TravelInfo, FString &Error);  // +0xc0
    virtual void VirtualSlot49();
    virtual void SaveGame(INT Position);    // +0xc8
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    ULevel *GLevel;                 // +0x130
    ULevel *GEntry;                 // +0x134
    ULevel *GPendingLevel;          // +0x138
    FURL    LastURL;                // +0x13c
};

#endif // VERSUS_GAME_ENGINE_EXEC_LAYOUT_H
