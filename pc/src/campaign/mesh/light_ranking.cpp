// light_ranking.cpp -- which lights count most for a mesh
//
// The names of the structures and of the functions are invented.
#include "../actor/lights.h"
#include "../core/quick_sort.h"
#include "../math/app_math.h"

// A light as an instance of a mesh remembers it: 0x90 bytes or more.
struct FMeshLight {
    ALight *Actor;                          // 0x0
    BYTE    unk_4[0x20];
    FVector Position;                       // 0x24
    BYTE    unk_30[0x58];
    FLOAT   Score;                          // 0x88
    FLOAT   OtherScore;                     // 0x8c
};

// An entry of a list of lights.
struct FMeshLightLink {
    FMeshLight     *Light;
    FMeshLightLink *Next;
};

// A light with how much it counts.
struct FLightScore {
    FMeshLight *Light;
    FLOAT       Score;
};

enum { MAX_RANKED_LIGHTS = 32 };
extern FLightScore GRankedLights[MAX_RANKED_LIGHTS];            // 0x111f8b10
extern FLightScore GRankedOtherLights[MAX_RANKED_LIGHTS];       // 0x111f8c10

// Compare: puts the light that counts more first
UBOOL Compare(const FLightScore &A, const FLightScore &B)
{
    return A.Score < B.Score;
}

// GetLightStrength: what a light of a radius gives at a place, 0 at its border
__forceinline FLOAT GetLightStrength(const FVector &Place, const FVector &LightPlace, FLOAT Radius, FLOAT Brightness)
{
    FVector Delta = Place - LightPlace;
    FLOAT Distance = appSqrt(Delta | Delta);
    FLOAT Near = Distance > 0.5f ? 1.f / Distance : 2.f;
    FLOAT Border = 1.f / Radius;
    FLOAT Strength = (Near * 2.f - Near * Near * 0.5f) - (Border * 2.f - Border * Border * 0.5f);
    if (Strength < 0.f)
        Strength = 0.f;
    return Strength * Brightness;
}

// ScoreLight: how much a light counts at a place
__forceinline FLOAT ScoreLight(FMeshLight *Light, const FVector &Place)
{
    Light->Score = GetLightStrength(Place, Light->Position, Light->Actor->DiffuseRadius, Light->Actor->LightBrightness);
    return Light->Score;
}

// ScoreOtherLight: the same for the other score
__forceinline FLOAT ScoreOtherLight(FMeshLight *Light, const FVector &Place)
{
    Light->OtherScore = GetLightStrength(Place, Light->Position, Light->Actor->DiffuseRadius, Light->Actor->LightBrightness);
    return Light->OtherScore;
}

// Retail has a copy of each of the three that nothing calls.
extern FLOAT (*const GetLightStrengthCopy)(const FVector &, const FVector &, FLOAT, FLOAT) = GetLightStrength;
extern FLOAT (*const ScoreLightCopy)(FMeshLight *, const FVector &) = ScoreLight;
extern FLOAT (*const ScoreOtherLightCopy)(FMeshLight *, const FVector &) = ScoreOtherLight;

// RankLights: brings the lights that count most to the front of the list when there are more than four
void RankLights(FMeshLightLink *List, const FVector &Place)
{
    if (!List)
        return;
    DWORD Num = 0;
    for (FMeshLightLink *Link = List; Link && Num < MAX_RANKED_LIGHTS; Link = Link->Next) {
        GRankedLights[Num].Light = Link->Light;
        GRankedLights[Num].Score = ScoreLight(Link->Light, Place);
        Num++;
    }
    if (Num > 4) {
        Sort(GRankedLights, Num);
        for (DWORD i = 0; i < Num; i++) {
            List->Light = GRankedLights[i].Light;
            List = List->Next;
        }
    }
}

// RankOtherLights: the same for the other score
void RankOtherLights(FMeshLightLink *List, const FVector &Place)
{
    if (!List)
        return;
    DWORD Num = 0;
    for (FMeshLightLink *Link = List; Link && Num < MAX_RANKED_LIGHTS; Link = Link->Next) {
        GRankedOtherLights[Num].Light = Link->Light;
        GRankedOtherLights[Num].Score = ScoreOtherLight(Link->Light, Place);
        Num++;
    }
    if (Num > 4) {
        Sort(GRankedOtherLights, Num);
        for (DWORD i = 0; i < Num; i++) {
            List->Light = GRankedOtherLights[i].Light;
            List = List->Next;
        }
    }
}
