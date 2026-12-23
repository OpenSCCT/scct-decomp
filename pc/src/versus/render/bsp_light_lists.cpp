// bsp_light_lists.cpp -- links a dynamic light to the BSP nodes that it reaches

#include "../core/mem_stack_includes.h"
#include "../collision/level_trace_vector.h"
#include "../core/integer_types.h"

template <class T> inline T Abs(const T A) { return (A < (T)0) ? -A : A; }
template <class T> inline T Square(const T A) { return A * A; }

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FPlane &P) : FVector(P.X, P.Y, P.Z), W(P.W) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

// Distance between two points, squared. The bytes add the terms in this order.
inline FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    FVector Delta = V2 - V1;
    return Delta.Y * Delta.Y + Delta.X * Delta.X + Delta.Z * Delta.Z;
}

class AActor {
public:
    BYTE unk_0[0x174];
    FLOAT LightRadius; // 0x174
};

class FDynamicLight {
public:
    AActor *Actor;     // 0x00
    BYTE unk_4[0x14];
    FVector Position;  // 0x18
};

// One light in the list of a BSP node.
struct FDynamicLightLink {
    FDynamicLight *Light;    // 0x00
    FDynamicLightLink *Next; // 0x04

    FDynamicLightLink(FDynamicLight *InLight, FDynamicLightLink *InNext)
        : Light(InLight), Next(InNext) {}
};

struct FBspNode {
    FPlane Plane;           // 0x00
    FPlane ExclusiveSphere; // 0x10
    BYTE unk_20[0x30];
    SWORD iSection;         // 0x50
};

struct FLevelRenderState {
    BYTE unk_0[0x28c];
    FDynamicLightLink **LightLists; // 0x28c, one list per iSection
};

// AddLightToNode (name invented): adds Light to the list of Node when its radius reaches both the
// plane and the bounding sphere of the node.
__declspec(noinline) void AddLightToNode(
    FDynamicLight *Light, FBspNode *Node, FLevelRenderState *State)
{
    if (Abs(Node->Plane.PlaneDot(Light->Position)) < Light->Actor->LightRadius &&
        FDistSquared(Node->ExclusiveSphere, Light->Position) <
            Square(Node->ExclusiveSphere.W + Light->Actor->LightRadius)) {
        for (FDynamicLightLink *Link = State->LightLists[Node->iSection]; Link;
             Link = Link->Next) {
            if (Link->Light == Light)
                return;
        }
        State->LightLists[Node->iSection] =
            new (GSceneMem) FDynamicLightLink(Light, State->LightLists[Node->iSection]);
    }
}

// Link scaffolding, not part of any unit.
void Escape(void *);

void Driver_LightLists(
    FLevelRenderState *State, FBspNode *Nodes, FDynamicLight *Lights, INT NumLights, INT NumNodes)
{
    Escape(&GSceneMem);
    for (INT Light = 0; Light < NumLights; Light++) {
        for (INT Node = 0; Node < NumNodes; Node++) {
            Escape(Nodes);
            AddLightToNode(&Lights[Light], &Nodes[Node], State);
        }
    }
}
