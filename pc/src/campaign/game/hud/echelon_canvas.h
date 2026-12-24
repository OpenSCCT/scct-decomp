// echelon_canvas.h -- UECanvas
#ifndef CAMPAIGN_GAME_HUD_ECHELON_CANVAS_H
#define CAMPAIGN_GAME_HUD_ECHELON_CANVAS_H


enum EPortalTarget {
    CBUFFER,
    TEX_0,
};

enum EPortalTextureEffect {
    E_None,
    E_Fuzzy_Anim,
    E_Fish_Eye_Lens,
};

enum ETextAligned {
    TXT_LEFT,
    TXT_RIGHT,
    TXT_CENTER,
};

class UETextureManager;

// Echelon.ECanvas: 0xb0 bytes, 45 virtual functions
class UECanvas : public UCanvas {
public:
    FColor Black;
    FColor White;
    FColor TextBlack;
    FColor TextGreen;

    virtual ~UECanvas() { ConditionalDestroy(); }

    // What the two natives of the same names call.
    void DrawLine(INT X, INT Y, INT XL, INT YL, const FColor &InColor, INT Alpha,
                  UETextureManager *Textures);                                                     // 0x332090
    void DrawRectangle(INT X, INT Y, INT XL, INT YL, INT Thickness, const FColor &Color, INT Alpha,
                       UETextureManager *Textures);                                                // 0x332110

    // Functions that scripts call.
    void execBeginScene(FFrame &Stack, void *const Result);
    void execDrawPlayerPortal(FFrame &Stack, void *const Result);
    void execDrawCameraPortal(FFrame &Stack, void *const Result);
    void execDrawScaleText(FFrame &Stack, void *const Result);
    void execSetRenderState(FFrame &Stack, void *const Result);
    void execDrawActorPortal(FFrame &Stack, void *const Result);
    void execCreateDepthMask(FFrame &Stack, void *const Result);
    void execSetRenderTarget(FFrame &Stack, void *const Result);
    void execDrawPortalTexture(FFrame &Stack, void *const Result);
    void execDraw3DLine(FFrame &Stack, void *const Result);
    void execGetNbStringLines(FFrame &Stack, void *const Result);
    void execGetStringAtPos(FFrame &Stack, void *const Result);
    void execDrawLine(FFrame &Stack, void *const Result);
    void execDrawRectangle(FFrame &Stack, void *const Result);
    void execDrawTextAligned(FFrame &Stack, void *const Result);
    void execLocalizeStr(FFrame &Stack, void *const Result);
    void execViewportSizeX(FFrame &Stack, void *const Result);
    void execViewportSizeY(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(UECanvas, L"Echelon")
};

#endif // CAMPAIGN_GAME_HUD_ECHELON_CANVAS_H
