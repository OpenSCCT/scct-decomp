// ucanvas.h -- UCanvas, what the script draws the screen with
//
// The member names are those of the script class. The virtual functions carry the names of the natives that
// call them, or of the Versus twin; the others are invented.
#ifndef CAMPAIGN_CANVAS_UCANVAS_H
#define CAMPAIGN_CANVAS_UCANVAS_H

#include "../core/containers.h"
#include "../engine/viewport.h"
#include "../materials/material.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../render/render_device.h"
#include "../script/script_frame.h"
#include "ufont.h"

class FCanvasUtil;

struct BINK;
typedef BINK *HBINK;

// Told when the video of a canvas has ended. The names are invented.
class FVideoFunctor {
public:
    virtual void Ended(UBOOL Looped);
};

// Engine.Canvas: 0xa0 bytes, 45 virtual functions
class UCanvas : public UObject {
public:
    virtual ~UCanvas() { ConditionalDestroy(); }
    virtual void Init(UViewport *InViewport);                                                       // 24
    virtual void Update();                                                                          // 25
    virtual void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
                          FLOAT UL, FLOAT VL, FLOAT Z, FPlane Color, FPlane Fog);                   // 26
    virtual void DrawIcon(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XSize, FLOAT YSize, FLOAT Z,
                          FPlane Color, FPlane Fog);                                                // 27
    virtual void DrawPattern(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT Scale,
                             FLOAT OrgX, FLOAT OrgY, FLOAT Z, FPlane Color, FPlane Fog);            // 28
    virtual void __cdecl WrappedStrLenf(UFont *Font, INT &XL, INT &YL, const TCHAR *Format, ...);   // 29
    virtual void __cdecl WrappedPrintf(UFont *Font, UBOOL Center, const TCHAR *Format, ...);        // 30
    virtual void SetClip(FLOAT InClipX, FLOAT InClipY);                                             // 31
    virtual void SetRegion(INT X, INT Y, INT XL, INT YL);                                           // 32
    virtual void VideoOpen(FString &Name, INT Option1, INT Option2, INT Option3, INT Option4);      // 33
    virtual void VideoClose();                                                                      // 34
    virtual void VideoGotoFrame(INT Frame);                                                         // 35
    virtual void VideoPlay(INT PosX, INT PosY, UBOOL Centered);                                     // 36
    virtual void VideoStop(INT Option);                                                             // 37
    virtual void SetVideoFunctor(FVideoFunctor *Functor);                                           // 38
    virtual FVideoFunctor *GetVideoFunctor();                                                       // 39
    virtual void SetPos(FLOAT X, FLOAT Y);                                                          // 40
    virtual void SetOrigin(FLOAT X, FLOAT Y);                                                       // 41
    virtual void SetDrawColor(BYTE R, BYTE G, BYTE B, BYTE A);                                      // 42
    virtual void DrawText(const TCHAR *Text, UBOOL CarriageReturn);                                 // 43
    virtual void TextSize(const TCHAR *Text, FLOAT &XL, FLOAT &YL);                                 // 44

    void eventReset();                      // 0x148b80

    UFont      *ETextFont;                  // 0x28
    UFont      *ETitleFont;                 // 0x2c
    UBOOL       bDrawTile;                  // 0x30, a bool in the script
    UFont      *Font;                       // 0x34
    FLOAT       SpaceX, SpaceY;             // 0x38
    FLOAT       OrgX, OrgY;                 // 0x40
    FLOAT       ClipX, ClipY;               // 0x48
    FLOAT       CurX, CurY;                 // 0x50
    FLOAT       Z;                          // 0x58
    BYTE        Style;                      // 0x5c
    FLOAT       CurYL;                      // 0x60
    FColor      DrawColor;                  // 0x64
    BITFIELD    bCenter : 1;                // 0x68
    BITFIELD    bNoSmooth : 1;
    INT         SizeX, SizeY;               // 0x6c
    UFont      *SmallFont;                  // 0x74
    UFont      *MedFont;                    // 0x78
    UViewport  *Viewport;                   // 0x7c
    FCanvasUtil *CanvasUtil;                // 0x80, padding_canvas in the script
    HBINK       m_hBink;                    // 0x84
    UBOOL       m_bPlaying;                 // 0x88, a bool in the script
    INT         m_iPosX, m_iPosY;           // 0x8c
    UBOOL       m_bLoopVideo;               // 0x94, a bool in the script
    INT         m_bLoopAtLastFrame;         // 0x98
    FVideoFunctor *m_pVideoFunctor;         // 0x9c, an int in the script

    DECLARE_NATIVE(execStrLen)
    DECLARE_NATIVE(execDrawTile)
    DECLARE_NATIVE(execDrawActor)
    DECLARE_NATIVE(execDrawTileClipped)
    DECLARE_NATIVE(execDrawTextClipped)
    DECLARE_NATIVE(execDrawPortal)
    DECLARE_NATIVE(execVideoOpen)
    DECLARE_NATIVE(execVideoStop)
    DECLARE_NATIVE(execSetDrawColor)
    DECLARE_NATIVE(execDrawText)
    DECLARE_NATIVE(execTextSize)

    DECLARE_LAZY_CLASS(UCanvas)
};

// Draws a text in lines, or measures it when Style is 0. The names of both functions are from Versus.
void WrappedPrint(UCanvas *Canvas, INT Style, INT &XL, INT &YL, UFont *Font, UBOOL Center,
                  const TCHAR *Text);                                                       // 0x14ae70
// Draws one line of text and returns its width. HotKeys: '&' underlines the next character.
INT DrawString(UCanvas *Canvas, UFont *Font, INT StartX, INT StartY, const TCHAR *Text, FPlane Color,
               UBOOL Clip, UBOOL HotKeys, UBOOL Option1, UBOOL Option2);                    // 0x14a9b0

#endif // CAMPAIGN_CANVAS_UCANVAS_H
