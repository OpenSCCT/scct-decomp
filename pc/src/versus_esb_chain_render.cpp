// versus_esb_chain_render.cpp -- draws a soft body chain
#include "versus_esb_chain_render.h"

// UESBChain::Render: slot 21. A chain with a link mesh is drawn as one mesh for each link, turned
// to lie along it. A chain without one is drawn as the lines between its particles.
void UESBChain::Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                       FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                       FRenderInterface *RI)
{
    UESoftBody::Render(DynamicActor, SceneNode, Lights, Projectors, RI);

    AActor *Actor = DynamicActor->Actor;
    UStaticMesh *LinkMesh = Owner->LinkMesh;
    if (LinkMesh) {
        FMatrix LocalToWorld;
        Actor->LocalToWorld(LocalToWorld);
        FCoords Coords(GMath_Zero);
        for (INT i = 0; i < Constraints.Num(); i++) {
            Coords.Origin = Particles(i).Location;
            FVector Direction = Particles(i + 1).Location - Particles(i).Location;
            Coords.ZAxis = Direction;
            if (Direction.IsZero())
                Coords.ZAxis.Z = 1.0f;
            else
                Coords.ZAxis = -Direction.UnsafeNormal();
            Coords.XAxis = GMath_UnitX;
            if (Abs(Coords.ZAxis | Coords.XAxis) > 0.99f) {
                FLOAT Temp = Coords.XAxis.X;
                Coords.XAxis.X = Coords.XAxis.Y;
                Coords.XAxis.Y = Temp;
            }
            Coords.YAxis = Coords.ZAxis ^ Coords.XAxis;
            Coords.YAxis.Normalize();
            Coords.XAxis = Coords.YAxis ^ Coords.ZAxis;
            Coords.XAxis.Normalize();

            DynamicActor->LocalToWorld = Coords.Transpose().Matrix() * LocalToWorld;
            DynamicActor->Actor->DrawType = DT_StaticMesh;
            DynamicActor->Actor->StaticMesh = LinkMesh;
            DynamicActor->Render(SceneNode, Lights, 0, RI, 0, 0);
        }
        DynamicActor->Actor->DrawType = DT_SoftBody;
    } else {
        FMatrix LocalToWorld;
        RI->SetTransform(0, Actor->LocalToWorld(LocalToWorld));
        FLineBatcher Lines(RI, 1);
        FColor Color;
        if (DynamicActor->Actor->bSelected)
            Color = FColor(128, 0, 0);
        else
            Color = FColor(20, 20, 20);
        for (INT i = 0; i < Constraints.Num(); i++)
            Lines.DrawLine(Particles(Constraints(i).ParticleA).Location,
                           Particles(Constraints(i).ParticleB).Location, Color);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Where) { return Where; }
void Driver_ChainRender(EInternal *Where)
{
    Escape(&GMalloc);
    Escape(new (Where) UESBChain);
}
