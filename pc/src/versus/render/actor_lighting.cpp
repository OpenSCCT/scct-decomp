// actor_lighting.cpp -- chooses the lights that an actor is drawn with (0x136240, 0x136260
// and 0x1363d0). An actor with bLightingVisibility keeps a cache of up to twelve lights, traces to
// each of them every 0.35 seconds and fades them in and out. Any other actor takes its brightest
// lights. A pawn also points its shadow away from the average of its visible lights.
// The function names are invented. Member names come from the script packages.
#include "actor_render_layout.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"

// UObject::IsKindOfClass (0x92b40), which the link expands here. Quick test
// before the walk over the super classes: two numbers of the class objects.
static inline UBOOL MightBeA(UObject *Object, UClass *Base)
{
    if (!Base || Object->GetClass() == Base)
        return 1;
    return Object->GetClass()->PrimeProduct % Base->Prime == 0;
}

enum { CID_ActorLightCache = 0x30 };
enum { MAX_CACHED_LIGHTS = 12, MAX_ACTOR_LIGHTS = 8 };
enum { TRACE_SUN_BLOCKER = 0x104, TRACE_SUN_WORLD = 0x382, TRACE_LIGHT = 0x386 };
#define LIGHT_FADE_TIME 0.35f
#define PI 3.1415926535897932f

// One light that an actor remembers from frame to frame.
#pragma pack(push, 4)
struct FCachedLight {
    AActor *Actor;
    INT Index;
    UClass *Class;
    DOUBLE Time;
    BITFIELD bRelevant : 1;
    BITFIELD bVisible : 1;
    BITFIELD bWasVisible : 1;
};
#pragma pack(pop)

struct FActorLightCache {
    FCachedLight Lights[MAX_CACHED_LIGHTS];
    INT NumLights;

    INT FindLight(AActor *Actor)
    {
        for (INT i = 0; i < NumLights; i++)
            if (Lights[i].Actor == Actor)
                return i;
        return INDEX_NONE;
    }
};

// 0x136290
void ComputeLightSortKey(FDynamicLight *Light, FDynamicActor *DynamicActor, FSphere BoundingSphere);

// CompareLightSortKeys (0x136240): brightest light first.
int __cdecl CompareLightSortKeys(const void *A, const void *B)
{
    return (*(FDynamicLight **)B)->SortKey - (*(FDynamicLight **)A)->SortKey;
}

// CompareCachedLights (0x136260): the same order for the lights of the cache.
int __cdecl CompareCachedLights(const void *A, const void *B)
{
    return ((FCachedLight *)B)->Actor->GetLightRenderData()->SortKey -
        ((FCachedLight *)A)->Actor->GetLightRenderData()->SortKey;
}

// SelectActorLights (0x1363d0)
FDynamicLightList *SelectActorLights(FLevelSceneNode *SceneNode, FDynamicActor *DynamicActor,
    FSphere BoundingSphere, FDynamicLight **Lights, INT NumLights)
{
    AActor *Actor = DynamicActor->Actor;
    FDynamicLightList *List = 0;
    if (Actor->bLightingVisibility) {
        QWORD CacheID = MakeCacheID(CID_ActorLightCache, Actor->Index);
        FMemCache::FCacheItem *CacheItem = 0;
        INT bNewCache = 0;
        FActorLightCache *Cache = (FActorLightCache *)GCache.Get(CacheID, CacheItem, 8);
        if (!Cache) {
            Cache = (FActorLightCache *)GCache.Create(
                CacheID, CacheItem, sizeof(FActorLightCache), 8, 0);
            Cache->NumLights = 0;
            bNewCache = 1;
        }

        // Drop the lights that are gone or out of reach.
        INT NumCached = 0;
        for (INT i = 0; i < Cache->NumLights; i++) {
            FCachedLight &Item = Cache->Lights[i];
            if (Item.Actor && Item.Actor == UObject::GetIndexedObject(Item.Index) &&
                Item.Class == Item.Actor->GetClass() && !Item.Actor->bDeleteMe &&
                Item.Actor->GetLightRenderData()) {
                if (NumCached != i)
                    Cache->Lights[NumCached] = Item;
                Cache->Lights[NumCached].bRelevant = 0;
                FDynamicLight *Light = Item.Actor->GetLightRenderData();
                ComputeLightSortKey(Light, DynamicActor, BoundingSphere);
                if (Light->SortKey > 0)
                    NumCached++;
            }
        }
        Cache->NumLights = NumCached;

        for (INT i = 0; i < NumLights; i++)
            ComputeLightSortKey(Lights[i], DynamicActor, BoundingSphere);
        qsort(Lights, NumLights, sizeof(FDynamicLight *), CompareLightSortKeys);

        for (INT i = 0; i < NumLights; i++) {
            FDynamicLight *Light = Lights[i];
            INT Index = Cache->FindLight(Light->Actor);
            if (Index == INDEX_NONE && Light->SortKey > 0) {
                if (Cache->NumLights < MAX_CACHED_LIGHTS) {
                    Index = Cache->NumLights++;
                } else {
                    INT LowestIndex = INDEX_NONE;
                    INT LowestKey = Light->SortKey;
                    for (INT j = 0; j < Cache->NumLights; j++) {
                        FDynamicLight *Other = Cache->Lights[j].Actor->GetLightRenderData();
                        if (Other->SortKey < LowestKey) {
                            LowestIndex = j;
                            LowestKey = Other->SortKey;
                        }
                    }
                    if (LowestIndex != INDEX_NONE)
                        Index = LowestIndex;
                }
                if (Index != INDEX_NONE) {
                    FCachedLight &Item = Cache->Lights[Index];
                    Item.Actor = Light->Actor;
                    Item.Index = Light->Actor->Index;
                    Item.Class = Light->Actor->GetClass();
                    Item.Time = -LIGHT_FADE_TIME;
                    Item.bVisible = 0;
                    Item.bWasVisible = 0;
                }
            }
            if (Index != INDEX_NONE)
                Cache->Lights[Index].bRelevant = 1;
        }
        qsort(Cache->Lights, Cache->NumLights, sizeof(FCachedLight), CompareCachedLights);

        // Trace to the lights whose last result is old enough.
        for (INT i = 0; i < Cache->NumLights; i++) {
            FCachedLight &Item = Cache->Lights[i];
            FDynamicLight *Light = Item.Actor->GetLightRenderData();
            if (SceneNode->Viewport->CurrentTime - LIGHT_FADE_TIME >= Item.Time) {
                FVector Center = BoundingSphere;
                FCheckResult Hit;
                Item.bWasVisible = Item.bVisible;
                if (Item.bRelevant) {
                    if (Item.Actor->bStatic) {
                        if (Light->Actor->LightEffect != LE_Sunlight) {
                            FVector End = Light->Position;
                            Item.bVisible = SceneNode->Level->SingleLineCheck(
                                Hit, Actor, End, Center, TRACE_LIGHT, GMath_Zero);
                        } else {
                            FVector End = Center - Light->Direction * 65536.f;
                            Item.bVisible = SceneNode->Level->SingleLineCheck(
                                Hit, Actor, End, Center, TRACE_SUN_BLOCKER, GMath_Zero);
                            if (Item.bVisible)
                                Item.bVisible = SceneNode->Level->SingleLineCheck(
                                    Hit, Actor, End, Center, TRACE_SUN_WORLD, GMath_Zero);
                        }
                    } else {
                        Item.bVisible = 1;
                    }
                } else {
                    Item.bVisible = 0;
                }
                if (Item.Actor->bDynamicLight)
                    Item.bWasVisible = Item.bVisible;
                Item.Time = SceneNode->Viewport->CurrentTime - bNewCache * LIGHT_FADE_TIME;
            }
        }

        INT MaxLights = Min<INT>(MAX_ACTOR_LIGHTS, Actor->MaxLights);
        INT NumVisible = 0;
        for (INT i = 0; i < Cache->NumLights; i++) {
            FCachedLight &Item = Cache->Lights[i];
            FDynamicLight *Light = Item.Actor->GetLightRenderData();
            if (NumVisible < MaxLights && (Item.bVisible || Item.bWasVisible)) {
                List = new (GSceneMem) FDynamicLightList(Light, List);
                NumVisible++;
            }
        }
        CacheItem->Unlock();

        // Aim the shadow of a pawn away from the average of its lights.
        APawn *Pawn = MightBeA(Actor, &APawn::PrivateStaticClass) ? Cast<APawn>(Actor) : 0;
        if (Pawn && Pawn->Shadow) {
            FVector LightPosition = GMath_Zero;
            FLOAT TotalWeight = 0.f;
            FLOAT TotalSquares = 0.f;
            FLOAT Darkness;
            if (!Actor->GlassEffect) {
                USkeletalMeshInstance *Instance = Actor->DrawType == DT_Mesh && Actor->Mesh ?
                    Cast<USkeletalMeshInstance>(Actor->Mesh->MeshGetInstance(Actor)) : 0;
                FVector Center = Instance ? Instance->GetBoneCoords(0, 0).Origin :
                    FVector(Actor->Location.X, Actor->Location.Y, Actor->Location.Z + 5.f);
                for (INT i = 0; i < Cache->NumLights; i++) {
                    FCachedLight &Item = Cache->Lights[i];
                    if ((Item.bVisible || Item.bWasVisible) && Item.Actor->bActorShadows) {
                        FDynamicLight *Light = Item.Actor->GetLightRenderData();
                        FLOAT Old = Item.bWasVisible ? 1.f : 0.f;
                        FLOAT New = Item.bVisible ? 1.f : 0.f;
                        FLOAT Weight = Old + (New - Old) *
                            ((SceneNode->Viewport->CurrentTime - Item.Time) *
                                (1.f / LIGHT_FADE_TIME));
                        Weight = Weight < 0.5f ? Weight * 2.f : 1.f;
                        Weight *= Item.Actor->LightBrightness;
                        if (Item.Actor->LightEffect == LE_Sunlight) {
                            LightPosition += (Center - Light->Direction) * Weight;
                            TotalWeight += Weight;
                            TotalSquares += Weight * Weight;
                        } else {
                            FLOAT Distance = (Light->Position - Center).Size();
                            if (Distance < Light->Radius) {
                                Weight *= 1.f - Distance / Light->Radius;
                                LightPosition += Light->Position * Weight;
                                TotalWeight += Weight;
                                TotalSquares += Weight * Weight;
                            }
                        }
                    }
                }
                if (TotalWeight != 0.f) {
                    LightPosition *= 1.f / TotalWeight;
                    TotalSquares *= 1.f / TotalWeight *
                        SceneNode->Level->GetLevelInfo()->ShadowDarknessScale;
                    Pawn->Shadow->LightDirection = (LightPosition - Center).SafeNormalInPlace();
                    Darkness = TotalSquares;
                } else {
                    Darkness = 0.f;
                }
            } else {
                Darkness = 0.f;
            }
            if (Pawn->Shadow->ShadowTexture) {
                Pawn->Shadow->ShadowTexture->LightDistance = Pawn->Shadow->LightDistance;
                Pawn->Shadow->ShadowTexture->LightDirection = Pawn->Shadow->LightDirection;
                Pawn->Shadow->ShadowTexture->ShadowDarkness =
                    Darkness > 255.f ? 255 : (BYTE)Darkness;

                FMatrix LocalToWorld;
                if (Actor->DrawType == DT_Mesh && Actor->Mesh)
                    LocalToWorld = Actor->Mesh->MeshGetInstance(Actor)->MeshToWorld();
                else
                    Actor->LocalToWorld(LocalToWorld);
                FSphere Bounds =
                    Actor->GetPrimitive()->GetRenderBoundingSphere(Actor).TransformBy(LocalToWorld);
                INT Size = Pawn->Shadow->ShadowTexture->USize;
                Pawn->Shadow->ShadowTexture->LightFOV =
                    appAtan2(Size * Bounds.W / (Size - 3), Pawn->Shadow->LightDistance) *
                    (2.f * 180.f / PI);
                Pawn->Shadow->SetDrawScale(
                    Bounds.W * 2.f / (Pawn->Shadow->ShadowTexture->USize - 3));
            }
        }
    } else {
        INT MaxLights = Min<INT>(MAX_ACTOR_LIGHTS, Actor->MaxLights);
        if (NumLights > MaxLights) {
            for (INT i = 0; i < NumLights; i++)
                ComputeLightSortKey(Lights[i], DynamicActor, BoundingSphere);
            qsort(Lights, NumLights, sizeof(FDynamicLight *), CompareLightSortKeys);
        }
        INT NumAdded = 0;
        for (INT i = 0; i < NumLights; i++) {
            FDynamicLight *Light = Lights[i];
            if (NumAdded < MaxLights) {
                List = new (GSceneMem) FDynamicLightList(Light, List);
                NumAdded++;
            }
        }
    }
    return List;
}

// Scaffolding for the link, not counted: two callers and escaped globals.
void Escape(void *);
void Driver_SelectActorLights(FLevelSceneNode *SceneNode, FDynamicActor *DynamicActor,
    FDynamicLight **Lights, INT NumLights)
{
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    Escape((void *)&GMath_Zero);
    Escape(&GMath);
    Escape(&GMalloc);
    Escape(&GCache);
    Escape(&UObject::GObjObjects);
    Escape(SelectActorLights(
        SceneNode, DynamicActor, DynamicActor->BoundingSphere, Lights, NumLights));
    Escape(SelectActorLights(
        SceneNode, DynamicActor + 1, DynamicActor->BoundingSphere, Lights + 1, NumLights));
}
