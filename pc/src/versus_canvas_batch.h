// versus_canvas_batch.h -- the batches of canvas tiles and of world lines, with what they draw through
//
// UFinalBlend and UFont fields come from the script packages. The other member names, and the
// names of the render interface's slots, follow their roles.
#ifndef VERSUS_CANVAS_BATCH_H
#define VERSUS_CANVAS_BATCH_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};
extern const FVector &GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];
};
extern FMatrix GIdentityMatrix;

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

enum EName { NAME_None = 0 };

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

class FOutputDevice;
extern FOutputDevice *GError;

class UObject;
extern UObject *GObjTransientPkg;

class UClass {
public:
    BYTE unk_0[0x104];
    void (*ClassConstructor)(void *);
};

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x28];

    static UObject *StaticAllocateObject(UClass *Class, UObject *InOuter, FName Name,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static __forceinline UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName Name,
                                          DWORD SetFlags = 0, UObject *Template = 0,
                                          FOutputDevice *Error = GError,
                                          UObject *SubobjectRoot = 0)
    {
        UObject *Result = StaticAllocateObject(Class, InOuter, Name, SetFlags, Template, Error, 0,
                                               SubobjectRoot);
        if (Result)
            (*Class->ClassConstructor)(Result);
        return Result;
    }
};

class UMaterial : public UObject {
public:
    BYTE unk_2c[0x20];
};

class FTexture {
public:
    virtual QWORD GetCacheId();
};

// A one-texel texture (constructor 0x1129b0).
#pragma pack(push, 4)
class FSolidColorTexture : public FTexture {
public:
    FColor Color;
    INT Revision;
    QWORD CacheId;

    FSolidColorTexture(FColor InColor);
};
#pragma pack(pop)

class UProxyBitmapMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;

    void SetTexture(FTexture *InTexture);       // 0xe4780
};

class UFinalBlend : public UMaterial {
public:
    UMaterial *Material;                        // 0x4c
    BYTE FrameBufferBlending;                   // 0x50
    UBOOL ZWrite : 1;                           // 0x54
    UBOOL ZTest : 1;
    UBOOL AlphaTest : 1;
    UBOOL TwoSided : 1;
    BYTE AlphaRef;                              // 0x58

    static UClass PrivateStaticClass;
};

// Objects a function keeps in a static pointer; the pointers are cleared with the level.
class UGlobalTempObjects {
public:
    BYTE unk_0[0x28];
    TArray<UObject **> Pointers;                // 0x28
};
extern UGlobalTempObjects *GGlobalTempObjects;

template <class T> __forceinline T *ConstructObject()
{
    return (T *)UObject::StaticConstructObject(&T::PrivateStaticClass, GObjTransientPkg, NAME_None);
}

class FRenderInterface;
class FVertexStream;

class FRenderState {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void SetAmbientLight(FRenderInterface *RI, UBOOL A, UBOOL B, INT C, INT D,
                                 FPlane Color);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void VirtualSlot7();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                                           // 0x00
    virtual void PopState();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();                                        // 0x10
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);
    virtual void VirtualSlot8();                                        // 0x20
    virtual void EnableFog(UBOOL bEnable, INT Start, INT End, FColor Color);
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();                                       // 0x30
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();                                       // 0x40
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();                                       // 0x50
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void SetIndexBuffer(void *Indices, INT BaseIndex);
    virtual void VirtualSlot24();                                       // 0x60
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void VirtualSlot26();
    virtual void SetFillMode(INT Mode);

    BYTE unk_4[0xc];
    INT FillMode;                                                       // 0x10
    FRenderState *State;                                                // 0x14

    void SetAmbientLight(UBOOL A, UBOOL B, INT C, INT D, FPlane Color)
    {
        State->SetAmbientLight(this, A, B, C, D, Color);
    }
    void SetTransform(INT Type, const FMatrix &Matrix) { State->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return State->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags) { State->SetMaterial(this, Material, Flags); }
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

struct FCanvasVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;

    FCanvasVertex(FLOAT InX, FLOAT InY, FLOAT InZ, FColor InColor, FLOAT InU, FLOAT InV)
        : Point(InX, InY, InZ), Color(InColor), U(InU), V(InV)
    {
    }
    FCanvasVertex(const FVector &InPoint, FColor InColor, FLOAT InU, FLOAT InV)
        : Point(InPoint), Color(InColor), U(InU), V(InV)
    {
    }
};

enum { CANVAS_MaxVertices = 1362 };

// A batch of tiles, text and lines in canvas coordinates.
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;                          // 0x04
    UMaterial *Material;                        // 0x08
    INT NumPrimitives;                          // 0x0c
    FRenderInterface *RI;                       // 0x10
    FMatrix ScreenToCanvas;                     // 0x14
    FMatrix CanvasToScreen;                     // 0x54
    TArray<FCanvasVertex> Vertices;             // 0x94

    void Flush();
    void BeginPrimitive(INT InType, UMaterial *InMaterial, INT NumVertices)
    {
        if (PrimitiveType != InType || Material != InMaterial
            || Vertices.Num() + NumVertices > CANVAS_MaxVertices) {
            Flush();
            PrimitiveType = InType;
            Material = InMaterial;
        }
    }
    void BeginBatch();
    void FlushBatch();
    void DrawLine(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FColor Color);
    void DrawBlendedQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                         UMaterial *InMaterial, FColor Color1, FColor Color2, FColor Color3,
                         FColor Color4, BYTE Blending, UBOOL ZWrite, UBOOL AlphaTest);
    void AddQuad(const FVector *Points, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2, FColor Color1,
                 FColor Color2, FColor Color3, FColor Color4);
};

struct FLineVertex {
    FVector Point;
    FColor Color;
};

// Lines collected for one draw call.
#pragma pack(push, 4)
class FLineBatcher : public FVertexStream {
public:
    TArray<FLineVertex> Vertices;               // 0x04
    QWORD CacheId;                              // 0x10
    UBOOL ZTest;                                // 0x18
    FRenderInterface *RI;                       // 0x1c

    void Flush(DWORD Flags);
};
#pragma pack(pop)

#endif
