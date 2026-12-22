// versus_mgm_key_lookup.cpp -- finding the key a HUD prompt has to show for a command
#include "versus_build.h"
#include "unreal_types.h"

enum EName { NAME_None = 0 };

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

extern const TCHAR GEmptyString[];

// A dynamic string, with the constructor from wide text that unreal_containers.h leaves out.
class FString : public FArray {
public:
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : GEmptyString; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
};

// Collects what a console command prints.
class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InStr = L"") : FString(InStr) {}
    virtual void Serialize(const TCHAR *Text, EName Event);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// Engine.Player and Engine.PlayerController, as far as this function reads them.
class UObject {
public:
    virtual ~UObject();
    BYTE unk_4[0x28 - 0x4];
};

class UPlayer : public UObject, public FOutputDevice, public FExec {
};

class APlayerController {
public:
    BYTE unk_0[0x4a4];
    UPlayer *Player;
};

APlayerController *GetMgmPlayerController();
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
INT appStrcmp(const TCHAR *A, const TCHAR *B);
INT appStricmp(const TCHAR *A, const TCHAR *B);

// The only virtual function of a small interface six HUD page classes embed. Class and method
// names are invented.
class MgmKeyLookup {
public:
    virtual INT FindBoundKey(const TCHAR *Command);
};

// Asks the player's console for the name of each key and what it is bound to. Returns -1 when no
// key runs Command.
INT MgmKeyLookup::FindBoundKey(const TCHAR *Command)
{
    APlayerController *Controller = GetMgmPlayerController();
    INT Found = -1;
    for (INT Key = 0; Key < 255 && Found == -1; ++Key) {
        TCHAR Query[256];
        FStringOutputDevice KeyName;
        appSprintf(Query, L"KEYNAME %i", Key);
        Controller->Player->Exec(Query, KeyName);
        if (appStrcmp(*KeyName, L"")) {
            FStringOutputDevice Binding;
            appSprintf(Query, L"KEYBINDING %s", *KeyName);
            Controller->Player->Exec(Query, Binding);
            if (!appStricmp(*Binding, Command))
                Found = Key;
        }
    }
    return Found;
}
