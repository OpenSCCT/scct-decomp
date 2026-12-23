// render_level_scene_shadow_lights_link.cpp -- the spot shadow lights, as context
//
// Never a unit. The defines keep its types apart from those of render/render_level_scene.h.
struct FViewFrustum;
class FDynamicLight;
#define FConvexVolume FViewFrustum

#include "spot_shadow.cpp"
