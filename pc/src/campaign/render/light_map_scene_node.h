// light_map_scene_node.h -- the view from a light to a surface of the level, which is drawn to find its shadows
//
// The names of the classes are invented.
#ifndef CAMPAIGN_RENDER_LIGHT_MAP_SCENE_NODE_H
#define CAMPAIGN_RENDER_LIGHT_MAP_SCENE_NODE_H

#include "../level/model.h"
#include "cubemap_scene_nodes.h"

// What the light maps of all kinds of lights have in common: 0x240 bytes (table 0x110da26c).
class FLightSceneNode : public FLevelSceneNode {
public:
    FLightMapSurface *LightMap;     // 0x23c

    FLightSceneNode(UViewport *InViewport, AActor *Light, FLightMapSurface *InLightMap);    // 0x1b3680
    virtual ~FLightSceneNode() {}
    virtual void Render(FRenderInterface *RI, INT Option2, INT Option3);                    // 5: 0x1b47d0
    virtual UBOOL FilterActor(AActor *Actor);                                               // 9: 0x1b3720
};

// The view from a point, 0x24c bytes (table 0x110da298).
class FLightMapSceneNode : public FLightSceneNode {
public:
    FVector Base;                   // 0x240: the middle of the light map

    FLightMapSceneNode(UViewport *InViewport, AActor *Light, FBspSurf *Surf,
                       FLightMapSurface *InLightMap);                                       // 0x1b3a70
    virtual FConvexVolume GetViewFrustum();                                                 // 6: 0x1b4870
};

#endif // CAMPAIGN_RENDER_LIGHT_MAP_SCENE_NODE_H
