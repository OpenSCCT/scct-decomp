// rope_render_data.cpp -- UERope lays a tube of six sides around its links
#include "../core/array_archive.h"
#include "../level/level.h"
#include "rope_actor.h"
#include "soft_vertex_packing.h"

// UERope::BuildRenderData: lays a ring of seven vertices around each point of the rope, the first
// and the last at one place, and joins the rings with triangles. The name is invented.
void UERope::BuildRenderData(AERopeActor *Owner)
{
    FLOAT ScaleU = Owner->scaleU;
    FLOAT LengthV = Owner->lengthV;
    FLOAT Length = 0;
    INT NumVertices = (NumLinks + 1) * 7;

    if (IndexBuffer.Indices.Num() == 0) {
        INT NumIndices = NumLinks * 36;
        IndexBuffer.Indices.Empty(NumIndices);
        IndexBuffer.Indices.Add(NumIndices);
        INT Index = 0;
        for (INT i = 0; i < NumLinks; i++) {
            for (INT j = 0; j < 6; j++) {
                IndexBuffer.Indices(Index++) = i * 7 + j;
                IndexBuffer.Indices(Index++) = i * 7 + j + 1;
                IndexBuffer.Indices(Index++) = i * 7 + j + 7;
                IndexBuffer.Indices(Index++) = i * 7 + j + 7;
                IndexBuffer.Indices(Index++) = i * 7 + j + 1;
                IndexBuffer.Indices(Index++) = i * 7 + j + 8;
            }
        }
        IndexBuffer.Revision++;
    }
    if (VertexStream.Vertices.Num() == 0)
        VertexStream.Vertices.Empty(NumVertices);
    VertexStream.Vertices.Reset();
    VertexStream.Vertices.Add(NumVertices);

    FVector Offset(0, 0, Owner->Radius);
    FVector Delta;
    FVector X, Y, Z;
    FLOAT V;

    // The first ring
    {
        X = (Points[1] - Points[0]).SafeNormal();
        if (Abs(X.Z) < 0.99f)
            Z = FVector(0, 0, 1);
        else
            Z = FVector(1, 0, 0);
        Y = (Z ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Points[0];
        INT First = 0;
        for (INT j = 0; j < 6; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(First + j);
            FVector Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(ScaleU * (j * 0.1666667f));
            Vertex.V = PackTexCoord(0);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(First + 6);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(0);
            }
            Coords.RotateAboutAxis(Coords.XAxis, PI / 3);
            Ring = Coords.Transpose();
        }
    }

    // The rings between, each across the mean of the two links that meet there
    for (INT i = 1; i < NumLinks; i++) {
        Delta = Points[i] - Points[i - 1];
        Length += Delta.Size();
        X = Delta.SafeNormal();
        FVector Middle;
        Middle = ((X + (Points[i + 1] - Points[i]).SafeNormal()) * 0.5f).SafeNormal();
        if (Middle.SizeSquared() > 0.01f)
            X = Middle;
        if (Abs(X.Z) < 0.99f)
            Z = FVector(0, 0, 1);
        else
            Z = FVector(1, 0, 0);
        Y = (Z ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Points[i];
        V = Length / LengthV;
        INT First = i * 7;
        for (INT j = 0; j < 6; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(First + j);
            FVector Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(ScaleU * (j * 0.1666667f));
            Vertex.V = PackTexCoord(V);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(First + 6);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(V);
            }
            Coords.RotateAboutAxis(Coords.XAxis, PI / 3);
            Ring = Coords.Transpose();
        }
    }

    // The last ring
    {
        Delta = Points[NumLinks] - Points[NumLinks - 1];
        Length += Delta.Size();
        X = Delta.SafeNormal();
        if (Abs(X.Z) < 0.99f)
            Z = FVector(0, 0, 1);
        else
            Z = FVector(1, 0, 0);
        Y = (Z ^ X).SafeNormal();
        Z = (X ^ Y).SafeNormal();
        FCoords Coords(FVector(0, 0, 0), X, Y, Z);
        FCoords Ring = Coords.Transpose();
        FVector Center = Points[NumLinks];
        V = Length / LengthV;
        INT First = NumLinks * 7;
        for (INT j = 0; j < 6; j++) {
            FSoftBodyVertex &Vertex = VertexStream.Vertices(First + j);
            FVector Position = Offset.TransformPointBy(Ring) + Center;
            Vertex.Position = Position;
            Vertex.Normal = PackNormal(Coords.ZAxis);
            Vertex.U = PackTexCoord(ScaleU * (j * 0.1666667f));
            Vertex.V = PackTexCoord(V);
            if (j == 0) {
                FSoftBodyVertex &Last = VertexStream.Vertices(First + 6);
                Last.Position = Position;
                Last.Normal = PackNormal(Coords.ZAxis);
                Last.U = PackTexCoord(ScaleU);
                Last.V = PackTexCoord(V);
            }
            Coords.RotateAboutAxis(Coords.XAxis, PI / 3);
            Ring = Coords.Transpose();
        }
    }
    VertexStream.Revision++;
}
