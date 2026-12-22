// versus_magma_font_draw.h -- the Magma font of the program, with what it draws through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_FONT_DRAW_H
#define VERSUS_MAGMA_FONT_DRAW_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

enum EName {
    NAME_None = 0,
    NAME_SHudTextures = 0x171,
    NAME_HUD_optimize = 0x22b,
    NAME_MN_boutons = 0x438
};

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
    FName(const FName &Other) : Index(Other.Index) {}
};

class UClass;
class UPackageMap;

class UObject {
public:
    virtual ~UObject();

    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, const TCHAR *Filename,
                                     DWORD LoadFlags, UPackageMap *Sandbox);

    BYTE unk_4[0x28];
};

class UMaterial : public UObject {
public:
    BYTE unk_2c[0x20];
};

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    // One color in all four corners (invented name).
    void DrawBlendedTile(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color, BYTE Blending, UBOOL ZWrite,
                         UBOOL AlphaTest)
    {
        DrawBlendedQuad(Points, U1, V1, U2, V2, InMaterial, Color, Color, Color, Color, Blending,
                        ZWrite, AlphaTest);
    }

    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
};

class FRenderInterface;

class UTexture : public UMaterial {
public:
    INT USize;                                  // 0x4c
    INT VSize;                                  // 0x50

    static UClass PrivateStaticClass;
};

class UCanvas : public UObject {
public:
    BYTE unk_2c[0x50];
    FCanvasUtil *pCanvasUtil;                   // 0x7c
};

class UViewport : public UObject {
public:
    BYTE unk_2c[0x3c];
    UCanvas *Canvas;                            // 0x68
    BYTE unk_6c[0xd4];
    FRenderInterface *RI;                       // 0x140
};

// The size of the screen the menus are laid out for (recorded with 0x152560).
class UnnamedViewport_152560 {
public:
    BYTE unk_00[0x2c];
    INT SizeX;                                  // 0x2c
    INT SizeY;                                  // 0x30

    FLOAT ComputeAspectScale(INT Width, INT Height);
};

struct MgmMenuSystem : public UnnamedViewport_152560 {
    BYTE unk_34[4];
    UViewport *Viewport;                        // 0x38
};
extern MgmMenuSystem *GMgmMenuSystem;

// The part of the pages' drawing state that a font reads.
class MgmRenderState {
public:
    INT GetMode() const { return Modes[Level]; }
    short GetCanvasWidth() const { return CanvasWidth; }
    short GetCanvasHeight() const { return CanvasHeight; }

    BYTE unk_00[0xac];
    short CanvasWidth;                          // 0xac
    short CanvasHeight;                         // 0xae
    BYTE unk_b0[0xa4];
    BYTE Level;                                 // 0x154
    INT Modes[10];                              // 0x158
    INT PreviousModes[10];                      // 0x180
    FLOAT Depth;                                // 0x1a8
    FLOAT SavedDepth;                           // 0x1ac
};
extern MgmRenderState *GMgmRenderState;

// How a font draws a run of characters.
struct MgmTextStyle {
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
    _WORD *Pages[256];
    _WORD DefaultGlyph;

    _WORD GetGlyph(TCHAR Character);
};

// A font whose glyphs were drawn into texture pages.
class MgmFont {
public:
    virtual ~MgmFont();
    virtual void VirtualSlot1();
    virtual void DrawText(const TCHAR *Text, INT X, INT Y, const MgmTextStyle &Style,
                          FLOAT SpaceWidth, INT Length, bool bShadow);
    virtual void Prepare(const TCHAR *Text);
    virtual INT GetCharacterWidth(TCHAR Character);
    virtual INT GetLineWidth(const TCHAR *Text);
    virtual bool IsScalable();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual bool CreateTextures();
    virtual bool LoadPages(const char *Folder, INT Set);

    // The width of a line drawn in a scale (invented name).
    FLOAT GetScaledWidth(const TCHAR *Text, FLOAT Spacing, FLOAT Scale, INT Length, _WORD Spaces,
                         FLOAT SpaceWidth)
    {
        return GetLineWidth(Text) * Scale + (Length - 1) * Spacing + Spaces * SpaceWidth + 0.5f;
    }

    BYTE unk_04[0x45];
    BYTE LineHeight;                            // 0x49
    BYTE unk_4a[6];
    _WORD GlyphCount;                           // 0x50
    MgmGlyph *Glyphs;                           // 0x54
    MgmCharacterMap Characters;                 // 0x58
    FLOAT UnderlineOffset;                      // 0x45c
    FLOAT UnderlineThickness;                   // 0x460
    INT Format;                                 // 0x464
    _WORD *PageWidths;                          // 0x468
    _WORD *PageHeights;                         // 0x46c
    BYTE PageCount;                             // 0x470
    BYTE **PageData;                            // 0x474
};

// The program's font: its pages are engine textures, and a backslash in a text names an icon.
class FMagmaFont : public MgmFont {
public:
    virtual void DrawText(const TCHAR *Text, INT X, INT Y, const MgmTextStyle &Style,
                          FLOAT SpaceWidth, INT Length, bool bShadow);
    virtual UBOOL FindIcon(TCHAR Code, INT &U, INT &V, FLOAT &XL, FLOAT &YL);

    UTexture **Textures;                        // 0x478
};

FColor ScalePackedColor(DWORD Color, FLOAT Scale);

#endif
