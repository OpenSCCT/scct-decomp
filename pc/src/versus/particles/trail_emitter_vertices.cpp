// trail_emitter_vertices.cpp -- the vertices of a trail emitter's ribbons
//
// The name of the stream class is invented: its vtable is at 0x10c0492c.
#include "trail_emitter_vertices.h"
#include "trail_emitter_types.h"
#include "../math/core_math.h"

#pragma pack(push, 4)

struct FTrailVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
};

// The vertices of one emitter, filled in when the device asks for them.
class FTrailVertexStream {
public:
    void GetStreamData(void *Dest);                         // slot 7

    void *unk_0;                                            // the vtable
    TArray<FTrailVertex> Vertices;
    unsigned __int64 CacheId;
    UTrailEmitter *Emitter;
    INT NumVertices;
    FSceneNode *SceneNode;
};

#pragma pack(pop)

// Writes two vertices for each point of every live trail, turned to face the camera.
// FAKEMATCH: the original has one GMath_Zero for this function and for FVector::SafeNormal. Here
// SafeNormal reads it under a second name (trail_emitter_vertices_link.cpp); with one name the link
// loads TrailIndex one instruction early at 0xc4d9b.
void FTrailVertexStream::GetStreamData(void *Dest)
{
    FVector CameraPosition = SceneNode->ViewOrigin;
    FVector ScreenOrigin = SceneNode->Deproject(FPlane(0, 0, 0, 1));
    // The two directions of the screen are left over: nothing below uses them.
    FVector ScreenUp =              // NOTE: original computes this and never uses it
        SceneNode->Deproject(FPlane(0, -1000, 0, 1)) - ScreenOrigin;
    FVector ScreenRight =           // NOTE: original computes this and never uses it
        SceneNode->Deproject(FPlane(1000, 0, 0, 1)) - ScreenOrigin;

    FTrailVertex *Vertex = (FTrailVertex *)Dest;
    INT TrailIndex = 0;
    for (INT i = 0; i < Emitter->ActiveParticles; i++) {
        INT NumPoints;
        if (!(Emitter->Particles(i).Flags & 1)
            || (NumPoints = Emitter->TrailInfo(i).NumPoints) <= 1)
            continue;

        INT Sheet = 0;
        if (Sheet >= (Emitter->UseCrossedSheets ? 2 : 1))
            continue;

        INT MaxPoints = Emitter->MaxPointsPerTrail;
        INT FirstPoint = i * MaxPoints;
        FParticleTrailData *TrailData = &Emitter->TrailData(0);
        do {
            TrailIndex = Emitter->TrailInfo(i).TrailIndex;
            FVector PreviousLocation = GMath_Zero;
            FVector Location;
            Location.X = TrailData[FirstPoint + TrailIndex].Location.X;
            Location.Y = TrailData[FirstPoint + TrailIndex].Location.Y;
            Location.Z = TrailData[FirstPoint + TrailIndex].Location.Z;
            FLOAT Size = TrailData[FirstPoint + TrailIndex].Size;
            FColor Color = TrailData[FirstPoint + TrailIndex].Color;
            TrailIndex--;
            if (TrailIndex < 0)
                TrailIndex += MaxPoints;
            FVector NextLocation = TrailData[FirstPoint + TrailIndex].Location;

            for (INT j = 0; j < NumPoints; j++) {
                FVector Direction;
                if (j == 0)
                    Direction = (NextLocation - Location).SafeNormal();
                else if (j == NumPoints - 1)
                    Direction = (Location - PreviousLocation).SafeNormal();
                else
                    Direction = (((NextLocation - Location) + (Location - PreviousLocation)) * 0.5f)
                                    .SafeNormal();

                FVector ViewDirection = (Location - CameraPosition).SafeNormal();
                FVector Side = (*GMath_UnitZ.Vector ^ Direction).SafeNormal();
                FLOAT Angle = Emitter->UseCrossedSheets
                                  ? 16384.f
                                  : (ViewDirection | Side) * Emitter->MaxTrailTwistAngle;
                FVector Offset = Emitter->UseCrossedSheets && !Sheet
                    ? Side
                    : Side.RotateAngleAxis((INT)Angle, Direction).SafeNormal();
                Offset.X *= Size;
                Offset.Y *= Size;
                Offset.Z *= Size;

                Vertex->Position = Location + Offset;
                Vertex->Color = Color;
                Vertex->U = j / (FLOAT)NumPoints;
                Vertex->V = 1.f;
                Vertex++;
                Vertex->Position = Location - Offset;
                Vertex->Color = Color;
                Vertex->U = j / (FLOAT)NumPoints;
                Vertex->V = 0.f;
                Vertex++;

                PreviousLocation = Location;
                Location = NextLocation;
                MaxPoints = Emitter->MaxPointsPerTrail;
                FirstPoint = i * MaxPoints;
                TrailData = &Emitter->TrailData(0);
                Size = TrailData[FirstPoint + TrailIndex].Size;
                Color = TrailData[FirstPoint + TrailIndex].Color;
                TrailIndex--;
                if (TrailIndex < 0)
                    TrailIndex += MaxPoints;
                NextLocation = TrailData[FirstPoint + TrailIndex].Location;
            }
            Sheet++;
        } while (Sheet < (Emitter->UseCrossedSheets ? 2 : 1));
    }
}

// Scaffolding for the link, not part of the unit.
void (FTrailVertexStream::*GDriverVertices)(void *) = &FTrailVertexStream::GetStreamData;
