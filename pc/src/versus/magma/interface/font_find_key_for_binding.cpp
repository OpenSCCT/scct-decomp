// font_find_key_for_binding.cpp -- the key that a control of the game is bound to
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/exec.h"
#include "../../core/name.h"
#include "../../core/output_device.h"
#include "font.h"
#include "../../lib/crt/kept_text.h"
#include "../../object/object.h"
#include "../../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

inline INT appStrcmp(const TCHAR *String1, const TCHAR *String2) { return wcscmp(String1, String2); }
inline INT appStricmp(const TCHAR *String1, const TCHAR *String2) { return _wcsicmp(String1, String2); }

#include "../../core/string_output_device_construct.h"

class UPlayer : public UObject, public FOutputDevice, public FExec
{
public:
};

class APlayerController
{
public:
    BYTE unk_00[0x4a4];
    UPlayer *Player;
};

// Retail keeps these literals in writable .data/.bss (unpooled VC7.0 literals).

// FMagmaFont::FindKeyForBinding: the number of the key, or -1. It asks the console for the name of each
// key and for what that name is bound to.
INT FMagmaFont::FindKeyForBinding(const TCHAR *Binding, APlayerController *PC)
{
    INT Result = -1;
    TCHAR Command[256];

    for (INT i = 0; i < 255 && Result == -1; i++)
    {
        FStringOutputDevice KeyName(KeyNameInitEmpty);
        appSprintf(Command, KeyNameFmt, i);
        PC->Player->Exec(Command, KeyName);
        if (appStrcmp(*KeyName, KeyNameCmpEmpty) != 0)
        {
            FStringOutputDevice KeyBinding(KeyBindingInitEmpty);
            appSprintf(Command, KeyBindingFmt, *KeyName);
            PC->Player->Exec(Command, KeyBinding);
            if (appStricmp(*KeyBinding, Binding) == 0)
            {
                Result = i;
            }
        }
    }
    return Result;
}
