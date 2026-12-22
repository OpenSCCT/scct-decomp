// versus_magma_image_draw.h -- the picture a Magma page draws, with what it is drawn through
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_IMAGE_DRAW_H
#define VERSUS_MAGMA_IMAGE_DRAW_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_magma_blending.h"
#include "versus_mgm_interpolator.h"

extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)

inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }

struct MgmPoint {
    short X, Y;
    MgmPoint() : X(0), Y(0) {}
};

struct MgmImageRegion {
    short Left, Right, Top, Bottom;
    MgmImageRegion() : Left(0), Right(20), Top(20), Bottom(0) {}

    void SetPosition(const MgmPoint &Position);
    void Translate(INT DeltaX, INT DeltaY);
};

class MgmKeyframeVisitor;
class MgmPositionKeyframe;

// MGM serializes ROTATION and STATECOLOR for every keyframe.
class MgmKeyframe {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmKeyframe() {}
    virtual void Accept(MgmKeyframeVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Position) const;
    virtual void SetPosition(const MgmPoint &Position);
    virtual void SetRotation(FLOAT Value);
    virtual FLOAT GetRotation() const;

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPositionKeyframe();
    virtual void Accept(MgmKeyframeVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Out) const;
    virtual void SetPosition(const MgmPoint &In);
    MgmPoint Position;
};

class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmRectKeyframe();
    virtual void Accept(MgmKeyframeVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Position) const;
    virtual void SetPosition(const MgmPoint &Position);
    MgmImageRegion Region;
};

struct MgmAxisPair {
    FLOAT X, Y;
};

// An IMAGE keyframe stores a rotation center, tiling, offset, and four corner colors.
struct MgmImage : public MgmRectKeyframe {
    MgmImage();
    virtual void Accept(MgmKeyframeVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);

    MgmPoint RotationCenter;
    MgmAxisPair Tiling, Offset;
    DWORD Color[4];
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

class UMaterial;
class FRenderInterface;

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
};

class UCanvas {
public:
    BYTE unk_00[0x7c];
    FCanvasUtil *pCanvasUtil;                   // 0x7c
};

class UViewport {
public:
    BYTE unk_00[0x68];
    UCanvas *Canvas;                            // 0x68
    BYTE unk_6c[0x34];
    INT SizeX;                                  // 0xa0
    INT SizeY;                                  // 0xa4
    BYTE unk_a8[0x98];
    FRenderInterface *RI;                       // 0x140
};

struct MgmMenuSystem {
    BYTE unk_00[0x38];
    UViewport *Viewport;                        // 0x38
};
extern MgmMenuSystem *GMgmMenuSystem;

// Four color components.
class FMagmaColor {
public:
    FLOAT B, G, R, A;

    FMagmaColor() {}
    FMagmaColor(FLOAT InB, FLOAT InG, FLOAT InR, FLOAT InA) : B(InB), G(InG), R(InR), A(InA) {}
    FMagmaColor(DWORD Color);
    operator DWORD() const;
    FMagmaColor operator*(const FMagmaColor &Other) const;
};

// The library's image: a rectangle of a texture.
class FMagmaStreamBase {
public:
    virtual ~FMagmaStreamBase();

    FLOAT GetWidthScale();
    FLOAT GetHeightScale();
    FLOAT GetLeftScale();
    FLOAT GetTopScale();

    // From a coordinate in the image to one in the texture that holds it.
    FLOAT MapLeft(FLOAT U) { return GetLeftScale() + U; }
    FLOAT MapTop(FLOAT V) { return GetTopScale() + V; }
    FLOAT MapWidth(FLOAT UL) { return GetWidthScale() * UL; }
    FLOAT MapHeight(FLOAT VL) { return GetHeightScale() * VL; }

    BYTE unk_04[0x28];
};

// The program's image: the rectangle of an engine material.
class FMagmaImage : public FMagmaStreamBase {
public:
    UMaterial *Material;                        // 0x2c
};

// The state pages draw with.
class MgmRenderState {
public:
    // Takes a keyframe and moves it by the current position.
    void Apply(MgmKeyframe &Result, const MgmKeyframe &Source);

    FMagmaImage *GetImage() const { return Image; }
    const FMagmaColor &GetColor() const { return Colors[ColorCount]; }
    INT GetMode() const { return Modes[Level]; }

    BYTE unk_00[0xa8];
    FMagmaImage *Image;                         // 0xa8
    short CanvasWidth;                          // 0xac
    short CanvasHeight;                         // 0xae
    BYTE ColorCount;                            // 0xb0
    FMagmaColor Colors[10];                     // 0xb4
    BYTE Level;                                 // 0x154
    INT Modes[10];                              // 0x158
    INT PreviousModes[10];                      // 0x180
    FLOAT Depth;                                // 0x1a8
    FLOAT SavedDepth;                           // 0x1ac
};
extern MgmRenderState *GMgmRenderState;

// An image on a page.
class FMagmaImageItem {
public:
    virtual void Render();

    MgmImage *Keyframe;                         // 0x04
    FMagmaImage *Image;                         // 0x08
    INT BlendMode;                              // 0x0c
};

FColor ScalePackedColor(DWORD Color, FLOAT Scale);

#endif
