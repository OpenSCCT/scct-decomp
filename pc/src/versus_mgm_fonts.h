// versus_mgm_fonts.h -- the fonts of the Magma library
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_FONTS_H
#define VERSUS_MGM_FONTS_H

#include "versus_mgm_counted.h"
#include "versus_mgm_visitor.h"

// A file the host of the library opens.
class MgmStream {
public:
    virtual ~MgmStream() {}
    virtual bool Open(const char *Path);
    virtual void Close();
    virtual void Read(void *Buffer, INT Bytes);
    virtual INT GetSize();
};

// What the program around the library supplies.
class MgmHost {
public:
    virtual ~MgmHost() {}
    virtual MgmStream *CreateStream();
};

MgmHost *GetMgmHost();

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

// Where a character stands in the font's pages. The whole part of U1 is the page.
struct MgmGlyph {
    _WORD Character;                            // 0x00
    BYTE Width;                                 // 0x02
    BYTE Height;                                // 0x03
    signed char OffsetX;                        // 0x04
    signed char OffsetY;                        // 0x05
    BYTE Advance;                               // 0x06
    FLOAT U1, V1, U2, V2;                       // 0x08
};

// Pages of 256 glyph indices.
class MgmCharacterMap {
public:
    MgmCharacterMap();
    ~MgmCharacterMap();

    _WORD GetGlyph(TCHAR Character);
    void AllocatePage(BYTE Page);
    void SetGlyph(_WORD Character, _WORD Glyph, BYTE bDefault);

    _WORD *Pages[256];
    _WORD DefaultGlyph;
};

// The four margins a font adds to a glyph.
struct MgmGlyphMargins {
    MgmGlyphMargins() : Left(0), Right(0), Top(0), Bottom(0) {}

    BYTE Left, Right, Top, Bottom;
};

// A font without glyphs of its own, shared by reference. Vtable at VA 0x10bf1ce8.
class MgmFontBase : public MgmReferenceCounted {
public:
    MgmFontBase();
    virtual ~MgmFontBase() {}
    virtual bool Load(const char *Folder, const char *InName, MgmPackage *Package) = 0;
    virtual void DrawText(const TCHAR *Text, INT X, INT Y, const MgmTextStyle &Style,
        FLOAT SpaceWidth, INT Length, bool bShadow) = 0;
    virtual void Prepare(TCHAR *Text) = 0;
    virtual INT GetCharacterWidth(TCHAR Character) = 0;
    virtual INT GetLineWidth(const TCHAR *Text) = 0;
    virtual bool IsScalable() = 0;
    virtual INT GetType() const = 0;
    virtual void Accept(MgmVisitor &Visitor);

    // The width of a line drawn in a scale.
    FLOAT GetScaledWidth(const TCHAR *Text, FLOAT Spacing, FLOAT Scale, INT Length, _WORD Spaces,
        FLOAT SpaceWidth)
    {
        return GetLineWidth(Text) * Scale + (Length - 1) * Spacing + Spaces * SpaceWidth + 0.5f;
    }
    void SetName(const char *InName);
    void SetSize(BYTE Size, const MgmGlyphMargins &InMargins);

    char Name[0x40];                            // 0x08
    BYTE unk_48;
    BYTE LineHeight;                            // 0x49
    MgmGlyphMargins Margins;                    // 0x4a
};

// A font with a table of glyphs. Vtable at VA 0x10bf1cc4.
class MgmGlyphFont : public MgmFontBase {
public:
    MgmGlyphFont();
    virtual ~MgmGlyphFont();

    _WORD GlyphCount;                           // 0x50
    MgmGlyph *Glyphs;                           // 0x54
    MgmCharacterMap Characters;                 // 0x58
    FLOAT UnderlineOffset;                      // 0x45c
    FLOAT UnderlineThickness;                   // 0x460
};

// A font whose glyphs were drawn into texture pages. 0x478 bytes; vtable at VA 0x10bf0e14.
class MgmFont : public MgmGlyphFont {
public:
    MgmFont();
    virtual ~MgmFont();
    virtual bool Load(const char *Folder, const char *InName, MgmPackage *Package);
    virtual INT GetCharacterWidth(TCHAR Character);
    virtual INT GetLineWidth(const TCHAR *Text);
    virtual bool IsScalable();
    virtual INT GetType() const;
    virtual void Accept(MgmVisitor &Visitor);
    virtual bool CreateTextures();
    virtual bool LoadPages(const char *Folder, MgmPackage *Package);

    bool LoadPageImages(const char *Folder);
    bool Read(MgmStream *Stream, INT &Version);
    void ReleasePageData();

    INT Format;                                 // 0x464, from the library's name table 15
    _WORD *PageWidths;                          // 0x468
    _WORD *PageHeights;                         // 0x46c
    BYTE PageCount;                             // 0x470
    BYTE **PageData;                            // 0x474
};

// A font the program draws itself. A menu file gives it a size, margins and an offset.
class MgmExternalFont : public MgmFontBase {
public:
    virtual void Accept(MgmVisitor &Visitor);

    INT OffsetY;                                // 0x50
};

#endif
