// versus_gui_progress_bar_link.cpp -- justified text of the canvas, linked in as context
#include "versus_build.h"
#include "unreal_types.h"

class UFont;
class UCanvas;

// The objects between the canvas and the names of the keys. Every name is invented.
struct FKeyName {
    TCHAR *Data;
    INT    ArrayNum;
    INT    ArrayMax;

    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
};
struct UKeyTable {
    BYTE     unk_00[0x34];
    FKeyName Names[255];        // 0x34
};
struct UInputTable {
    BYTE       unk_00[0x64];
    UKeyTable *Keys;            // 0x64
};
struct UPlayer {
    INT FindKeyForAlias(UCanvas *Canvas, const TCHAR *Alias);

    BYTE         unk_000[0x4a4];
    UInputTable *Input;         // 0x4a4
};
class UViewport {
public:
    BYTE     unk_00[0x30];
    UPlayer *Player;            // 0x30
};

// The canvas as far as this file uses it; versus_canvas.h has the class without these members.
class UCanvas {
public:
    virtual ~UCanvas();

    void StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text);
    INT DrawGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, const TCHAR *Text,
        DWORD Clip);
    void ReplaceTextTokens(TCHAR *Text);
    void DrawTextLines(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, INT Width,
        UBOOL bCoded, const TCHAR *Text, UBOOL bClip);
    void DrawCodedTextLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y,
        const TCHAR *Text, UBOOL bClip);
    void __cdecl DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
        const TCHAR *Format, ...);

    BYTE   unk_04[0x24];
    UFont *Font;                // 0x28
    FLOAT  OrgX, OrgY;          // 0x2c
    FLOAT  ClipX, ClipY;        // 0x34
    FLOAT  CurX, CurY;          // 0x3c
    BYTE   unk_44[0x34];
    UViewport *Viewport;        // 0x78
};

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                                         const TCHAR *Format, char *Args);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
                                                        unsigned int N);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// UCanvas::ReplaceTextTokens, 0x102900: each backslash token becomes the name of its key
void UCanvas::ReplaceTextTokens(TCHAR *Text)
{
    TCHAR Buffer[4096];
    INT Length = wcslen(Text);
    for (INT i = 0; i < Length; i++) {
        if (Text[i] == '\\') {
            UPlayer *Player = Viewport->Player;
            const TCHAR *Token = Text + i + 1;
            INT Count = 0;
            INT Key = -1;
            if (!_wcsnicmp(Token, L"MOVEF", 5)) {
                Count = 5;
                Key = Player->FindKeyForAlias(this, L"AliasHaut");
            } else if (!_wcsnicmp(Token, L"MOVEB", 5)) {
                Count = 5;
                Key = Player->FindKeyForAlias(this, L"AliasBas");
            } else if (!_wcsnicmp(Token, L"MOVEL", 5)) {
                Count = 5;
                Key = Player->FindKeyForAlias(this, L"AliasGauche");
            } else if (!_wcsnicmp(Token, L"MOVER", 5)) {
                Count = 5;
                Key = Player->FindKeyForAlias(this, L"AliasDroite");
            } else if (!_wcsnicmp(Token, L"USE", 3)) {
                Count = 3;
                Key = Player->FindKeyForAlias(this, L"Use");
            } else if (!_wcsnicmp(Token, L"PRIMARYFIRE", 11)) {
                Count = 11;
                Key = Player->FindKeyForAlias(this, L"Fire | GadgetQuickChoice 0");
            } else if (!_wcsnicmp(Token, L"SECONDARYFIRE", 13)) {
                Count = 13;
                Key = Player->FindKeyForAlias(this, L"AltFire | GadgetQuickChoice 1 | HoldBreath");
            } else if (!_wcsnicmp(Token, L"JUMP", 4)) {
                Count = 4;
                Key = Player->FindKeyForAlias(this, L"Jump");
            } else if (!_wcsnicmp(Token, L"CROUCH", 6)) {
                Count = 6;
                Key = Player->FindKeyForAlias(this, L"Crouch");
            } else if (!_wcsnicmp(Token, L"SPEEDMODE", 9)) {
                Count = 9;
                Key = Player->FindKeyForAlias(this, L"ChangeSpeed");
            } else if (!_wcsnicmp(Token, L"HACKCOMM", 8)) {
                Count = 8;
                Key = Player->FindKeyForAlias(this, L"HackComm");
            } else if (!_wcsnicmp(Token, L"SWITCHVISION", 12)) {
                Count = 12;
                Key = Player->FindKeyForAlias(this, L"SwitchHeadset 3");
            } else if (!_wcsnicmp(Token, L"VISION1", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SwitchHeadset 1");
            } else if (!_wcsnicmp(Token, L"VISION2", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SwitchHeadset 2");
            } else if (!_wcsnicmp(Token, L"GADGET1", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SelectGadget 0");
            } else if (!_wcsnicmp(Token, L"GADGET2", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SelectGadget 1");
            } else if (!_wcsnicmp(Token, L"GADGET3", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SelectGadget 2");
            } else if (!_wcsnicmp(Token, L"GADGET4", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"SelectGadget 3");
            } else if (!_wcsnicmp(Token, L"NEXTGADGET", 10)) {
                Count = 10;
                Key = Player->FindKeyForAlias(this, L"AliasNextItem");
            } else if (!_wcsnicmp(Token, L"PREVIOUSGADGET", 14)) {
                Count = 14;
                Key = Player->FindKeyForAlias(this, L"AliasPrevItem");
            } else if (!_wcsnicmp(Token, L"ACTION1", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"Roll | GadLaserSwitch");
            } else if (!_wcsnicmp(Token, L"ACTION2", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"FireMode | GadTorcheSwitch");
            } else if (!_wcsnicmp(Token, L"COOP", 4)) {
                Count = 4;
                Key = Player->FindKeyForAlias(this, L"PerformCoopMvt");
            } else if (!_wcsnicmp(Token, L"BTW", 3)) {
                Count = 3;
                Key = Player->FindKeyForAlias(this, L"Btw");
            } else if (!_wcsnicmp(Token, L"BINOCULARS", 10)) {
                Count = 10;
                Key = Player->FindKeyForAlias(this, L"SwitchBinocularVision");
            } else if (!_wcsnicmp(Token, L"RELOAD", 6)) {
                Count = 6;
                Key = Player->FindKeyForAlias(this, L"Reload");
            } else if (!_wcsnicmp(Token, L"FIRERATE", 8)) {
                Count = 8;
                Key = Player->FindKeyForAlias(this, L"ROF");
            } else if (!_wcsnicmp(Token, L"LASER", 5)) {
                Count = 5;
                Key = Player->FindKeyForAlias(this, L"SwitchLaser");
            } else if (!_wcsnicmp(Token, L"CAMERA", 6)) {
                Count = 6;
                Key = Player->FindKeyForAlias(this, L"PrevStickyCam");
            } else if (!_wcsnicmp(Token, L"ZOOMIN", 6)) {
                Count = 6;
                Key = Player->FindKeyForAlias(this, L"ZoomIn");
            } else if (!_wcsnicmp(Token, L"ZOOMOUT", 7)) {
                Count = 7;
                Key = Player->FindKeyForAlias(this, L"ZoomOut");
            } else if (!_wcsnicmp(Token, L"ER", 2)) {
                Count = 2;
                Key = Player->FindKeyForAlias(this, L"SwitchEnhancedReality");
            } else if (!_wcsnicmp(Token, L"HUD", 3)) {
                Count = 3;
                Key = Player->FindKeyForAlias(this, L"DisplayHud");
            } else if (!_wcsnicmp(Token, L"INGAMEMENU", 10)) {
                Count = 10;
                Key = Player->FindKeyForAlias(this, L"ShowMenu");
            }
            if (Key != -1) {
                appSprintf(Buffer, L"[%s]", *Player->Input->Keys->Names[Key]);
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

// UCanvas::DrawTextJustified, 0x102e40. The body follows retail; it is here for its register
// convention and is not itself a match.
void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
    const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    _vsnwprintf(Text, 4096, Format, (char *)(&Format + 1));
    if (wcschr(Text, '\\'))
        ReplaceTextTokens(Text);
    CurX = 0.f;
    CurY = 0.f;
    INT XL, YL;
    StrLen(Font, 1.f, 1.f, XL, YL, Text);
    FLOAT Y = (Y2 - Y1) * 0.5f - YL / 2;
    CurY = Y;
    UBOOL bCoded = Justification > 9;
    if (bCoded)
        Justification -= 10;
    if (Justification == 0)
        CurX = 0.f;
    else if (Justification == 1) {
        if (XL > X2 - X1)
            CurX = 0.f;
        else
            CurX = (X2 - X1) * 0.5f - XL / 2;
    } else if (Justification == 2)
        CurX = X2 - X1 - XL;

    INT OldClipX = (INT)ClipX;
    INT OldClipY = (INT)ClipY;
    INT OldOrgX = (INT)OrgX;
    INT OldOrgY = (INT)OrgY;
    FLOAT Width = X2 - X1;
    OrgX = X1;
    OrgY = Y1;
    ClipX = Width;
    ClipY = Y2 - Y1;
    if (Justification == 3)
        DrawTextLines(Font, 1.f, 1.f, (INT)CurX, (INT)Y, (INT)Width, bCoded, Text, 1);
    else if (bCoded)
        DrawCodedTextLine(Font, 1.f, 1.f, (INT)CurX, (INT)Y, Text, 1);
    else
        DrawGlyphLine(Font, 1.f, 1.f, (INT)CurX, (INT)Y, Text, 1);
    ClipX = (FLOAT)OldClipX;
    ClipY = (FLOAT)OldClipY;
    OrgX = (FLOAT)OldOrgX;
    OrgY = (FLOAT)OldOrgY;
}
