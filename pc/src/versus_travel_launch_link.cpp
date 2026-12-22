// versus_travel_launch_link.cpp -- what the travel launcher's constructor calls, linked in as context
//
// The bodies follow the retail functions at the addresses given; the marked ones are stand-ins.
// They give the constructor retail's register conventions. Never a unit of its own.
#include "versus_travel_launch.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
                                                       unsigned int Count);

void Escape(void *);

// FURL::HasOption, 0x134550
UBOOL FURL::HasOption(const TCHAR *Test) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsicmp(*Op(i), Test) == 0)
            return 1;
    }
    return 0;
}

// FURL::GetOption, 0x1345b0
const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Match, (INT)wcslen(Match)) == 0)
            return *Op(i) + (INT)wcslen(Match);
    }
    return Default;
}

// FAKEMATCH: stands for retail's constructor at 0x133560, which parses the text.
__declspec(noinline) FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(L"unreal"), Host(L""), Port(Type), Map(TextURL), Portal(L""), Valid(1)
{
    try {
        if (Base) {
            Protocol = Base->Protocol;
            Host = Base->Host;
        }
    } catch (...) {
        Valid = 0;
    }
}

// FURL::~FURL, 0xa7d70
__declspec(noinline) FURL::~FURL()
{
}

UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                          FName GroupName, FName ObjectName, const TCHAR *Filename,
                          DWORD LoadFlags, UPackageMap *Sandbox);
extern UClass PrivateStaticClass_UClass;
void SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Format, ...);

// FAKEMATCH: UObject::StaticLoadClass, 0x1b390, without its test of the class it loaded.
__declspec(noinline) UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter,
                                             FName PackageName, FName GroupName, FName ObjectName,
                                             const TCHAR *Filename, DWORD LoadFlags,
                                             UPackageMap *Sandbox)
{
    try {
        UClass *Class = (UClass *)StaticLoadObject(&PrivateStaticClass_UClass, InOuter,
                                                   PackageName, GroupName, ObjectName, Filename,
                                                   LoadFlags | 2, Sandbox);
        if (Class == BaseClass)
            Class = 0;
        return Class;
    } catch (const TCHAR *Error) {
        SafeLoadError(LoadFlags, Error, Error);
        return 0;
    }
}

enum { MAX_CHANNELS = 0x1ff };

extern UClass *ChannelClasses[];    // by channel type

class UChannel : public UObject {
public:
    virtual void Init(UNetConnection *InConnection, INT InChannelIndex, UBOOL InOpenedLocally);
};

// The class record's constructor function lies past the members the shared header has.
struct FChannelClassView {
    BYTE unk_0[0x104];
    void (__cdecl *ClassConstructor)(void *);
};

// UNetConnection::CreateChannel, 0x10e450
__declspec(noinline) UChannel *UTcpipConnection::CreateChannel(EChannelType Type,
                                                               UBOOL bOpenedLocally,
                                                               INT ChannelIndex)
{
    UChannel **Channels = (UChannel **)&Channel;
    if (Type == CHTYPE_Control) {
        ChannelIndex = 0;
    } else if (ChannelIndex == -1) {
        for (ChannelIndex = 1; ChannelIndex < MAX_CHANNELS; ChannelIndex++)
            if (!Channels[ChannelIndex])
                break;
        if (ChannelIndex == MAX_CHANNELS)
            return 0;
    }
    UClass *Class = ChannelClasses[Type];
    UChannel *Result = (UChannel *)StaticAllocateObject(Class, GObjTransientPkg, NAME_None, 0, 0,
                                                        GError, 0, 0);
    if (Result)
        ((FChannelClassView *)Class)->ClassConstructor(Result);
    Result->Init(this, ChannelIndex, bOpenedLocally);
    Channels[ChannelIndex] = Result;
    INT Index = OpenChannels.Add(1, sizeof(UChannel *));
    OpenChannels(Index) = Result;
    return Result;
}

// Scaffolding for the link, not part of a unit.
void Driver_travel_launch_link(const TCHAR *Text, INT *Values)
{
    FURL A(0, Text, TRAVEL_Absolute);
    FURL B(&A, Text + 1, TRAVEL_Absolute);
    Values[0] = A.Valid;
    Values[1] = B.Valid;
    ((UTcpipConnection *)Values)->CreateChannel(CHTYPE_None, 0, 5);
}
