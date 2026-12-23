// versus_engine_canvas.h -- Engine.Canvas, the surface the HUD and the menus draw on
#ifndef VERSUS_ENGINE_CANVAS_H
#define VERSUS_ENGINE_CANVAS_H

// The includer brings UObject, UClass, FName and FColor. The members and the natives are those of the
// script class. DrawTile, DrawTileStretched, DrawTileStretchedScreenPercentUV, DrawTileBound,
// DrawTileScaleBound, DrawTileJustified, DrawTextJustified, WrappedPrint, WrappedPrintf,
// WrappedStrLenf, WrappedPrintTRCButton and Update are the names the editor gives these functions.
// The names of the others are ours.
struct FFrame;
class FString;
class UClass;
class UFont;
class UMaterial;
class UViewport;
class FCanvasUtil;
class AHUD;
class AMotionTrackingVision;
class APlayerController;
template <class T> class TArray;

// 0x80 bytes
class UCanvas : public UObject {
public:
    virtual ~UCanvas();

    void Init(UViewport *InViewport);
    void Update();

    // Tiles
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
        FLOAT UL, FLOAT VL, FLOAT Z, FColor Color);
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT Z,
        FColor Color);
    void DrawTileStretched(UMaterial *Material, FLOAT Left, FLOAT Top, FLOAT AWidth,
        FLOAT AHeight);
    void DrawTileStretchedScreenPercentUV(UMaterial *Material, FLOAT Left, FLOAT Top,
        FLOAT AWidth, FLOAT AHeight, FLOAT U, FLOAT V, FLOAT mW, FLOAT mH);
    void DrawTileBound(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL);
    void DrawTileScaleBound(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL);
    void DrawTileJustified(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL,
        BYTE Justification);
    void DrawRoundedTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U,
        FLOAT V, FLOAT UL, FLOAT VL);
    UMaterial *GetStyleMaterial(UMaterial *Material);
    void SetClip(INT X, INT Y, INT XL, INT YL);

    // One line of text; the results are the advances.
    INT DrawGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, const TCHAR *Text,
        UBOOL Clip);
    INT DrawCodedGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y,
        const TCHAR *Text, UBOOL Clip);
    INT DrawJustifiedLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, INT Width,
        UBOOL Coded, const TCHAR *Text, UBOOL Clip);
    void ClippedPrint(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, UBOOL Center, const TCHAR *Text);
    void StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text);

    // Text of several lines
    void WrappedStrLen(UFont *InFont, INT &XL, INT &YL, FLOAT ScaleX, FLOAT ScaleY,
        const TCHAR *Text);
    void WrappedPrint(UBOOL Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
        UBOOL Center, TCHAR *Text);
    void WrappedPrintTRCButton(UBOOL Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX,
        FLOAT ScaleY, UBOOL Center, const TCHAR *Text);
    void __cdecl WrappedStrLenf(UFont *InFont, INT &XL, INT &YL, const TCHAR *Format, ...);
    void __cdecl WrappedPrintf(UFont *InFont, UBOOL Center, const TCHAR *Format, ...);
    void __cdecl WrappedPrintf(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, UBOOL Center,
        const TCHAR *Format, ...);
    void __cdecl DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
        const TCHAR *Format, ...);
    void WrapStringToArray(const TCHAR *Text, TArray<FString> *OutArray, FLOAT Width,
        UFont *InFont, TCHAR EOL);

    // Text with codes for the controller's buttons and words for the player's keys
    UBOOL GetButtonPicture(TCHAR Code, INT &U, INT &V);
    void ReplaceTextTokens(TCHAR *Text);
    INT FindKeyForBinding(const TCHAR *Binding, APlayerController *PC);

    void RenderMotionTracking(AHUD *HUD, AMotionTrackingVision *Vision, FLOAT TimeSeconds);

    void execStrLen(FFrame &Stack, void *const Result);
    void execDrawText(FFrame &Stack, void *const Result);
    void execDrawTextTRC(FFrame &Stack, void *const Result);
    void execDrawTextStretched(FFrame &Stack, void *const Result);
    void execDrawTextClipped(FFrame &Stack, void *const Result);
    void execDrawTextJustified(FFrame &Stack, void *const Result);
    void execTextSize(FFrame &Stack, void *const Result);
    void execDrawTile(FFrame &Stack, void *const Result);
    void execDrawTileClipped(FFrame &Stack, void *const Result);
    void execDrawTileStretchedScreenPercentUV(FFrame &Stack, void *const Result);
    void execDrawPortal(FFrame &Stack, void *const Result);
    void execWrapStringToArray(FFrame &Stack, void *const Result);
    void execRenderMotionTracking(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UFont *Font;
    FLOAT OrgX;
    FLOAT OrgY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT CurX;
    FLOAT CurY;
    FLOAT Z;
    BYTE Style;
    FLOAT CurYL;
    FColor DrawColor;
    BITFIELD bCenter : 1;
    BITFIELD bNoSmooth : 1;
    INT SizeX;
    INT SizeY;
    UFont *TinyFont;
    UFont *SmallFont;
    UFont *MedFont;
    FName TinyFontName;
    FName SmallFontName;
    FName MedFontName;
    UViewport *Viewport;
    FCanvasUtil *pCanvasUtil;       // an int for the script
};

#endif
