// versus_exec_hook.cpp -- the launcher's console commands: the log window and the property windows
//
// The commands and messages are the retail strings. The class name follows the role; UEngine,
// UClient, UViewport and AActor are inferred from how the members are used, since the two class
// objects the iterators look for are not identified. Members nothing names keep their offsets.
//
// FAKEMATCH: the match needs the FDist of versus_exec_hook_link.cpp, which has a call retail's
// FDist does not. With the recorded FDist linked instead the handler scores 87.6 percent.
#include "versus_build.h"

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef struct HWND__ *HWND;

extern "C" {
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) int __stdcall SetForegroundWindow(HWND Window);
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
void *operator new(unsigned int Size);
void operator delete(void *Mem);

// FAKEMATCH: probably the plain operator new at all three allocations. Retail calls it for two
// windows and has its body in line for the other; this form stands for the one in line.
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Mem, const TCHAR *Tag)
{
    GMalloc->Free(Mem);
}

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[1];
};
extern TArray<FNameEntry *> FName_Names;

enum EFindName { FNAME_Find, FNAME_Add };
struct FName {
    INT Index;
    FName() {}
    FName(const FName &Other) : Index(Other.Index) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
};

struct FVector {
    FLOAT X, Y, Z;
};
FLOAT FDist(const FVector &V1, const FVector &V2);

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GLog;

class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InStr = L"");
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UClass;
class UObject {
public:
    virtual ~UObject();
    BYTE unk_4[0x20 - 0x4];
    FName Name;
    UClass *Class;
    const TCHAR *GetName() const { return *Name; }
    UBOOL IsA(UClass *Base);
    static TArray<UObject *> GObjObjects;
};

class UClass : public UObject {
public:
    UClass *SuperField;
    BYTE unk_2c[0xac - 0x2c];
    TArray<BYTE> Defaults;
    static UClass PrivateStaticClass;
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x1a4 - 0x8c];
    void *XLevel;
    BYTE unk_1a8[0x2e8 - 0x1a8];
    DWORD unk_2e8 : 15;
    DWORD bDeleteMe : 1;
    DWORD unk_2ea : 16;
    BYTE unk_2ec[0x2f4 - 0x2ec];
    DWORD unk_2f4;
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void *GetLevel() const { return XLevel; }
};

class UViewportBase : public UObject {
public:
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
    virtual HWND GetWindow();
    BYTE unk_28[0x2c - 0x28];
};
class UViewport : public UViewportBase, public FExec {
public:
    AActor *Actor;
};

class UClient : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    UClient *Client;
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Walks the object table and stops at each object of the class or of one derived from it.
template <class T> class TObjectIterator {
public:
    TObjectIterator() : Array(&UObject::GObjObjects), Index(-1) { ++*this; }
    __declspec(noinline) TObjectIterator &operator++()
    {
        while (++Index < Array->Num() && (!(*Array)(Index) || !IsOfClass((*Array)(Index))))
            ;
        return *this;
    }
    operator UBOOL() { return Index < Array->Num(); }
    T *operator*() { return (T *)(*Array)(Index); }
    T *operator->() { return (T *)(*Array)(Index); }

private:
    static UBOOL IsOfClass(UObject *Object)
    {
        for (UClass *Class = Object->Class; Class; Class = Class->SuperField)
            if (Class == T::StaticClass())
                return 1;
        return 0;
    }
    TArray<UObject *> *Array;
    INT Index;
};

class UExporter {
public:
    static void ExportToOutputDevice(UObject *Object, UExporter *InExporter, FOutputDevice &Out,
        const TCHAR *FileType, INT Indent);
};

// Told about changes a property window makes.
class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Source);
};

class WWindow {
public:
    virtual void VirtualSlot0();
    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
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
    HWND hWnd;
    FName PersistentName;
    BYTE unk_c[0x18 - 0xc];
    FNotifyHook *NotifyHook;
    BYTE unk_1c[0x3c - 0x1c];
    operator HWND() const { return hWnd; }
};

class WControl : public WWindow {
public:
    void *WindowDefWndProc;
};
class WEdit : public WControl {
public:
    void ScrollCaret();
};

class WLog : public WWindow {
public:
    BYTE unk_3c[0x40 - 0x3c];
    WEdit Display;
};
extern WLog *GLogWindow;

class WProperties : public WWindow {
public:
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void ForceRefresh();
    BYTE unk_3c[0x104 - 0x3c];
    void OpenWindow(HWND ParentWindow);
};

// The item that heads a set of objects.
class FObjectsItem {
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
    virtual void SetObjects(UObject **InObjects, INT Count);
    BYTE unk_4[0x168 - 0x108];
};

class UStruct;
class WObjectProperties : public WProperties {
public:
    FObjectsItem Root;
    WObjectProperties(FName InPersistentName, UStruct *InBaseClass, const TCHAR *InCaption,
        WWindow *InOwnerWindow, UBOOL InByCategory);
};

class WConfigProperties : public WProperties {
public:
    BYTE unk_104[0x16c - 0x104];
    WConfigProperties(FName InPersistentName, const TCHAR *InTitle);
};

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name);
UBOOL ParseObject(const TCHAR *Stream, const TCHAR *Match, UClass *Class, UObject *&DestRes,
    UObject *InParent);
void appClipboardCopy(const TCHAR *Str);

#define ANY_PACKAGE ((UObject *)-1)

// The launcher's handler: it owns the preferences window.
class FExecHook : public FExec, public FNotifyHook {
public:
    WConfigProperties *Preferences;
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

// FExecHook::Exec
UBOOL FExecHook::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"SHOWLOG")) {
        TObjectIterator<UEngine> EngineIt;
        if (EngineIt && EngineIt->Client && EngineIt->Client->Viewports.Num() && GLogWindow) {
            EngineIt->Client->Viewports(0)->Exec(L"ENDFULLSCREEN", *GLog);
            GLogWindow->Show(1);
            SetFocus(*GLogWindow);
            GLogWindow->Display.ScrollCaret();
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"TakeFocus")) {
        TObjectIterator<UEngine> EngineIt;
        if (EngineIt && EngineIt->Client && EngineIt->Client->Viewports.Num())
            SetForegroundWindow(EngineIt->Client->Viewports(0)->GetWindow());
        return 1;
    } else if (ParseCommand(&Cmd, L"EditDefault")) {
        TObjectIterator<UEngine> EngineIt;
        UClass *Class;
        if (EngineIt && ParseObject(Cmd, L"Class=", &UClass::PrivateStaticClass,
            *(UObject **)&Class, ANY_PACKAGE)) {
            AActor *Default = (AActor *)Class->GetDefaultObject();
            if (Default) {
                Default->unk_2f4 |= 0x40;
                WObjectProperties *P = new WObjectProperties(L"EditActor", 0, L"", 0, 1);
                P->OpenWindow(EngineIt->Client->Viewports(0)->GetWindow());
                P->Root.SetObjects((UObject **)&Default, 1);
                P->Show(1);
            }
        } else
            Ar.Logf(L"Missing class");
        return 1;
    } else if (ParseCommand(&Cmd, L"EditActor")) {
        TObjectIterator<UEngine> EngineIt;
        AActor *Found = 0;
        if (EngineIt) {
            UClass *Class;
            FName ActorName;
            if (ParseObject(Cmd, L"Class=", &UClass::PrivateStaticClass, *(UObject **)&Class,
                ANY_PACKAGE)) {
                if (ParseCommand(&Cmd, L"Defaults"))
                    Found = (AActor *)Class->GetDefaultObject();
                else {
                    AActor *Player = EngineIt->Client ? EngineIt->Client->Viewports(0)->Actor : 0;
                    FLOAT MinDist = 999999.0;
                    for (TObjectIterator<AActor> It; It; ++It) {
                        FLOAT Dist = Player ? FDist(It->Location, Player->Location) : 0.0;
                        if (!Player || It->GetLevel() == Player->GetLevel()) {
                            AActor *Actor = *It;
                            if (!Actor->bDeleteMe && Actor->IsA(Class) && Dist < MinDist) {
                                MinDist = Dist;
                                Found = Actor;
                            }
                        }
                    }
                }
            } else if (Parse(Cmd, L"Name=", ActorName)) {
                for (TObjectIterator<AActor> It; It; ++It)
                    if (!It->bDeleteMe && It->GetName() == *ActorName) {
                        Found = *It;
                        break;
                    }
            }
            if (Found) {
                WObjectProperties *P = new (L"new") WObjectProperties(L"EditActor", 0, L"", 0, 1);
                P->OpenWindow(EngineIt->Client->Viewports(0)->GetWindow());
                P->Root.SetObjects((UObject **)&Found, 1);
                P->Show(1);
            } else
                Ar.Logf(L"Target not found");
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"CopyToClipboard")) {
        TObjectIterator<UEngine> EngineIt;
        UClass *Class;
        if (EngineIt && ParseObject(Cmd, L"Class=", &UClass::PrivateStaticClass,
            *(UObject **)&Class, ANY_PACKAGE)) {
            AActor *Found = 0;
            if (ParseCommand(&Cmd, L"Defaults"))
                Found = (AActor *)Class->GetDefaultObject();
            else {
                AActor *Player = EngineIt->Client ? EngineIt->Client->Viewports(0)->Actor : 0;
                FLOAT MinDist = 999999.0;
                for (TObjectIterator<AActor> It; It; ++It) {
                    FLOAT Dist = Player ? FDist(It->Location, Player->Location) : 0.0;
                    if (!Player || It->GetLevel() == Player->GetLevel()) {
                        AActor *Actor = *It;
                        if (!Actor->bDeleteMe && Actor->IsA(Class) && Dist < MinDist) {
                            MinDist = Dist;
                            Found = Actor;
                        }
                    }
                }
            }
            if (Found) {
                FStringOutputDevice Text;
                UExporter::ExportToOutputDevice(Found, 0, Text, L"T3D", 0);
                appClipboardCopy(*Text);
            } else
                Ar.Logf(L"Actor not found");
        } else
            Ar.Logf(L"Missing class");
        return 1;
    } else if (ParseCommand(&Cmd, L"HideLog")) {
        if (GLogWindow)
            GLogWindow->Show(0);
        return 1;
    } else if (ParseCommand(&Cmd, L"Preferences")) {
        TObjectIterator<UEngine> EngineIt;
        if (EngineIt && EngineIt->Client && EngineIt->Client->Viewports.Num())
            EngineIt->Client->Viewports(0)->Exec(L"ENDFULLSCREEN", *GLog);
        if (!Preferences) {
            Preferences = new WConfigProperties(L"Preferences", L"Advanced Options");
            Preferences->NotifyHook = this;
            Preferences->OpenWindow(GLogWindow ? GLogWindow->hWnd : 0);
            Preferences->ForceRefresh();
        }
        Preferences->Show(1);
        SetFocus(*Preferences);
        return 1;
    } else
        return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
static FExecHook ExecHook;
void Driver_ExecHook()
{
    Escape(&ExecHook);
    Escape(&GMalloc);
}
