// versus_mgm_text.h -- the text content of the Magma menu library
#ifndef VERSUS_MGM_TEXT_H
#define VERSUS_MGM_TEXT_H

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Class and member names are invented, except where the .mgm reader looks for an attribute of
// the same name.

// The Magma library's heap: the engine allocator with its default tag.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >
    MagmaWideString;

class MgmVisitor;

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}

    INT GetWidth() const { return Right - Left; }

    short Left, Right, Top, Bottom;
};

// The animated state of one element.
class MgmKeyframe {
public:
    virtual ~MgmKeyframe() {}

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmImageRegion Region;
};

// The state of a text. The spacing between characters is in thousandths of the line height.
class MgmTextKeyframe : public MgmRectKeyframe {
public:
    MgmTextKeyframe();

    DWORD Color;
    DWORD ShadowColor;
    FLOAT Size;
    signed char ShadowX;
    signed char ShadowY;
    INT LineSpacing;
    INT CharacterSpacing;
    FLOAT ScrollLines;
    INT ScrollOffset;
};

// The four color components of a draw call.
class FMagmaColor {
public:
    FMagmaColor() {}
    FMagmaColor(DWORD Color);
    operator DWORD() const;
    FMagmaColor &operator*=(const FMagmaColor &Other)
    {
        B *= Other.B;
        G *= Other.G;
        R *= Other.R;
        A *= Other.A;
        return *this;
    }

    FLOAT B, G, R, A;
};

// The state pages draw with: stacks of positions and colors, and what a link draws in place of
// an element's own text.
class MgmRenderState {
public:
    void Combine(MgmKeyframe &Result, const MgmKeyframe *Keyframe);
    void PushColor()
    {
        ++ColorCount;
        Colors[ColorCount] = Colors[ColorCount - 1];
    }
    void MultiplyColor(const FMagmaColor &Color) { Colors[ColorCount] *= Color; }
    short GetCanvasHeight() const { return CanvasHeight; }
    const FMagmaColor &GetColor() const { return Colors[ColorCount]; }
    void PopColor() { --ColorCount; }

    BYTE unk_00[0xa4];
    const wchar_t *TextOverride;
    INT ImageOverride;
    short CanvasWidth;
    short CanvasHeight;
    BYTE ColorCount;
    FMagmaColor Colors[10];
};

extern MgmRenderState *GMgmRenderState;

// How a font draws a run of characters.
struct MgmTextStyle {
    MgmTextStyle(FLOAT InScale, DWORD InColor, bool Bold, bool Italics, bool Underlined,
        FLOAT InSpacing)
        : Scale(InScale), Color(InColor), Spacing(InSpacing), bBold(Bold),
          bItalics(Italics), bUnderlined(Underlined)
    {
    }

    FLOAT Scale;
    DWORD Color;
    FLOAT Spacing;
    BYTE bBold : 1;
    BYTE bItalics : 1;
    BYTE bUnderlined : 1;
};

// A font, as a text uses it.
class MgmFont {
public:
    virtual ~MgmFont();
    virtual void VirtualSlot1();
    virtual void DrawText(const wchar_t *Text, INT X, INT Y, const MgmTextStyle &Style,
        FLOAT SpaceWidth, INT Length, INT Shadow);
    virtual void Prepare(const wchar_t *Text);
    virtual INT GetCharacterWidth(wchar_t Character);
    virtual INT GetLineWidth(const wchar_t *Text);
    virtual bool IsScalable();

    BYTE unk_04[0x49 - 4];
    BYTE LineHeight;
};

// Told of a text as it is drawn, so that it can change the keyframe of each line.
class MgmTextObserver {
public:
    virtual void BeginText(MgmTextKeyframe &Key);
    virtual void BeginParagraph(MgmTextKeyframe &Key);
    virtual void BeginLine(MgmTextKeyframe &Key);
};

enum EMgmTextAlignment {
    MGMALIGN_Left = 0,
    MGMALIGN_Center = 1,
    MGMALIGN_Justified = 3
};

// What a child of an area shows.
class MgmContent {
public:
    MgmContent() : Keyframe(0) {}
    virtual ~MgmContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmKeyframe *Keyframe;
};

class MgmText : public MgmContent {
public:
    MgmText();
    virtual ~MgmText();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmTextKeyframe *GetKeyframe() const { return static_cast<MgmTextKeyframe *>(Keyframe); }
    FLOAT GetScale();
    FLOAT GetSpacing();
    INT GetIndent(const wchar_t *Line);
    INT CountLines(const MagmaWideString &String);
    FLOAT GetSpaceWidth(const MagmaWideString &String, INT Index);
    INT Wrap(MagmaWideString &String);
    INT Shorten(MagmaWideString &String);
    void Measure(MgmImageRegion &Bounds);

    MgmFont *Font;
    const wchar_t *Text;
    INT Alignment : 3;
    BYTE bBold : 1;
    BYTE bUnderlined : 1;
    BYTE bItalics : 1;
    BYTE bWrapping : 1;
    BYTE bClipping : 1;
    BYTE bEllipsis : 1;
    BYTE bAutoSized : 1;
    BYTE bDrewLastLine : 1;
    BYTE bOverflowed : 1;
    BYTE bNamedText : 1;
    MgmTextObserver *Observer;
};

INT GetLineLength(const wchar_t *Text, INT Line);

#endif
