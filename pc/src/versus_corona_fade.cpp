// versus_corona_fade.cpp -- the coronas' entries: reset, visibility test and fading in (Versus)
#include "versus_corona_fade.h"

// 0x112e30: FCoronaRenderer constructor
__declspec(noinline) FCoronaRenderer::FCoronaRenderer()
{
    Reset();
}

// 0x112e60: FCoronaRenderer::Reset. Forgets every corona and light.
__declspec(noinline) void FCoronaRenderer::Reset()
{
    FadeRate = 0.f;
    LastRenderTime = 0.;
    FirstFreeEntry = 0;
    NumLights = 0;
    appMemzero(Entries, sizeof(Entries));
    appMemzero(Lights, sizeof(Lights));
}

// 0x112f60: FCoronaRenderer::IsHidden. Traces from the eye to the light, about three times a
// second for a corona that has an entry.
UBOOL FCoronaRenderer::IsHidden(FPlayerSceneNode *SceneNode, AActor *Actor)
{
    UBOOL bHidden;
    UBOOL bTraced = 0;
    INT i;
    for (i = 0; i < MAX_CORONAS; i++)
        if (Entries[i].Actor == Actor)
            break;
    if (i < MAX_CORONAS && LastRenderTime - Entries[i].LastTraceTime < (appFrand() + 1.f) * 0.33f) {
        bHidden = Entries[i].bVisible;
    } else {
        bHidden = 0;
        if (Actor->bDirectional) {
            FVector Direction;
            if (Actor->LightEffect == 0x16)
                Direction = Actor->GetRender()->Location - SceneNode->ViewOrigin;
            else
                Direction = Actor->Location - SceneNode->ViewOrigin;
            Direction.Normalize();
            FVector Facing = (GMath.UnitCoords / Actor->Rotation).XAxis;
            if ((Direction | -Facing) < 1.f - Actor->LightCone / 256.f)
                bHidden = 1;
        }
        if (!bHidden) {
            FCheckResult Hit;
            AActor *Ignored = SceneNode->Viewport->Actor->bBehindView ? 0 : SceneNode->ViewActor;
            ULevel *Level = Actor->XLevel;
            bHidden = !Level->SingleLineCheck(Hit, Ignored, Actor->Location, SceneNode->ViewOrigin,
                                              0x42287, GMath_Zero);
        }
        bTraced = 1;
    }
    if (i < MAX_CORONAS) {
        Entries[i].bVisible = bHidden;
        if (bTraced)
            Entries[i].LastTraceTime = LastRenderTime;
    }
    return bHidden;
}

// 0x113200: FCoronaRenderer::UpdateLight. Brightens a visible light's corona, giving it an entry
// when it has none.
void FCoronaRenderer::UpdateLight(FPlayerSceneNode *SceneNode, AActor *Actor, FLOAT Rate)
{
    if (Actor && Actor->bCorona && Actor->Skins.Num() && CastTexture(Actor->Skins(0))
        && !Actor->bDeleteMe && !IsHidden(SceneNode, Actor)) {
        INT i;
        for (i = 0; i < MAX_CORONAS; i++)
            if (Entries[i].Actor == Actor)
                break;
        if (i < MAX_CORONAS) {
            Entries[i].Brightness =
                Min(1.f, Entries[i].Brightness + Rate * Entries[i].Actor->unk_258 * 2.f);
        } else {
            while (FirstFreeEntry < MAX_CORONAS && Entries[FirstFreeEntry].Actor)
                FirstFreeEntry++;
            if (FirstFreeEntry < MAX_CORONAS) {
                Entries[FirstFreeEntry].Actor = Actor;
                Entries[FirstFreeEntry].ActorIndex = Actor->XLevel->GetActorIndex(Actor);
                Entries[FirstFreeEntry].Brightness =
                    Min(1.f, Rate * Entries[FirstFreeEntry].Actor->unk_258 * 2.f);
                Entries[FirstFreeEntry].bVisible = 0;
                Entries[FirstFreeEntry].LastTraceTime = LastRenderTime;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
struct FCoronaRendererHolder {
    INT unk_00;
    FCoronaRenderer Coronas;
};
void *__cdecl operator new(unsigned int Size);
void *Driver_corona_fade() { return new FCoronaRendererHolder; }
void Driver_corona_reset(FCoronaRenderer *Renderer) { Renderer->Reset(); }
