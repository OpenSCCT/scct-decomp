// versus_geometric_element.h -- the geometric elements ("GE") of a level
//
// A level keeps the poles, fences, ledges, ladders and pipes a player can use as geometric
// elements: two or three points each. The names of the kinds come from the lines the elements
// log ("GE ADD POLE ..."). The class and member names are invented. Offsets and vtable slots come
// from the retail code at 0x17c6c0-0x17de90 and the vtables at 0x2ff748-0x2ff8cc.
#ifndef VERSUS_GEOMETRIC_ELEMENT_H
#define VERSUS_GEOMETRIC_ELEMENT_H

typedef int INT;
typedef int UBOOL;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    void operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    DWORD Normalize();
    FVector SafeNormal() const;
};

// The engine's zero vector is reached through a pointer. A source that needs that pointer reloaded
// (the serializer, whose constructors read it twice) names it itself before including this header.
// FAKEMATCH: the original has one declaration of the zero vector. The switch lets each source take
// it as a reference or as a pointer to decide when it is loaded.
#ifndef GEOMETRIC_ELEMENT_ZERO
extern const FVector &GMath_Zero;
#define GEOMETRIC_ELEMENT_ZERO GMath_Zero
#endif

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void CountBytes(unsigned int Num, unsigned int Max);

    INT ArVer;
    unsigned char unk_8[0x10 - 0x8];
    INT ArIsLoading;
    INT ArIsSaving;

    FArchive &ByteOrderSerialize(void *V, INT Length)
    {
        Serialize(V, Length);
        return *this;
    }
    friend FArchive &operator<<(FArchive &Ar, INT &Value)
    {
        return Ar.ByteOrderSerialize(&Value, sizeof(Value));
    }
    friend FArchive &operator<<(FArchive &Ar, DWORD &Value)
    {
        return Ar.ByteOrderSerialize(&Value, sizeof(Value));
    }
    friend FArchive &operator<<(FArchive &Ar, FLOAT &Value)
    {
        return Ar.ByteOrderSerialize(&Value, sizeof(Value));
    }
    friend FArchive &operator<<(FArchive &Ar, BYTE &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
};


// The interface an element draws itself with.
class FGeometricCanvas;

// An element, and the kind with two points that every other kind extends or replaces.
class FGeometricElement {
public:
    INT unk_4;
    DWORD Flags;
    INT unk_c;
    BYTE unk_10;

    FGeometricElement() : Flags(0), unk_c(0), unk_10(0) {}

    // Gives the bounds of the part of the element inside a box, if there is any.
    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min,
        const FVector &Max) = 0;
    virtual void GetBounds(FVector &Min, FVector &Max) = 0;
    virtual UBOOL IsDisabled();
    virtual void Enable();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third) = 0;
    virtual UBOOL Touches(FGeometricElement *Other) = 0;
    virtual FLOAT Distance(const FVector &Point) = 0;
    virtual INT GetKind() = 0;
    virtual UBOOL IsSame(FGeometricElement *Other) = 0;
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas) = 0;
    virtual void Serialize(FArchive &Ar) = 0;
    // Gives the element's point closest to another, and the direction the element is used from.
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point) = 0;
    virtual void GetEnds(FVector &First, FVector &Second) = 0;
};

// "LG"
class FLedgeElement : public FGeometricElement {
public:
    FVector Start;
    FVector End;

    FLedgeElement()
    {
        Start = GEOMETRIC_ELEMENT_ZERO;
        End = GEOMETRIC_ELEMENT_ZERO;
    }
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FLedgeElement(const FVector &InStart, const FVector &InEnd)
    {
        Start = InStart;
        End = InEnd;
    }
#endif

    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max);
    virtual void GetBounds(FVector &Min, FVector &Max);
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(FGeometricElement *Other);
    virtual FLOAT Distance(const FVector &Point);
    virtual INT GetKind();
    virtual UBOOL IsSame(FGeometricElement *Other);
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void Serialize(FArchive &Ar);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
};

// "POLE"
class FPoleElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FPoleElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// "FENCE"
class FFenceElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FFenceElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "HOH"
class FHandOverHandElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FHandOverHandElement(const FVector &InStart, const FVector &InEnd)
        : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "ZL"
class FZipLineElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FZipLineElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// "LADDER"
class FLadderElement : public FGeometricElement {
public:
    FVector Start;
    FVector End;
    FVector Side;

    FLadderElement();
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FLadderElement(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
    {
        Start = InStart;
        End = InEnd;
        Side = InSide;
    }
#endif

    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max);
    virtual void GetBounds(FVector &Min, FVector &Max);
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(FGeometricElement *Other);
    virtual FLOAT Distance(const FVector &Point);
    virtual INT GetKind();
    virtual UBOOL IsSame(FGeometricElement *Other);
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void Serialize(FArchive &Ar);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
};

// Not an inline constructor: retail calls it for ladders and for pipes. The tree's sources, which
// only create elements from their points, leave it out.
#ifndef GEOMETRIC_ELEMENT_FROM_POINTS
FLadderElement::FLadderElement()
{
    Start = GEOMETRIC_ELEMENT_ZERO;
    End = GEOMETRIC_ELEMENT_ZERO;
    Side = GEOMETRIC_ELEMENT_ZERO;
}
#endif

// "PIPE"
class FPipeElement : public FLadderElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FPipeElement(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
        : FLadderElement(InStart, InEnd, InSide)
    {
    }
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

#endif // VERSUS_GEOMETRIC_ELEMENT_H
