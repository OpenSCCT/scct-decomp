// versus_shadow_render_interface.cpp -- the render interface an actor's shadow is drawn through
//
// UShadowBitmapMaterial's texture is drawn by a scene that sees this object in place of the real
// render interface. Transforms and streams are passed on. Every material becomes one flat colour
// with the darkness of the shadow. The class name is invented, and so are the names of its members.
// The slot names follow those other render interface units use.
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

#define SLOT(n) virtual void VirtualSlot##n();

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};
extern const FVector &GMath_Zero;

struct FPlane : FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FVector &V, FLOAT Radius) : FPlane(V, Radius) {}
};

struct FMatrix;
class FVertexStream;
class FIndexBuffer;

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

class FArray {
public:
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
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
};

class UObject;
extern UObject *GObjTransientPkg;

class UClass;

class UObject {
public:
    virtual ~UObject();

    BYTE    unk_04[0x20];
    UClass *Class;                      // 0x24

    UBOOL IsA(UClass *SomeBase) const;

    static UObject *StaticAllocateObject(UClass *Class, UObject *InOuter, FName Name,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName Name,
                                          DWORD SetFlags = 0, UObject *Template = 0,
                                          FOutputDevice *Error = GError,
                                          UObject *SubobjectRoot = 0);
};

class UClass : public UObject {
public:
    UClass *SuperClass;                 // 0x28
    BYTE    unk_2c[0x104 - 0x2c];
    void  (*ClassConstructor)(void *);  // 0x104
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperClass)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

inline UObject *UObject::StaticConstructObject(UClass *Class, UObject *InOuter, FName Name,
                                               DWORD SetFlags, UObject *Template,
                                               FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(Class, InOuter, Name, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return Result;
}

template <class T> inline T *ConstructObject()
{
    return (T *)UObject::StaticConstructObject(&T::PrivateStaticClass, GObjTransientPkg, NAME_None);
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(&T::PrivateStaticClass) ? (T *)Src : 0;
}

class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UConstantColor : public UMaterial {
public:
    static UClass PrivateStaticClass;

    FColor Color;                       // 0x4c
};

class UShader : public UMaterial {
public:
    static UClass PrivateStaticClass;

    UMaterial *Diffuse;                 // 0x4c
    UMaterial *Opacity;                 // 0x50
};

// Objects a function keeps in a static pointer; the pointers are cleared with the level.
class UGlobalTempObjects {
public:
    BYTE                unk_00[0x28];
    TArray<UObject **>  Pointers;       // 0x28
};
extern UGlobalTempObjects *GGlobalTempObjects;

class FRenderInterface;

// Carries out what the inline members of a render interface ask for.
class FRenderInterfaceImpl {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4)
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Shader, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    FRenderInterface() : unk_04(0), unk_08(0), unk_1c(0) {}
    virtual void PushState();

    DWORD                 unk_04;
    DWORD                 unk_08;
    DWORD                 unk_0c;
    INT                   FillMode;     // 0x10
    FRenderInterfaceImpl *Impl;         // 0x14
    DWORD                 unk_18;
    DWORD                 unk_1c;
    DWORD                 unk_20[2];

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Modulate = 0, UBOOL LightingOnly = 0,
                        FSphere LightSphere = FSphere(GMath_Zero, 0.f))
    {
        Impl->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetTransform(INT Type, const FMatrix &Matrix) { Impl->SetTransform(this, Type, Matrix); }
    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        Impl->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    INT SetDynamicStream(INT Shader, FVertexStream *Stream)
    {
        return Impl->SetDynamicStream(this, Shader, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Impl->SetMaterial(this, Material, Flags);
    }
};

class FShadowInterfaceImpl : public FRenderInterfaceImpl {
public:
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Shader, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FShadowRenderInterface : public FRenderInterface {
public:
    FShadowRenderInterface(FRenderInterface *InTarget, BYTE InDarkness);
    virtual void PushState();

    FShadowInterfaceImpl ShadowImpl;    // 0x28
    BYTE                 Darkness;      // 0x2c
    FRenderInterface    *Target;        // 0x30
};

// Static pointers of SetMaterial in the original (0x10ccad84 and 0x10ccad80). They are named here
// because the build binds public symbols only.
extern UConstantColor *ShadowColor;
extern UShader *ShadowShader;

// FShadowRenderInterface::FShadowRenderInterface
FShadowRenderInterface::FShadowRenderInterface(FRenderInterface *InTarget, BYTE InDarkness)
{
    Impl = &ShadowImpl;
    FillMode = 5;
    Target = InTarget;
    Darkness = InDarkness;
    Target->PushState();
    Target->EnableLighting(0, 0);
}

// FShadowInterfaceImpl::SetTransform passes a matrix on
void FShadowInterfaceImpl::SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix)
{
    ((FShadowRenderInterface *)RI)->Target->SetTransform(Type, Matrix);
}

// FShadowInterfaceImpl::SetVertexStreams passes the vertex streams on
void FShadowInterfaceImpl::SetVertexStreams(FRenderInterface *RI, INT Shader,
                                            FVertexStream **Streams, INT NumStreams)
{
    ((FShadowRenderInterface *)RI)->Target->SetVertexStreams(Shader, Streams, NumStreams);
}

// FShadowInterfaceImpl::SetDynamicStream passes a stream on
INT FShadowInterfaceImpl::SetDynamicStream(FRenderInterface *RI, INT Shader, FVertexStream *Stream)
{
    return ((FShadowRenderInterface *)RI)->Target->SetDynamicStream(Shader, Stream);
}

// FShadowInterfaceImpl::SetMaterial draws in the shadow's colour, with the opacity of a shader
void FShadowInterfaceImpl::SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags)
{
    FShadowRenderInterface *Shadow = (FShadowRenderInterface *)RI;
    UShader *Shader = Cast<UShader>(Material);
    if (!ShadowColor) {
        ShadowColor = ConstructObject<UConstantColor>();
        GGlobalTempObjects->Pointers.AddItem((UObject **)&ShadowColor);
    }
    ShadowColor->Color = FColor(128, 128, 128, 255 - Shadow->Darkness);
    if (Shader) {
        if (!ShadowShader) {
            ShadowShader = ConstructObject<UShader>();
            GGlobalTempObjects->Pointers.AddItem((UObject **)&ShadowShader);
        }
        ShadowShader->Diffuse = ShadowColor;
        ShadowShader->Opacity = Shader->Opacity;
        Shadow->Target->SetMaterial(ShadowShader);
    } else {
        Shadow->Target->SetMaterial(ShadowColor);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ShadowRenderInterface(FRenderInterface *Target, BYTE Darkness)
{
    FShadowRenderInterface First(Target, Darkness);
    Escape(&First);
    FShadowRenderInterface Second(First.Target, 3);
    Escape(&Second);
}
