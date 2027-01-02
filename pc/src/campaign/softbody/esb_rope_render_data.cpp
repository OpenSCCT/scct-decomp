// esb_rope_render_data.cpp -- the tube that is drawn around a rope of particles
#include "esb_bodies.h"
#include "../game/objects/sb_rope_actor.h"
#include "soft_vertex_packing.h"

// UESBRope::BuildRenderData: lays a ring of vertices at each end of each link and closes both ends
// of the tube with a fan of triangles.
void UESBRope::BuildRenderData()
{
    AESBRopeActor *Actor = (AESBRopeActor *)Owner;
    INT NumLinks = Actor->nbSeg;
    FLOAT ScaleU = Actor->scaleU;
    FLOAT LengthV = Actor->lengthV;
    FLOAT Length = 0;
    INT NumVertices = (NumLinks * 2 + 2) * RingSize;

    if (IndexBuffer.Indices.Num() == 0) {
        INT NumIndices = (NumLinks + 1) * NumSides * 6;
        IndexBuffer.Indices.Empty(NumIndices);
        IndexBuffer.Indices.Add(NumIndices);
        INT Index = 0;
        for (INT i = 0; i < NumLinks; i++) {
            INT FirstRing = i * 2;
            for (INT j = 0; j < NumSides; j++) {
                IndexBuffer.Indices(Index++) = FirstRing * RingSize + j;
                IndexBuffer.Indices(Index++) = FirstRing * RingSize + j + 1;
                IndexBuffer.Indices(Index++) = (FirstRing + 1) * RingSize + j;
                IndexBuffer.Indices(Index++) = (FirstRing + 1) * RingSize + j;
                IndexBuffer.Indices(Index++) = FirstRing * RingSize + j + 1;
                IndexBuffer.Indices(Index++) = (FirstRing + 1) * RingSize + j + 1;
            }
        }
        INT FirstCap = NumLinks * RingSize * 2;
        for (INT j = 0; j < NumSides; j++) {
            IndexBuffer.Indices(Index++) = FirstCap + (j + 1) % NumSides + 1;
            IndexBuffer.Indices(Index++) = FirstCap + j + 1;
            IndexBuffer.Indices(Index++) = FirstCap;
        }
        INT LastCap = FirstCap + RingSize;
        for (INT j = 0; j < NumSides; j++) {
            IndexBuffer.Indices(Index++) = LastCap + j + 1;
            IndexBuffer.Indices(Index++) = LastCap + (j + 1) % NumSides + 1;
            IndexBuffer.Indices(Index++) = LastCap;
        }
        IndexBuffer.Revision++;
    }
    if (VertexStream.Vertices.Num() == 0)
        VertexStream.Vertices.Empty(NumVertices);
    VertexStream.Vertices.Reset();
    VertexStream.Vertices.Add(NumVertices);

    FVector Position;
    FVector Offset(0, 0, Actor->Radius);
    FVector Delta;
    FVector X, Y, Z;
    FLOAT V;
    FLOAT Fraction;

    // The first ring
    {
        X = (Particles(1).Location - Particles(0).Location).SafeNormal();
        if (Abs(X.X) < 0.99f)
            Y = (FVector(1, 0, 0) ^ X).SafeNormal();
        else
            Y = (FVector(0, 0, 1) ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        Y = (Z ^ X).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Particles(0).Location;
        INT FirstCap = NumLinks * RingSize * 2 + 1;
        for (INT j = 0; j < NumSides; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(j);
            FSoftBodyVertex &Cap = VertexStream.Vertices(FirstCap + j);
            Fraction = j * StepU;
            Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(Fraction * ScaleU);
            Vertex.V = PackTexCoord(0);
            Cap.Position = Position;
            Cap.Normal = PackNormal(-Coords.XAxis);
            Cap.U = PackTexCoord(Fraction * ScaleU);
            Cap.V = PackTexCoord(0);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(NumSides);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(0);
            }
            Coords.RotateAboutAxis(Coords.XAxis, StepAngle);
            Ring = Coords.Transpose();
        }
        FSoftBodyVertex &Middle = VertexStream.Vertices(FirstCap - 1);
        Middle.Position = Center;
        Middle.Normal = PackNormal(-Coords.XAxis);
        Middle.U = PackTexCoord(0 * ScaleU);
        Middle.V = PackTexCoord(0);
    }

    // The rings between, two at each place: the texture starts again with each link
    for (INT i = 1; i < NumLinks; i++) {
        Delta = Particles(i).Location - Particles(i - 1).Location;
        Length += Delta.Size();
        X = Delta.SafeNormal();
        FVector Middle;
        Middle = ((X + (Particles(i + 1).Location - Particles(i).Location).SafeNormal()) * 0.5f)
                     .SafeNormal();
        if (Middle.SizeSquared() > 0.01f)
            X = Middle;
        if (Abs(X.X) < 0.99f)
            Y = (FVector(1, 0, 0) ^ X).SafeNormal();
        else
            Y = (FVector(0, 0, 1) ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        Y = (Z ^ X).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Particles(i).Location;
        V = Length / LengthV;
        INT First = (i * 2 - 1) * RingSize;
        INT Second = First + RingSize;
        for (INT j = 0; j < NumSides; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(First + j);
            FSoftBodyVertex &Next = VertexStream.Vertices(Second + j);
            Fraction = j * StepU;
            Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(Fraction * ScaleU);
            Vertex.V = PackTexCoord(V);
            Next.Position = Position;
            Next.Normal = PackNormal(Coords.ZAxis);
            Next.U = PackTexCoord(Fraction * ScaleU);
            Next.V = PackTexCoord(0);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(First + NumSides);
                FSoftBodyVertex &LastNext = VertexStream.Vertices(Second + NumSides);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(V);
                LastNext.Position = Position;
                LastNext.Normal = PackNormal(Coords.ZAxis);
                LastNext.U = PackTexCoord(ScaleU);
                LastNext.V = PackTexCoord(0);
            }
            Coords.RotateAboutAxis(Coords.XAxis, StepAngle);
            Ring = Coords.Transpose();
        }
    }

    // The last ring
    {
        Delta = Particles(NumLinks).Location - Particles(NumLinks - 1).Location;
        Length += Delta.Size();
        X = Delta.SafeNormal();
        if (Abs(X.X) < 0.99f)
            Y = (FVector(1, 0, 0) ^ X).SafeNormal();
        else
            Y = (FVector(0, 0, 1) ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        Y = (Z ^ X).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Particles(NumLinks).Location;
        V = Length / LengthV;
        INT First = (NumLinks * 2 - 1) * RingSize;
        INT FirstCap = First + NumSides + RingSize + 2;
        for (INT j = 0; j < NumSides; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(First + j);
            FSoftBodyVertex &Cap = VertexStream.Vertices(FirstCap + j);
            Fraction = j * StepU;
            Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(Fraction * ScaleU);
            Vertex.V = PackTexCoord(V);
            Cap.Position = Position;
            Cap.Normal = PackNormal(Coords.XAxis);
            Cap.U = PackTexCoord(Fraction * ScaleU);
            Cap.V = PackTexCoord(V);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(First + NumSides);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(V);
            }
            Coords.RotateAboutAxis(Coords.XAxis, StepAngle);
            Ring = Coords.Transpose();
        }
        FSoftBodyVertex &Middle = VertexStream.Vertices(FirstCap - 1);
        Middle.Position = Center;
        Middle.Normal = PackNormal(Coords.XAxis);
        Middle.U = PackTexCoord(0 * ScaleU);
        Middle.V = PackTexCoord(V);
    }
    VertexStream.Revision++;
}
