// key_lookup.cpp -- finding the key a HUD prompt has to show for a command
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/empty_text.h"

#include "../core/string_output_device_construct.h"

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
        if (appStrcmp(TextOf(KeyName), L"")) {
            FStringOutputDevice Binding;
            appSprintf(Query, L"KEYBINDING %s", TextOf(KeyName));
            Controller->Player->Exec(Query, Binding);
            if (!appStricmp(TextOf(Binding), Command))
                Found = Key;
        }
    }
    return Found;
}
