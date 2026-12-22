// versus_scripted_texture.h -- a texture that script code draws, with what it is drawn through
//
// UScriptedTexture and its script natives are named by the binary. The names of the render
// target class, of the members and of the render interface's slots follow their roles.
#ifndef VERSUS_SCRIPTED_TEXTURE_H
#define VERSUS_SCRIPTED_TEXTURE_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;

#define SLOT(n) virtual void VirtualSlot##n();

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Object) { GMalloc->Free(Object); }
inline void operator delete(void *Object, const TCHAR *) { GMalloc->Free(Object); }

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
};

class UClass;
class UFunction;
class UViewport;
class FRenderTarget;
class FVertexStream;

enum { ANY_PACKAGE = -1 };

class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3)
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    SLOT(5) SLOT(6)
    virtual void PostEditChange();
    SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17)
    SLOT(18) SLOT(19) SLOT(20) SLOT(21)

    BYTE unk_04[0x24];

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    static UObject *StaticFindObject(UClass *Class, UObject *InOuter, FName InName, FName Group,
                                     FName Package, UBOOL ExactClass);
};

class UClass : public UObject {
public:
    BYTE unk_28[0x108 - 0x28];
};

class UMaterial : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34)

    BYTE       unk_28[0x18];
    UMaterial *FallbackMaterial;                // 0x40
    BYTE       unk_44[0x8];
};

template <class T> class TArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }

    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// Where one character lies and on which page: 20 bytes.
struct FFontCharacter {
    INT  StartU, StartV;
    INT  USize, VSize;
    BYTE TextureIndex;
};

// Character codes to the codes a font draws: 0x14 bytes.
class FCharacterMap {
public:
    struct FPair {
        INT   HashNext;
        TCHAR Key;
        TCHAR Value;
    };

    TCHAR *Find(TCHAR Key)
    {
        for (INT i = Hash[Key & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }

    TArray<FPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};

class UFont : public UObject {
public:
    static UClass PrivateStaticClass;

    TCHAR RemapChar(TCHAR Ch)
    {
        if (!IsRemapped)
            return Ch;
        const TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }

    TArray<FFontCharacter> Characters;          // 0x28
    TArray<UMaterial *>    Textures;            // 0x34
    FCharacterMap          CharRemap;           // 0x40
    UBOOL                  IsRemapped;          // 0x54
};

class UBitmapMaterial : public UMaterial {
public:
    SLOT(35)
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    INT  USize, VSize;                          // 0x4c
    INT  UClamp, VClamp;                        // 0x54
    BYTE unk_5c[0x8];
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void SetRenderTarget(FRenderTarget *Target);
    SLOT(3)
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
};

class URenderDevice : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    virtual UBOOL ResourceCached(QWORD CacheId);
};

class UViewport : public UObject {
public:
    BYTE              unk_28[0x48];
    URenderDevice    *RenDev;                   // 0x70
    BYTE              unk_74[0x140 - 0x74];
    FRenderInterface *RI;                       // 0x140
};

class UScriptedTexture;

#pragma pack(push, 4)
// The surface a scripted texture is drawn on: 0x10 bytes.
class FRenderTarget {
public:
    virtual void VirtualSlot0();
};

class FScriptedTextureTarget : public FRenderTarget {
public:
    FScriptedTextureTarget(UScriptedTexture *InTexture);
    virtual void VirtualSlot0();

    UScriptedTexture *Texture;
    QWORD             CacheId;                  // 0x08
};
#pragma pack(pop)

// The script object that draws the texture.
class AScriptedTextureClient : public UObject {
public:
    void eventRenderTexture(UScriptedTexture *Texture);
};

class UScriptedTexture : public UBitmapMaterial {
public:
    virtual void PostEditChange();
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    FScriptedTextureTarget *RenderTarget;       // 0x64
    UViewport              *RenderViewport;     // 0x68, set while the texture is drawn
    AScriptedTextureClient *Client;             // 0x6c
    INT                     Revision;           // 0x70
    INT                     OldRevision;        // 0x74, the revision last drawn
};

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil {
public:
    FCanvasUtil(FRenderTarget *Target, FRenderInterface *InRI);
    ~FCanvasUtil();
    INT DrawString(INT StartX, INT StartY, const TCHAR *Text, UFont *Font, FColor Color);
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *Material, FColor Color);

    BYTE unk_00[0xa8];
};

#endif
