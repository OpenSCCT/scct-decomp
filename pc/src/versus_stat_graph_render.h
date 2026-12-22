// versus_stat_graph_render.h -- the canvas, viewport and materials the statistics graph draws with
//
// Each class holds only the members the graph touches; its other bytes are named by offset.
#ifndef VERSUS_STAT_GRAPH_RENDER_H
#define VERSUS_STAT_GRAPH_RENDER_H

#include "versus_stat_graph.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

enum EName { NAME_None = 0 };

class FName {
public:
    FName(EName Name) : Index(Name) {}

    INT Index;
};

class UClass;
class FOutputDevice;
extern FOutputDevice *GError;

class UObject {
public:
    static UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                                         UObject *Template, FOutputDevice *Error, UObject *Place,
                                         UObject *SubobjectRoot);

    BYTE unk_00[0x2c];
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE unk_2c[0x104 - 0x2c];
    void (*ClassConstructor)(void *);
};

__forceinline UObject *ConstructObject(UClass *Type, UObject *Outer, FName Name = NAME_None,
                                DWORD Flags = 0, UObject *Template = 0,
                                FOutputDevice *Error = GError, UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

class UGlobalTempObjects {
public:
    void AddReference(UObject **Ref);

    BYTE unk_00[0x28];
    TArray<UObject **> GlobalObjectPtrs;
};
extern UGlobalTempObjects *GGlobalTempObjects;

class UMaterial : public UObject {
public:
    BYTE unk_2c[0x4c - 0x2c];
};

class UConstantColor : public UMaterial {
public:
    static UClass PrivateStaticClass;

    FColor Color;
};

enum { FB_Modulate = 1 };

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    UMaterial *Material;
    BYTE FrameBufferBlending;
};

class UFont;

class UCanvas : public UObject {
public:
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
                  FLOAT UL, FLOAT VL, FLOAT Z, FColor Color);
    void SetClip(INT X, INT Y, INT XL, INT YL)
    {
        CurX = 0.f;
        CurY = 0.f;
        OrgX = (FLOAT)X;
        OrgY = (FLOAT)Y;
        ClipX = (FLOAT)XL;
        ClipY = (FLOAT)YL;
    }
    void __cdecl WrappedPrintf(UFont *InFont, DWORD Centered, const TCHAR *Format, ...);

    FLOAT OrgX, OrgY;
    FLOAT ClipX, ClipY;
    FLOAT CurX, CurY;
    BYTE unk_44[0x50 - 0x44];
    FColor DrawColor;
    BYTE unk_54[0x64 - 0x54];
    UFont *SmallFont;
};

class FRenderTarget {
public:
    virtual void unk_00();
    virtual void unk_04();
    virtual void unk_08();
    virtual void unk_0c();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual INT GetWidth();
    virtual INT GetHeight();
};

class UViewport : public UObject {
public:
    BYTE unk_2c[0x68 - 0x2c];
    UCanvas *Canvas;
    BYTE unk_6c[0xa0 - 0x6c];
    INT SizeX, SizeY;
    BYTE unk_a8[0xe4 - 0xa8];
    FRenderTarget RenderTarget;
};

struct FCanvasVertex {
    FLOAT X, Y, Z;
    DWORD Color;
    FLOAT U, V;
};

struct FMatrix {
    FLOAT M[4][4];
};

class FVertexStream {
public:
    virtual unsigned __int64 GetCacheId();
};

class FCanvasUtil : public FVertexStream {
public:
    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI);
    ~FCanvasUtil();
    void Init(FRenderInterface *InRI, FLOAT Width, FLOAT Height) throw();
    void Flush();
    void BeginPrimitive(INT InType, UMaterial *InMaterial, INT NumVertices)
    {
        if (PrimitiveType != InType || Material != InMaterial
            || Vertices.Num() + NumVertices > 1362) {
            Flush();
            PrimitiveType = InType;
            Material = InMaterial;
        }
    }
    void DrawLine(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FColor Color);

    INT PrimitiveType;
    UMaterial *Material;
    INT NumPrimitives;
    FRenderInterface *RI;
    FMatrix CanvasToScreen;
    FMatrix ScreenToClip;
    TArray<FCanvasVertex> Vertices;
    unsigned __int64 CacheId;
};

// The integer counters of the statistics object, at 0x10cbf674.
class FStats {
public:
    template <class T> struct Values {
        TArray<T> Current, Previous;
        TArray<FString> Descriptions, FullDescriptions;
    };

    BYTE unk_00[0x24];
    Values<DWORD> Integers;
};
extern FStats GStats;
extern double GSecondsPerCycle;

#endif // VERSUS_STAT_GRAPH_RENDER_H
