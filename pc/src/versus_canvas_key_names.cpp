// versus_canvas_key_names.cpp -- UCanvas: the names of the player's keys in canvas text
#include "versus_canvas_natives.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
    unsigned int Count);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InText) : FString(InText) {}
    void Serialize(const TCHAR *Text, EName Event);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// The object at 0x64 of the player's viewport, as far as this file uses it. Names invented.
struct FKeyNameTable {
    BYTE unk_00[0x34];
    FString Names[255];         // 0x34
};

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    BYTE unk_30[0x34];
    FKeyNameTable *KeyTable;    // 0x64
};

class APlayerController {
public:
    BYTE unk_000[0x4a4];
    UPlayer *Player;            // 0x4a4
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;   // 0x30
};

// The empty texts are zeroed data of this file in retail.
extern const TCHAR KeyNameInitEmpty[];      // 0x10c923f0, L""
extern const TCHAR KeyNameCompareEmpty[];   // 0x10c923f4, L""
extern const TCHAR KeyBindingInitEmpty[];   // 0x10c923f8, L""

// Scaffolding for the link, not part of the unit. Its text comes first in the file's data, as the
// texts of the canvas functions before these do in retail; a long literal is aligned from there.
void Driver_KeyNames(UCanvas **Canvas, TCHAR *Text, INT *Keys, APlayerController *PC)
{
    Keys[0] = Canvas[0]->FindKeyForBinding(L"Enter", PC);
    Canvas[1]->ReplaceTextTokens(Text);
    Canvas[2]->ReplaceTextTokens(Text + 1);
}

// UCanvas::ReplaceTextTokens (name invented): each word after a backslash that names a control
// becomes the name of the key bound to that control.
void UCanvas::ReplaceTextTokens(TCHAR *Text)
{
    TCHAR Buffer[4096];
    INT Length = wcslen(Text);
    for (INT i = 0; i < Length; i++) {
        if (Text[i] == '\\') {
            APlayerController *Player = Viewport->Actor;
            const TCHAR *Token = Text + i + 1;
            INT Count = 0;
            INT Key = -1;
            if (!_wcsnicmp(Token, L"MOVEF", 5)) {
                Count = 5;
                Key = FindKeyForBinding(L"AliasHaut", Player);
            } else if (!_wcsnicmp(Token, L"MOVEB", 5)) {
                Count = 5;
                Key = FindKeyForBinding(L"AliasBas", Player);
            } else if (!_wcsnicmp(Token, L"MOVEL", 5)) {
                Count = 5;
                Key = FindKeyForBinding(L"AliasGauche", Player);
            } else if (!_wcsnicmp(Token, L"MOVER", 5)) {
                Count = 5;
                Key = FindKeyForBinding(L"AliasDroite", Player);
            } else if (!_wcsnicmp(Token, L"USE", 3)) {
                Count = 3;
                Key = FindKeyForBinding(L"Use", Player);
            } else if (!_wcsnicmp(Token, L"PRIMARYFIRE", 11)) {
                Count = 11;
                Key = FindKeyForBinding(L"Fire | GadgetQuickChoice 0", Player);
            } else if (!_wcsnicmp(Token, L"SECONDARYFIRE", 13)) {
                Count = 13;
                Key = FindKeyForBinding(L"AltFire | GadgetQuickChoice 1 | HoldBreath", Player);
            } else if (!_wcsnicmp(Token, L"JUMP", 4)) {
                Count = 4;
                Key = FindKeyForBinding(L"Jump", Player);
            } else if (!_wcsnicmp(Token, L"CROUCH", 6)) {
                Count = 6;
                Key = FindKeyForBinding(L"Crouch", Player);
            } else if (!_wcsnicmp(Token, L"SPEEDMODE", 9)) {
                Count = 9;
                Key = FindKeyForBinding(L"ChangeSpeed", Player);
            } else if (!_wcsnicmp(Token, L"HACKCOMM", 8)) {
                Count = 8;
                Key = FindKeyForBinding(L"HackComm", Player);
            } else if (!_wcsnicmp(Token, L"SWITCHVISION", 12)) {
                Count = 12;
                Key = FindKeyForBinding(L"SwitchHeadset 3", Player);
            } else if (!_wcsnicmp(Token, L"VISION1", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SwitchHeadset 1", Player);
            } else if (!_wcsnicmp(Token, L"VISION2", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SwitchHeadset 2", Player);
            } else if (!_wcsnicmp(Token, L"GADGET1", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SelectGadget 0", Player);
            } else if (!_wcsnicmp(Token, L"GADGET2", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SelectGadget 1", Player);
            } else if (!_wcsnicmp(Token, L"GADGET3", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SelectGadget 2", Player);
            } else if (!_wcsnicmp(Token, L"GADGET4", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"SelectGadget 3", Player);
            } else if (!_wcsnicmp(Token, L"NEXTGADGET", 10)) {
                Count = 10;
                Key = FindKeyForBinding(L"AliasNextItem", Player);
            } else if (!_wcsnicmp(Token, L"PREVIOUSGADGET", 14)) {
                Count = 14;
                Key = FindKeyForBinding(L"AliasPrevItem", Player);
            } else if (!_wcsnicmp(Token, L"ACTION1", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"Roll | GadLaserSwitch", Player);
            } else if (!_wcsnicmp(Token, L"ACTION2", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"FireMode | GadTorcheSwitch", Player);
            } else if (!_wcsnicmp(Token, L"COOP", 4)) {
                Count = 4;
                Key = FindKeyForBinding(L"PerformCoopMvt", Player);
            } else if (!_wcsnicmp(Token, L"BTW", 3)) {
                Count = 3;
                Key = FindKeyForBinding(L"Btw", Player);
            } else if (!_wcsnicmp(Token, L"BINOCULARS", 10)) {
                Count = 10;
                Key = FindKeyForBinding(L"SwitchBinocularVision", Player);
            } else if (!_wcsnicmp(Token, L"RELOAD", 6)) {
                Count = 6;
                Key = FindKeyForBinding(L"Reload", Player);
            } else if (!_wcsnicmp(Token, L"FIRERATE", 8)) {
                Count = 8;
                Key = FindKeyForBinding(L"ROF", Player);
            } else if (!_wcsnicmp(Token, L"LASER", 5)) {
                Count = 5;
                Key = FindKeyForBinding(L"SwitchLaser", Player);
            } else if (!_wcsnicmp(Token, L"CAMERA", 6)) {
                Count = 6;
                Key = FindKeyForBinding(L"PrevStickyCam", Player);
            } else if (!_wcsnicmp(Token, L"ZOOMIN", 6)) {
                Count = 6;
                Key = FindKeyForBinding(L"ZoomIn", Player);
            } else if (!_wcsnicmp(Token, L"ZOOMOUT", 7)) {
                Count = 7;
                Key = FindKeyForBinding(L"ZoomOut", Player);
            } else if (!_wcsnicmp(Token, L"ER", 2)) {
                Count = 2;
                Key = FindKeyForBinding(L"SwitchEnhancedReality", Player);
            } else if (!_wcsnicmp(Token, L"HUD", 3)) {
                Count = 3;
                Key = FindKeyForBinding(L"DisplayHud", Player);
            } else if (!_wcsnicmp(Token, L"INGAMEMENU", 10)) {
                Count = 10;
                Key = FindKeyForBinding(L"ShowMenu", Player);
            }
            if (Key != -1) {
                appSprintf(Buffer, L"%s", *Player->Player->KeyTable->Names[Key]);
                INT Added = wcslen(Buffer);
                wcscat(Buffer, Text + i + Count + 1);
                Text[i] = 0;
                wcscat(Text, Buffer);
                Length = wcslen(Text);
                i += Added;
            }
        }
    }
}

// UCanvas::FindKeyForBinding: the last key code whose binding is Binding, or -1. The class at
// 0x153050 carries a virtual copy of the same function; the name is invented there.
INT UCanvas::FindKeyForBinding(const TCHAR *Binding, APlayerController *PC)
{
    INT Result = -1;
    TCHAR Command[256];
    for (INT i = 0; i < 255 && Result == -1; i++) {
        FStringOutputDevice KeyName(KeyNameInitEmpty);
        appSprintf(Command, L"KEYNAME %i", i);
        PC->Player->Exec(Command, KeyName);
        if (wcscmp(*KeyName, KeyNameCompareEmpty)) {
            FStringOutputDevice KeyBinding(KeyBindingInitEmpty);
            appSprintf(Command, L"KEYBINDING %s", *KeyName);
            PC->Player->Exec(Command, KeyBinding);
            if (!_wcsicmp(*KeyBinding, Binding))
                Result = i;
        }
    }
    return Result;
}
