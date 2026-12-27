// esb_rope_vertices.cpp -- the tube of triangles a soft body rope is drawn with

#include "esb_rope_types.h"

// UESBRope::BuildRenderData (vtable slot 22): six-sided rings around the particles, one per
// particle, and a cap at each end. The vectors are declared first and assigned after: with
// initializers the compiler numbers fewer variables and orders the sums of squares differently.
void UESBRope::BuildRenderData()
{
    AESBRopeActor *Rope = Owner;
    FLOAT ScaleU = Rope->scaleU;
    INT NumSeg = Rope->nbSeg;
    FLOAT LengthV = Rope->lengthV;
    FLOAT CurLength = 0.0f;
    INT NumVertices = (NumSeg + 3) * 7;

    if (CountOf(IndexBuffer.Indices) == 0) {
        IndexBuffer.Indices.Add((NumSeg * 9 + 9) * 4);
        INT Index = 0;
        for (INT i = 0; i < NumSeg; i++) {
            for (INT j = 0; j < 6; j++) {
                IndexBuffer.Indices(Index++) = i * 7 + j;
                IndexBuffer.Indices(Index++) = i * 7 + j + 1;
                IndexBuffer.Indices(Index++) = (i + 1) * 7 + j;
                IndexBuffer.Indices(Index++) = (i + 1) * 7 + j;
                IndexBuffer.Indices(Index++) = i * 7 + j + 1;
                IndexBuffer.Indices(Index++) = (i + 1) * 7 + j + 1;
            }
        }
        INT Cap = (NumSeg + 1) * 7;
        for (INT j = 0; j < 6; j++) {
            INT Next = (j + 1) % 6;
            IndexBuffer.Indices(Index++) = Cap + 1 + Next;
            IndexBuffer.Indices(Index++) = Cap + 1 + j;
            IndexBuffer.Indices(Index++) = Cap;
        }
        Cap += 7;
        for (INT j = 0; j < 6; j++) {
            INT Next = (j + 1) % 6;
            IndexBuffer.Indices(Index++) = Cap + 1 + j;
            IndexBuffer.Indices(Index++) = Cap + 1 + Next;
            IndexBuffer.Indices(Index++) = Cap;
        }
        IndexBuffer.Revision++;
    }

    VertexStream.Vertices.Empty();
    VertexStream.Vertices.Add(NumVertices);

    FLOAT Angle = PI / 3.0f;
    FVector Spoke(0.0f, 0.0f, Rope->Radius);
    FVector XAxis, Side;
    FLOAT U;
    FLOAT V;

    {
        FVector Delta;
        Delta = Particles(1).Location - Particles(0).Location;
        XAxis = Delta.SafeNormal();
        FVector Cross;
        if (Abs(XAxis.X) < 0.99f) {
            Cross = GMath_UnitX ^ XAxis;
            Side = Cross.SafeNormal();
        } else {
            Cross = GMath_UnitZ ^ XAxis;
            Side = Cross.SafeNormal();
        }
        FVector YAxis, ZAxis;
        Cross = XAxis ^ Side;
        ZAxis = Cross.SafeNormal();
        Cross = ZAxis ^ XAxis;
        YAxis = Cross.SafeNormal();
        FCoords Coords(*GMath_Zero.Vector, XAxis, YAxis, ZAxis);
        FCoords Inverse = Coords.Transpose();
        FVector Center = Particles(0).Location;
        INT CapRing = NumSeg * 7 + 8;
        V = 0.0f;
        for (INT i = 0; i < 6; i++) {
            U = i * 0.1666667f;
            INT CapIndex = CapRing + i;
            FStreamVertex &Vertex = VertexStream.Vertices(i);
            FStreamVertex &CapVertex = VertexStream.Vertices(CapIndex);
            FVector Offset;
            Offset = Spoke.TransformPointBy(Inverse);
            FVector Position;
            Position = Offset + Center;
            Vertex.Position = Position;
            Vertex.Normal = Coords.ZAxis;
            Vertex.U = U * ScaleU;
            Vertex.V = V;
            CapVertex.Position = Position;
            FVector Normal;
            Normal = -Coords.XAxis;
            CapVertex.Normal = Normal;
            CapVertex.U = U * ScaleU;
            CapVertex.V = V;
            if (i == 0) {
                FStreamVertex &Seam = VertexStream.Vertices(6);
                Seam.Position = Position;
                Seam.Normal = Coords.ZAxis;
                U = 1.0f;
                Seam.U = U * ScaleU;
                Seam.V = V;
            }
            Coords.RotateAboutAxis(Coords.XAxis, Angle);
            Inverse = Coords.Transpose();
        }
        FStreamVertex &Tip = VertexStream.Vertices(CapRing - 1);
        Tip.Position = Center;
        Tip.Normal = -Coords.XAxis;
        U = 0.0f;
        Tip.U = U * ScaleU;
        Tip.V = V;
    }

    for (INT i = 1; i < NumSeg; i++) {
        FVector Delta;
        Delta = Particles(i).Location - Particles(i - 1).Location;
        FLOAT SegmentLength = appSqrt(Delta.SizeSquared());
        CurLength += SegmentLength;
        FVector Before;
        Before = Delta.SafeNormal();
        XAxis = Before;
        FVector After;
        FVector NextDelta;
        NextDelta = Particles(i + 1).Location - Particles(i).Location;
        After = NextDelta.SafeNormal();
        FVector Mean;
        FVector Sum;
        Sum = Before + After;
        Mean = (Sum * 0.5f).SafeNormal();
        if (Mean.SizeSquared() > 0.01f)
            XAxis = Mean;
        FVector Cross;
        if (Abs(XAxis.X) < 0.99f) {
            Cross = *GMath_UnitX.Vector ^ XAxis;
            Side = Cross.SafeNormal();
        } else {
            Cross = *GMath_UnitZ.Vector ^ XAxis;
            Side = Cross.SafeNormal();
        }
        FVector YAxis, ZAxis;
        Cross = XAxis ^ Side;
        ZAxis = Cross.SafeNormal();
        Cross = ZAxis ^ XAxis;
        YAxis = Cross.SafeNormal();
        FCoords Coords(*GMath_Zero.Vector, XAxis, YAxis, ZAxis);
        FCoords Inverse = Coords.Transpose();
        V = CurLength / LengthV;
        FVector Center = Particles(i).Location;
        INT Ring = i * 7;
        for (INT j = 0; j < 6; j++) {
            INT Index = Ring + j;
            FStreamVertex &Vertex = VertexStream.Vertices(Index);
            U = j * 0.1666667f;
            FVector Offset;
            Offset = Spoke.TransformPointBy(Inverse);
            FVector Position;
            Position = Offset + Center;
            Vertex.Position = Position;
            Vertex.Normal = Coords.ZAxis;
            Vertex.U = U * ScaleU;
            Vertex.V = V;
            if (j == 0) {
                FStreamVertex &Seam = VertexStream.Vertices(Ring + 6);
                Seam.Position = Position;
                Seam.Normal = Coords.ZAxis;
                U = 1.0f;
                Seam.U = U * ScaleU;
                Seam.V = V;
            }
            Coords.RotateAboutAxis(Coords.XAxis, Angle);
            Inverse = Coords.Transpose();
        }
    }

    {
        FVector Delta;
        Delta = Particles(NumSeg).Location - Particles(NumSeg - 1).Location;
        FLOAT SegmentLength = appSqrt(Delta.SizeSquared());
        CurLength += SegmentLength;
        XAxis = Delta.SafeNormal();
        FVector Cross;
        if (Abs(XAxis.X) < 0.99f) {
            Cross = *GMath_UnitX.Vector ^ XAxis;
            Side = Cross.SafeNormal();
        } else {
            Cross = *GMath_UnitZ.Vector ^ XAxis;
            Side = Cross.SafeNormal();
        }
        FVector YAxis, ZAxis;
        Cross = XAxis ^ Side;
        ZAxis = Cross.SafeNormal();
        Cross = ZAxis ^ XAxis;
        YAxis = Cross.SafeNormal();
        FCoords Coords(GMath_Zero, XAxis, YAxis, ZAxis);
        FCoords Inverse = Coords.Transpose();
        V = CurLength / LengthV;
        FVector Center = Particles(NumSeg).Location;
        INT Ring = NumSeg * 7;
        INT CapRing = Ring + 15;
        for (INT i = 0; i < 6; i++) {
            U = i * 0.1666667f;
            INT Index = Ring + i;
            INT CapIndex = CapRing + i;
            FStreamVertex &Vertex = VertexStream.Vertices(Index);
            FStreamVertex &CapVertex = VertexStream.Vertices(CapIndex);
            FVector Offset;
            Offset = Spoke.TransformPointBy(Inverse);
            FVector Position;
            Position = Offset + Center;
            Vertex.Position = Position;
            Vertex.Normal = Coords.ZAxis;
            Vertex.U = U * ScaleU;
            Vertex.V = V;
            CapVertex.Position = Position;
            CapVertex.Normal = Coords.XAxis;
            CapVertex.U = U * ScaleU;
            CapVertex.V = V;
            if (i == 0) {
                FStreamVertex &Seam = VertexStream.Vertices(Ring + 6);
                Seam.Position = Position;
                Seam.Normal = Coords.ZAxis;
                U = 1.0f;
                Seam.U = U * ScaleU;
                Seam.V = V;
            }
            Coords.RotateAboutAxis(Coords.XAxis, Angle);
            Inverse = Coords.Transpose();
        }
        FStreamVertex &Tip = VertexStream.Vertices(CapRing - 1);
        Tip.Position = Center;
        Tip.Normal = Coords.XAxis;
        U = 0.0f;
        Tip.U = U * ScaleU;
        Tip.V = V;
    }

    VertexStream.Revision++;
    Owner->CollisionRadius = Owner->Radius;
    Owner->CollisionHeight = Owner->nbSeg * Owner->Length;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_BuildRenderData()
{
    void (UESBRope::*Function)() = &UESBRope::BuildRenderData;
    Escape(&Function);
    Escape(&GMalloc);
}

// Never a unit of its own. The bodies follow the recorded units at 0x92c40 (FCoords::Transpose)
// and 0x50920 (FCoords::RotateAboutAxis); the link takes their register conventions from them.

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT appCos(FLOAT Value) { return ((FLOAT)cos(Value)); }
inline FLOAT AbsValue(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT Square(FLOAT Value) { return Value * Value; }
inline FLOAT Sgn(FLOAT Value) { return Value < 0.0f ? -1.0f : (Value > 0.0f ? 1.0f : 0.0f); }

// 0x40ab0
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector Transformed(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    ASMTransformVector(Coords, V, Result);
    return Result;
}

// FCoords::Transpose (0x92c40)
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Transformed(Origin, *this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// FCoords::RotateAboutAxis (0x50920)
__declspec(noinline) FCoords &FCoords::RotateAboutAxis(const FVector &Axis, FLOAT Angle)
{
    FLOAT Turned = Angle - ((INT)(Angle * (1.0f / (2.0f * PI))) * (2.0f * PI));
    FLOAT Cos = appCos(Angle);
    FLOAT Sin = (AbsValue(Turned) < PI ? Sgn(Turned) : -Sgn(Turned)) * appSqrt(1.0f - Cos * Cos);
    FLOAT OneMinusCos = 1.0f - Cos;

    FCoords Rotation;
    Rotation.Origin = GMath_Zero;

    FLOAT XX = Square(Axis.X);
    Rotation.XAxis.X = (XX + (1.0f - XX) * Cos);
    Rotation.XAxis.Y = Axis.Y * Axis.X * OneMinusCos + Sin * Axis.Z;
    Rotation.XAxis.Z = Axis.Z * Axis.X * OneMinusCos - Sin * Axis.Y;

    Rotation.YAxis.X = Axis.Y * Axis.X * OneMinusCos - Sin * Axis.Z;
    FLOAT YY = Square(Axis.Y);
    Rotation.YAxis.Y = (YY + (1.0f - YY) * Cos);
    Rotation.YAxis.Z = Axis.Z * Axis.Y * OneMinusCos + Sin * Axis.X;

    Rotation.ZAxis.X = Axis.Z * Axis.X * OneMinusCos + Sin * Axis.Y;
    Rotation.ZAxis.Y = Axis.Z * Axis.Y * OneMinusCos - Sin * Axis.X;
    FLOAT ZZ = Square(Axis.Z);
    Rotation.ZAxis.Z = (ZZ + (1.0f - ZZ) * Cos);

    *this *= Rotation;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Driver_CoordsTranspose(FCoords *Out, const FCoords *C) { *Out = C->Transpose(); }
void Driver_CoordsRotate(FCoords *C, FLOAT Angle, const FVector *Axis)
{
    C->RotateAboutAxis(*Axis, Angle);
}
