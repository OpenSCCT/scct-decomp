// versus_object_exec_invert.cpp -- UObject::execInvert, the script native Object.Invert (Core)
//
// Versus RVA 0x46dc0. The unit is link-time optimised (VC7.0 /GL, /LTCG): the call to
// FCoords::Inverse passes the address of the result in esi.
typedef unsigned char BYTE;
typedef int INT;
typedef float FLOAT;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
struct FFrame;
struct FCoords;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];
// the property the last variable expression addressed
extern BYTE *GPropAddr;
extern UObject *GPropObject;
extern UProperty *GProperty;

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    inline FVector TransformVectorBy(const FCoords &Coords) const;
};

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y))
         + (X.Y * (Y.Z * Z.X - Y.X * Z.Z))
         + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;
    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords Inverse() const;    // RVA 0x50220
};

// RVA 0x40ab0
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// The zero vector, reached through a reference at 0x10ccacc0. The name is invented.
extern const FVector &ZeroVector_Ref;

class UObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void NetDirty(UProperty *Property);                                 // +0x54

    void execInvert(FFrame &Stack, RESULT_DECL);
};

struct FFrame {
    void *VfTable;
    void *Node;                 // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// An out parameter: Var points at the script variable, or at a local when the expression
// was not a variable.
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execInvert (RVA 0x46dc0): inverts the coordinate system the three axes span.
void UObject::execInvert(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(X);
    P_GET_VECTOR_REF(Y);
    P_GET_VECTOR_REF(Z);
    P_FINISH;

    FCoords Temp = FCoords(ZeroVector_Ref, *X, *Y, *Z).Inverse();
    *X = Temp.XAxis;
    *Y = Temp.YAxis;
    *Z = Temp.ZAxis;
}

// Scaffolding for the link, not part of the unit: retail reaches the native through the
// native table, and GPropObject, GProperty and GNatives have their address taken elsewhere.
// GPropAddr is left alone: retail orders its stores freely among the stores to Stack.Code.
void Escape(void *);
extern "C" void Driver_46dc0(Native *Out)
{
    *Out = &UObject::execInvert;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}

// FCoords::Inverse (RVA 0x50220), defined here only so the link gives it the register
// convention retail callers use; it is the subject of versus_vd4_item_0204.cpp.
#pragma auto_inline(off)
FCoords FCoords::Inverse() const
{
    FLOAT Div = FTriple(XAxis, YAxis, ZAxis);
    if (!Div) Div = 1.f;

    FLOAT RDet = 1.f / Div;
    return FCoords
    (   -Origin.TransformVectorBy(*this)
    ,   RDet * FVector
        (   (YAxis.Y * ZAxis.Z - YAxis.Z * ZAxis.Y)
        ,   (ZAxis.Y * XAxis.Z - ZAxis.Z * XAxis.Y)
        ,   (XAxis.Y * YAxis.Z - XAxis.Z * YAxis.Y) )
    ,   RDet * FVector
        (   (YAxis.Z * ZAxis.X - ZAxis.Z * YAxis.X)
        ,   (ZAxis.Z * XAxis.X - XAxis.Z * ZAxis.X)
        ,   (XAxis.Z * YAxis.X - XAxis.X * YAxis.Z) )
    ,   RDet * FVector
        (   (YAxis.X * ZAxis.Y - YAxis.Y * ZAxis.X)
        ,   (ZAxis.X * XAxis.Y - ZAxis.Y * XAxis.X)
        ,   (XAxis.X * YAxis.Y - XAxis.Y * YAxis.X) )
    );
}
#pragma auto_inline(on)
