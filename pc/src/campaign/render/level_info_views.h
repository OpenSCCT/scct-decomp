// level_info_views.h -- what ALevelInfo needs of classes whose own headers lack it
#ifndef CAMPAIGN_RENDER_LEVEL_INFO_VIEWS_H
#define CAMPAIGN_RENDER_LEVEL_INFO_VIEWS_H

#include "../math/bspline.h"
#include "../actor/level_infos.h"
#include "../engine/weather.h"

// VIEW: part of FBSpline, to be joined with math/bspline.h
struct FBSplineCurve : public FBSpline {
    FBSplineCurve();                                                                            // 0x400e50
    void Init(INT Points, INT Degree, const TArray<FVector> &ControlPoints, INT Resolution);    // 0x400d80
    void GetPoint(INT Index, FVector &Point);                                                   // 0x400b40
};

// VIEW: part of UENavMesh, to be joined with navigation/nav_mesh.h. The name of the method is invented.
class UENavMesh : public UObject {
public:
    void ApplyDynamicEvent(FsDynamicEvent *Event, UBOOL bOnDestroy);                            // 0x167100
};

// VIEW: part of ANavMeshActor, to be joined with navigation/nav_mesh_actor.h
class ANavMeshActor : public AActor {
public:
    BYTE unk_2b4[0x98];
    UENavMesh *NavMesh;         // 0x34c
};

// VIEW: part of UWeather, to be joined with engine/weather.h. The names of the methods are invented.
class UWeatherOfLevel : public UWeather {
public:
    UBOOL IsEditorOnly();                                      // 0x12c7a0: always 0
    void Start(ALevelInfo *InLevel, UBOOL bGlobal);         // 0x12e5f0
};

#endif // CAMPAIGN_RENDER_LEVEL_INFO_VIEWS_H
