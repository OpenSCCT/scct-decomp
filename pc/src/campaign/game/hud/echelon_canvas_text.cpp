// echelon_canvas_text.cpp -- UECanvas: text that is broken into lines, scaled and aligned
#include "../../actor/actor.h"
#include "../../core/app_strings.h"
#include "../../core/app_text.h"
#include "../../core/compiled_out_check.h"
#include "../../canvas/ufont.h"
#include "../../script/script_frame.h"
#include "echelon_canvas_methods.h"

// Asks a font for the size of a character, as the function of canvas_text.cpp does. The name is from Versus.
static void GetCharSize(UFont *Font, TCHAR InCh, INT &Width, INT &Height)
{
    Width = 0;
    Height = 0;
    INT Ch = Font->RemapChar(InCh);
    INT Page = Ch / Font->CharactersPerPage;
    INT Index = Ch - Page * Font->CharactersPerPage;
    if (Page < Font->Pages.Num() && Index < Font->Pages(Page).Characters.Num()) {
        FFontCharacter &Char = Font->Pages(Page).Characters(Index);
        Width = Char.USize;
        Height = Char.VSize;
    }
}

// UECanvas::GetNbLines (0x3331f0): how many lines a text takes. "\n" in the text ends a line too.
INT UECanvasMethods::GetNbLines(const TCHAR *Text, FLOAT fScale)
{
    INT Lines = 0;
    do {
        INT Break = 0;
        INT LineWidth = (INT)CurX;
        UBOOL FoundWord = 0;
        UBOOL bNewLine = 0;
        for (INT i = 0; Text[i] && Text[i] != '\n' && !bNewLine;) {
            if (Text[i] == '\\' && Text[i + 1] == 'n')
                bNewLine = 1;
            else {
                INT Width, Height;
                GetCharSize(Font, Text[i], Width, Height);
                LineWidth += (INT)((Width + SpaceX) * fScale);
                if (LineWidth > ClipX)
                    break;
                i++;
            }
            UBOOL AtBoundary = Text[i] == ' ' || Text[i] == '\n' || !Text[i] || bNewLine;
            if (AtBoundary || !FoundWord) {
                Break = i;
                FoundWord = FoundWord || AtBoundary;
            }
        }
        Lines++;
        if (Text[Break] == '\n' || bNewLine)
            Break++;
        if (Break == 0)
            break;
        Text += Break;
        CurX = 0.0f;
        if (bNewLine)
            Text++;
        while (*Text == ' ')
            Text++;
    } while (*Text);
    return Lines;
}

// UECanvas::GetLine (0x333780): one line of a text; the first has the number 1.
FString UECanvasMethods::GetLine(const TCHAR *Text, INT iLine, FLOAT fScale)
{
    if (ClipX < 0.0f || ClipY < 0.0f || iLine < 1)
        return FString(L"");
    FString Line(L"");
    INT iCurrent = 0;
    INT X = (INT)CurX;
    do {
        INT LineWidth = X;
        INT Break = 0;
        UBOOL FoundWord = 0;
        UBOOL bNewLine = 0;
        for (INT i = 0; Text[i] && Text[i] != '\n' && !bNewLine;) {
            if (Text[i] == '\\' && Text[i + 1] == 'n')
                bNewLine = 1;
            INT Width, Height;
            GetCharSize(Font, Text[i], Width, Height);
            if (!bNewLine) {
                LineWidth += (INT)(Width * fScale + SpaceX);
                if (LineWidth > ClipX)
                    break;
                i++;
            }
            UBOOL AtBoundary = Text[i] == ' ' || Text[i] == '\n' || !Text[i] || bNewLine;
            if (AtBoundary || !FoundWord) {
                Break = i;
                FoundWord = FoundWord || AtBoundary;
            }
        }
        iCurrent++;
        if (iCurrent == iLine) {
            Line = FString::Printf(L"%s", Text);
            return Line.Left(Break);
        }
        if (Text[Break] == '\n' || bNewLine)
            Break++;
        if (Break == 0)
            break;
        Text += Break;
        if (bNewLine)
            Text++;
        while (*Text == ' ')
            Text++;
    } while (*Text);
    return Line;
}

// UECanvas::execLocalizeStr (0x3333d0): a text of the display in the language of the player.
void UECanvas::execLocalizeStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Key);
    P_FINISH;
    *(FString *)Result = Localize(L"HUD", *Key, L"Localization\\HUD", 0, 0, 1);
}

// UECanvas::execGetNbStringLines (0x3334f0): how many lines a text takes.
void UECanvas::execGetNbStringLines(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_FLOAT_OPTX(fScale, 1.0f);
    P_FINISH;
    *(INT *)Result = ((UECanvasMethods *)this)->GetNbLines(*Text, fScale);
}

// UECanvas::execDrawScaleText (0x3335e0): draws a text. It reads the scale and ignores it.
void UECanvas::execDrawScaleText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_FLOAT_REF(fScale);
    P_GET_UBOOL_OPTX(CR, 1);
    P_FINISH;
    if (!Font) {
        Stack.Logf(L"DrawText: No font");
        return;
    }
    INT XL = 0, YL = 0;
    if (Style != STY_None)
        WrappedPrint(this, Style, XL, YL, Font, bCenter, *Text);
    CurX += XL;
    CurYL = Max(CurYL, (FLOAT)YL);
    if (CR) {
        CurX = 0.0f;
        CurY += CurYL;
        CurYL = 0.0f;
    }
}

// UECanvas::DrawAlignedText (0x333a40): draws the lines of a text to the right of the pen, to its left or around it.
void UECanvasMethods::DrawAlignedText(const TCHAR *Text, ETextAligned eAligned, FLOAT fScale, FLOAT fSpacing)
{
    FString Line;
    check(Text);
    FLOAT OldClipX = ClipX;
    FLOAT OldClipY = ClipY;
    FLOAT OldOrgX = OrgX;
    FLOAT OldOrgY = OrgY;
    FLOAT XL, YL;
    INT iNbLines;
    INT i;
    switch (eAligned) {
    case TXT_CENTER:
        SetOrigin(CurX - ClipX * 0.5f, CurY);
        SetPos(0.0f, 0.0f);
        iNbLines = GetNbLines(Text, fScale);
        for (i = 0; i < iNbLines; i++) {
            Line = GetLine(Text, i + 1, fScale);
            TextSize(*Line, XL, YL);
            SetPos(ClipX * 0.5f - XL * fScale * 0.5f, i * YL * fSpacing);
            DrawText(*Line, 1);
        }
        break;
    case TXT_RIGHT:
        if (CurX > OrgX) {
            SetClip(CurX - OrgX, ClipY);
            SetOrigin((INT)OrgX, (INT)CurY);
            SetPos(0.0f, 0.0f);
            iNbLines = GetNbLines(Text, fScale);
            for (i = 0; i < iNbLines; i++) {
                Line = GetLine(Text, i + 1, fScale);
                TextSize(*Line, XL, YL);
                SetPos((INT)(ClipX - XL * fScale), (INT)(i * YL * fSpacing));
                DrawText(*Line, 1);
            }
        }
        break;
    case TXT_LEFT:
        SetOrigin((INT)CurX, (INT)CurY);
        SetPos(0.0f, 0.0f);
        iNbLines = GetNbLines(Text, fScale);
        TextSize(L"T", XL, YL);
        for (i = 0; i < iNbLines; i++) {
            Line = GetLine(Text, i + 1, fScale);
            SetPos(0.0f, (INT)(i * YL * fSpacing));
            DrawText(*Line, 1);
        }
        break;
    }
    SetClip(OldClipX, OldClipY);
    SetOrigin(OldOrgX, OldOrgY);
}

// UECanvas::execGetStringAtPos (0x333e70): one line of a text.
void UECanvas::execGetStringAtPos(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_INT(iLine);
    P_GET_FLOAT_OPTX(fScale, 1.0f);
    P_FINISH;
    *(FString *)Result = ((UECanvasMethods *)this)->GetLine(*Text, iLine, fScale);
}

// UECanvas::execDrawTextAligned (0x3348d0): draws a text to the right of the pen, to its left or around it.
void UECanvas::execDrawTextAligned(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_BYTE(eAligned);
    P_GET_FLOAT_OPTX(fScale, 1.0f);
    P_GET_FLOAT_OPTX(fSpacing, 1.0f);
    P_FINISH;
    ((UECanvasMethods *)this)->DrawAlignedText(*Text, (ETextAligned)eAligned, fScale, fSpacing);
}
