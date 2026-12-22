// versus_soft_body_exec.cpp -- the ATTACH command of a soft body
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *String);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *String);
}
inline INT appStrlen(const TCHAR *String) { return (INT)wcslen(String); }
inline INT appAtoi(const TCHAR *String) { return _wtoi(String); }

struct FName;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);           // RVA 0x125e0
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);            // RVA 0x11f90
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name);       // RVA 0x12310
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);        // RVA 0x12440

struct FName {
    INT Index;

    FName() {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
};

class UObject {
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

    BYTE unk_4[0x20 - 0x4];
    FName GetFName() const { return Name; }
    FName Name;
    class UClass *Class;
};

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<class AActor *> Actors;
};

class AActor : public UObject {
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;
};

class UESoftBody : public UObject {
public:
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
    virtual void ExecCommand(const TCHAR *Cmd, class FOutputDevice &Ar);   // slot 53
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ);

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
};

// UESoftBody::ExecCommand -- ATTACH NAME=<actor> HOOK=<n> TARGETX=<n> TARGETZ=<n>
void UESoftBody::ExecCommand(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"ATTACH")) {
        FName Name;
        if (Parse(Cmd, L"NAME=", Name)) {
            ULevel *Level = Owner->XLevel;
            for (INT i = 0; i < Level->Actors.Num(); i++) {
                AActor *Actor = Level->Actors(i);
                if (Actor && Actor->GetFName() == Name) {
                    INT Hook = 0, TargetX = 0, TargetZ = 0;
                    if (Parse(Cmd, L"HOOK=", Hook) && Parse(Cmd, L"TARGETX=", TargetX)
                        && Parse(Cmd, L"TARGETZ=", TargetZ))
                        Attach(Actor, Hook, TargetX, TargetZ);
                    return;
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit. The linker inlines two of the calls.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Temp = appStrfind(Stream, Match);
    if (Temp == 0)
        return 0;
    Value = appAtoi(Temp + appStrlen(Match));
    return 1;
}
