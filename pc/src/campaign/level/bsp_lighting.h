// bsp_lighting.h -- lights the surfaces of a brush or a level: which lights reach a surface, and a picture of their
// shadows for each
//
// The names of the classes and functions are invented.
#ifndef CAMPAIGN_LEVEL_BSP_LIGHTING_H
#define CAMPAIGN_LEVEL_BSP_LIGHTING_H

#include "../actor/actor.h"
#include "level.h"
#include "model.h"

class UViewport;

// VIEW: part of ALight, to be joined with actor/lights.h
class ALightSource : public AActor {
public:
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual FLOAT GetRadius();                                  // 168: how far the light reaches; the name is invented
};

// The lights that reach a part of the level.
class FLightList : public TArray<AActor *> {
public:
    FLightList() {}
    FLightList(ULevel *Level, INT iLeaf);                                       // 0x1b5b40
    FLightList(ULevel *Level, const FLightList &Lights, INT iNode);             // 0x1b5a30
    FLightList(const FLightList &First, const FLightList &Second);              // 0x1b5bc0
};

// Lights a model for as long as it is constructed: 0x18 bytes.
class FBspLighting {
public:
    ULevel *Level;                  // 0x0
    UModel *Model;                  // 0x4
    TArray<FLightList> SurfLights;  // 0x8: the lights of each surface
    UViewport *Viewport;            // 0x14: the shadows are drawn to it

    FBspLighting(ULevel *InLevel, UModel *InModel);                             // 0x1b6410

private:
    void AssignLightMaps(INT iNode);                                            // 0x1b58e0
    FLightList GatherLights(INT iNode);                                         // 0x1b60c0
    void AddLights(INT iSurf, FLightList Lights);                               // 0x1b6060
    FLightMapSurface *PlaceLightMap(INT iSurf);                                 // 0x1b4dc0
    void LightSurface(INT iSurf);                                               // 0x1b5c30
};

#endif // CAMPAIGN_LEVEL_BSP_LIGHTING_H
