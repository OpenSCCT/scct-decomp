// versus_canvas_natives.h -- the script side of Engine.Canvas as its natives use it
#ifndef VERSUS_CANVAS_NATIVES_H
#define VERSUS_CANVAS_NATIVES_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
class UFont;
class UMaterial;
class UCanvas;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];
extern BYTE *GPropAddr;
extern UObject *GPropObject;
extern UProperty *GProperty;

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const TCHAR *In);
    ~FString();
    FString Left(INT Count) const;
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
};

// The hardcoded names this code uses, by their place in retail's name registry.
enum EName {
    NAME_SHudTextures = 0x171,
    NAME_HUD_optimize = 0x22b,
    NAME_Warning = 0x237,
    NAME_MN_boutons = 0x438
};

class FName {
public:
    FName(EName Name) : Index(Name) {}

    INT Index;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    void Logf(const TCHAR *Format, ...);
    void Logf(EName Event, const TCHAR *Format, ...);
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);

    static UObject *StaticLoadObject(class UClass *Class, UObject *Outer, FName Package,
        FName Group, FName Name, const TCHAR *Filename, DWORD LoadFlags,
        class UPackageMap *Sandbox);

    BYTE unk_4[0x28 - 0x4];
};

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
    // Steps an out parameter: GPropAddr is cleared once the opcode is fetched.
    __forceinline void StepRef(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        GPropAddr = 0;
        (Context->*GNatives[B])(*this, Result);
    }
};

struct FColor {
    BYTE B, G, R, A;
};

class UCanvas : public UObject {
public:
    UFont *Font;
    FLOAT OrgX, OrgY;
    FLOAT ClipX, ClipY;
    FLOAT CurX, CurY;
    FLOAT Z;
    BYTE Style;
    FLOAT CurYL;
    FColor DrawColor;
    UBOOL bCenter : 1;
    INT SizeX, SizeY;
    UFont *TinyFont, *SmallFont, *MedFont;
    BYTE unk_6c[0xc];
    class UViewport *Viewport;
    class FCanvasUtil *pCanvasUtil;

    void DrawRoundedTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U,
        FLOAT V, FLOAT UL, FLOAT VL);
    UMaterial *GetStyleMaterial(UMaterial *Material);

    void WrappedPrint(DWORD Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
        UBOOL Center, TCHAR *Text);
    void StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text);
    INT DrawGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, const TCHAR *Text,
        UBOOL Clip);
    INT DrawJustifiedLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, INT Width,
        UBOOL Coded, const TCHAR *Text, UBOOL Clip);
    void __cdecl DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
        const TCHAR *Format, ...);
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
        FLOAT UL, FLOAT VL, FLOAT Z, FColor Color);

    // Text with codes for controller buttons. Names invented.
    void WrappedPrintCoded(DWORD Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
        UBOOL Center, const TCHAR *Text);
    INT DrawCodedGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y,
        const TCHAR *Text, UBOOL Clip);
    UBOOL GetButtonPicture(TCHAR Code, INT &U, INT &V);

    // Text with words for the player's keys. Names invented.
    void ReplaceTextTokens(TCHAR *Text);
    INT FindKeyForBinding(const TCHAR *Binding, class APlayerController *PC);

    void execDrawText(FFrame &Stack, RESULT_DECL);
    void execDrawTextTRC(FFrame &Stack, RESULT_DECL);
    void execDrawTextStretched(FFrame &Stack, RESULT_DECL);
    void execDrawTextClipped(FFrame &Stack, RESULT_DECL);
    void execDrawTileClipped(FFrame &Stack, RESULT_DECL);
    void execTextSize(FFrame &Stack, RESULT_DECL);
};

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL_OPTX(var, def) UBOOL var = def; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_OBJECT(cls, var) cls *var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT_REF(var) FLOAT var##T = 0.f; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *var = GPropAddr ? reinterpret_cast<FLOAT *>(GPropAddr) : &var##T;
#define P_FINISH Stack.Code++;

#endif
