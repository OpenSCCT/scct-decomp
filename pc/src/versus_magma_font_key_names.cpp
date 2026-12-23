// versus_magma_font_key_names.cpp -- FMagmaFont: the names of the player's keys in menu text
//
// Class and member names of the Magma library are invented; they follow their roles.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_magma_font.h"
#include "versus_mgm_menu_system.h"
#include <wchar.h>

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
};

// The object at 0x64 of the player's viewport, as far as this file uses it. Names invented.
struct FKeyNameTable {
    BYTE unk_00[0x34];
    FString Names[255];                         // 0x34
};

class UPlayer {
public:
    BYTE unk_00[0x64];
    FKeyNameTable *KeyTable;                    // 0x64
};

class APlayerController {
public:
    BYTE unk_000[0x4a4];
    UPlayer *Player;                            // 0x4a4
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;                   // 0x30
};

// Scaffolding for the link, not part of the unit. Its text comes first in the file's data, as the
// texts of FindKeyForBinding do in retail; a long literal is aligned from there.
void Driver_FontKeyNames(FMagmaFont *Font, TCHAR *Text, INT *Keys, APlayerController *PC)
{
    Keys[0] = Font->FindKeyForBinding(L"Enter", PC);
    Font->FMagmaFont::Prepare(Text);
    Font->FMagmaFont::Prepare(Text + 1);
}

// FMagmaFont::Prepare (name invented): drops the spaces at the end of the text, then turns each
// word after a backslash that names a control into the name of the key bound to that control.
void FMagmaFont::Prepare(TCHAR *Text)
{
    TCHAR Buffer[1024];
    UViewport *Viewport = GMgmMenuSystem->Viewport;
    INT Length = wcslen(Text);
    while (Text[Length - 1] == ' ') {
        Text[Length - 1] = 0;
        Length--;
    }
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
