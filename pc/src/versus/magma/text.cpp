// text.cpp -- layout of the text content of the Magma menu library
#include <wchar.h>
#include <string.h>
#include "heap.h"
#include "contents.h"
#include "draw_state.h"
#include "fonts.h"
#include "../../unreal_types.h"

// Class and member names are invented.

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);

#define Max(A, B) ((A) > (B) ? (A) : (B))

// std::basic_string<wchar_t> over the Magma allocator: every member, among them _Copy.
template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;

// MgmText::~MgmText
MgmText::~MgmText()
{
}

// MgmText::GetScale
FLOAT MgmText::GetScale() const
{
    if (Font && Font->IsScalable()) {
        INT LineHeight = Font->LineHeight;
        FLOAT Height = GetKeyframe()->Height;
        return Height / LineHeight;
    }
    return 1.0f;
}

// MgmText::GetSpacing
FLOAT MgmText::GetSpacing() const
{
    if (Font) {
        INT LineHeight = Font->LineHeight;
        INT Spacing = GetKeyframe()->Tracking;
        return GetScale() * Spacing * LineHeight * 0.001f;
    }
    return 0.0f;
}

// MgmText::GetIndent: how far one line starts from the left of the text.
INT MgmText::GetIndent(const TCHAR *Line) const
{
    if (Font && Alignment != MGMALIGN_Left && Alignment != MGMALIGN_Justified) {
        MgmTextKeyframe *Key = GetKeyframe();
        INT Width = Font->GetLineWidth(Line) * GetScale()
            + (GetLineLength(Line, 0) - 1) * GetSpacing();
        if (bAutoSized)
            return -(Alignment == MGMALIGN_Center ? Width / 2 : Width);
        if (Alignment == MGMALIGN_Center)
            return (Key->Region.GetWidth() - Width) / 2;
        return Key->Region.GetWidth() - Width;
    }
    return 0;
}

// MgmText::ClearText
void MgmText::ClearText()
{
    if (Text && !bNamedText)
        Text = 0;
}

// MgmText::MgmText
MgmText::MgmText()
    : Font(0), Text(0), Alignment(MGMALIGN_Left), bBold(0), bUnderlined(0), bItalics(0),
      bWrapping(0), bClipping(0), bEllipsis(0), bAutoSized(0), bDrewLastLine(0), bOverflowed(0),
      bNamedText(0), Observer(0)
{
    Keyframe = new MgmTextKeyframe;
}

// MgmText::CountLines
INT MgmText::CountLines(const MagmaWideString &String) const
{
    INT Count = 1;
    for (const wchar_t *Character = String.c_str(); *Character; ++Character) {
        if (*Character == '\n')
            ++Count;
    }
    return Count;
}

// MgmText::GetSpaceWidth: what each space of a justified line is widened by.
FLOAT MgmText::GetSpaceWidth(const MagmaWideString &String, INT Index)
{
    FLOAT Scale = GetScale();
    FLOAT Spacing = GetSpacing();
    INT Width = 0;
    INT Spaces = 0;
    INT Start = Index;
    while (String[Index]) {
        if (String[Index] == ' ')
            ++Spaces;
        if (String[Index] == '\n')
            return 0.0f;
        if (String[Index] == 1)
            break;
        Width += Font->GetCharacterWidth(String[Index]);
        ++Index;
    }
    if (Spaces) {
        MgmImageRegion Bounds;
        GetBounds(Bounds);
        return (Bounds.GetWidth() - (Width * Scale + (Index - Start) * Spacing)) / Spaces;
    }
    return 0.0f;
}

// MgmText::Wrap: breaks the lines that are wider than the text and returns their number.
INT MgmText::Wrap(MagmaWideString &String) const
{
    INT Width = GetKeyframe()->Region.GetWidth();
    INT Lines = 1;
    FLOAT Scale = GetScale();
    FLOAT Spacing = GetSpacing();
    INT i = 0;
    INT LineStart = 0;
    INT LineWidth = 0;
    INT LastSpace = -1;
    while (String[i]) {
        if (String[i] == '\n') {
            LineStart = i + 1;
            LineWidth = 0;
            LastSpace = -1;
            ++Lines;
        } else {
            LineWidth += Font->GetCharacterWidth(String[i]);
            if (LineWidth * Scale + (i - LineStart) * Spacing > Width) {
                if (String[i] == ' ') {
                    String[i] = '\n';
                    LineStart = i + 1;
                } else if (LastSpace > LineStart) {
                    String[LastSpace] = '\n';
                    LineStart = LastSpace + 1;
                } else if (i > LineStart) {
                    String.insert(String.begin() + i, '\n');
                    LineStart = i + 1;
                } else {
                    ++i;
                    continue;
                }
                LineWidth = 0;
                LastSpace = -1;
                ++Lines;
                i = LineStart;
                continue;
            } else if (String[i] == ' ') {
                LastSpace = i;
            }
        }
        ++i;
    }
    return Lines;
}

// MgmText::Shorten: ends a text that does not fit on one line with an ellipsis.
INT MgmText::Shorten(MagmaWideString &String) const
{
    if (!Font)
        return 0;
    INT Width = GetKeyframe()->Region.GetWidth() - Font->GetLineWidth(L"...");
    FLOAT Scale = GetScale();
    FLOAT Spacing = GetSpacing();
    INT LineWidth = 0;
    INT i = 0;
    while (String[i]) {
        LineWidth += Font->GetCharacterWidth(String[i]);
        if (LineWidth * Scale + (i + 3) * Spacing > Width || String[i] == '\n') {
            String.replace(String.begin() + i, String.begin() + String.size(), L"...");
            break;
        }
        ++i;
    }
    return 1;
}

// MgmText::Measure: grows a region to hold the text. Every line after the first counts its line
// break as a character.
void MgmText::Measure(MgmImageRegion &Bounds) const
{
    MagmaWideString String;
    if (GMgmRenderState->TextOverride)
        String = GMgmRenderState->TextOverride;
    else if (Text)
        String = Text;
    else
        return;
    INT i;
    for (i = 0; String[i]; ++i) {
        if (String[i] == '|')
            String[i] = '\n';
    }
    INT Lines = 1;
    INT Width = 0;
    INT Characters = 0;
    FLOAT Scale = GetScale();
    FLOAT Spacing = GetSpacing();
    if (Font) {
        for (i = 0; String[i]; ++i) {
            if (String[i] == '\n') {
                FLOAT Right = Bounds.Right;
                FLOAT LineEnd = Bounds.Left + (Width * Scale + Characters * Spacing);
                Bounds.Right = Max(Right, LineEnd);
                ++Lines;
                Width = 0;
                Characters = 0;
            } else {
                Width += Font->GetCharacterWidth(String[i]);
            }
            ++Characters;
        }
        FLOAT Right = Bounds.Right;
        FLOAT LineEnd = Bounds.Left + (Width * Scale + Characters * Spacing);
        Bounds.Right = Max(Right, LineEnd);
        INT LineSpacing = GetKeyframe()->Leading;
        Bounds.Bottom = Bounds.Top + Lines * LineSpacing;
    }
}

// MgmText::Draw: lays the text out and draws each line, over its shadow if it has one.
void MgmText::Draw()
{
    if (!Font)
        return;
    MgmTextKeyframe Key;
    GMgmRenderState->Combine(Key, *GetKeyframe());
    MagmaWideString String;
    if (GMgmRenderState->TextOverride)
        String = GMgmRenderState->TextOverride;
    else if (Text)
        String = Text;
    else
        return;
    if (wcschr(String.c_str(), '\\'))
        String.reserve(wcslen(String.c_str()) + 200);
    Font->Prepare(const_cast<TCHAR *>(String.c_str()));
    for (INT i = 0; String[i]; ++i) {
        if (String[i] == '|')
            String[i] = '\n';
    }
    INT Lines;
    if (bEllipsis && !bAutoSized)
        Lines = Shorten(String);
    else if (bWrapping && !bAutoSized)
        Lines = Wrap(String);
    else
        Lines = CountLines(String);
    MgmPoint Position;
    INT End = 0;
    INT Line = 1;
    if (Observer)
        Observer->BeginText(Key);
    INT LineSpacing = Key.Leading;
    GMgmRenderState->PushColor();
    GMgmRenderState->MultiplyColor(FMagmaColor(Key.TextColor));
    MgmTextStyle Style(GetScale(), GMgmRenderState->GetColor(), bBold, bItalics, bUnderlined,
        GetSpacing());
    MgmTextStyle ShadowStyle = Style;
    GMgmRenderState->PopColor();
    if (Key.ShadowOffsetX || Key.ShadowOffsetY) {
        GMgmRenderState->PushColor();
        GMgmRenderState->MultiplyColor(FMagmaColor(Key.ShadowColor));
        MgmRenderState *State = GMgmRenderState;
        ShadowStyle.Color = State->GetColor();
        State->PopColor();
    }
    for (;;) {
        INT Breaks = 0;
        while (String[End] == '\n') {
            ++Line;
            ++End;
            ++Breaks;
        }
        if (!String[End])
            break;
        INT Start = End;
        while (String[End] != '\n' && String[End])
            ++End;
        FLOAT SpaceWidth = 0.0f;
        if (Alignment == MGMALIGN_Justified && Line < Lines)
            SpaceWidth = GetSpaceWidth(String, Line);
        Position.X = Key.Region.Left + GetIndent(&String[Start]);
        Position.Y = GMgmRenderState->GetCanvasHeight() - Key.Region.Top - Key.Height
            - (Line - 1) * LineSpacing + (FLOAT)LineSpacing * Lines * Key.OffsetY
            + Key.ScrollOffset;
        if (bClipping && !bAutoSized) {
            if (Position.Y > GMgmRenderState->GetCanvasHeight() - Key.Region.Top
                || Position.Y <= GMgmRenderState->GetCanvasHeight() - Key.Region.Bottom) {
                if (Position.Y < GMgmRenderState->GetCanvasHeight() - Key.Region.Bottom)
                    break;
                continue;
            }
        }
        if (Observer) {
            if (Breaks > 1)
                Observer->BeginParagraph(Key);
            else
                Observer->BeginLine(Key);
        }
        if (Key.ShadowOffsetX || Key.ShadowOffsetY) {
            // FAKEMATCH: a plain sum of the position and the shadow's offset. The bytes add the
            // position to the offset, which only the second conversion reproduces so far.
            Font->DrawText(&String[Start], Position.X + (INT)(DWORD)Key.ShadowOffsetX,
                Position.Y + (INT)(DWORD)Key.ShadowOffsetY, ShadowStyle, SpaceWidth, End - Start, true);
        }
        Font->DrawText(&String[Start], Position.X, Position.Y, Style, SpaceWidth, End - Start, false);
        bDrewLastLine = Line == Lines;
    }
    bOverflowed = Position.Y < GMgmRenderState->GetCanvasHeight()
        - (Key.Region.Bottom - Font->LineHeight * Style.Scale);
}

// MgmText::GetBounds: the region of the text, measured if it sizes itself.
MgmImageRegion &MgmText::GetBounds(MgmImageRegion &Bounds)
{
    MgmTextKeyframe *Key = GetKeyframe();
    Bounds.Left = Key->Region.Left;
    Bounds.Top = Key->Region.Top;
    if (bAutoSized) {
        Bounds.Right = Key->Region.Left;
        Bounds.Bottom = Key->Region.Top;
        Measure(Bounds);
        if (Alignment != MGMALIGN_Left && Alignment != MGMALIGN_Justified) {
            INT Offset = Alignment == MGMALIGN_Center ? Bounds.GetWidth() / 2 : Bounds.GetWidth();
            Bounds.Left -= Offset;
            Bounds.Right -= Offset;
        }
    } else {
        Bounds.Right = Key->Region.Right;
        Bounds.Bottom = Key->Region.Bottom;
    }
    return Bounds;
}

// GetLineLength: the number of characters in one line of a text. Every control character ends a
// line. The name is invented.
int GetLineLength(const wchar_t *Text, int Line)
{
    const wchar_t *Character = Text;
    int Length = 0;
    for (int i = 0; i <= Line; ++i) {
        while (*Character >= ' ') {
            if (i == Line)
                ++Length;
            ++Character;
        }
    }
    return Length;
}

// MgmWiden: a wide copy of a text.
MagmaWideString MgmWiden(const char *Text)
{
    unsigned int Length = strlen(Text);
    MagmaWideString Result(Length, 0);
    for (unsigned int i = 0; i < Length; ++i)
        Result[i] = Text[i];
    return Result;
}
