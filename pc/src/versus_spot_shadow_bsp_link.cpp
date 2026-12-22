// versus_spot_shadow_bsp_link.cpp -- link context for versus_spot_shadow_scene.cpp: the drawing of
// one BSP section (0x14f5d0), which takes the render interface in EAX

// FAKEMATCH: the original is one TArray and one FArray for both files (0x14f5d0, 0x137f70). The
// recorded source calls FArray::Add out of line and the shadow scene expands it. With one name the
// linker would give the recorded source the wrong body.
#define TArray THitArray
#define FArray FHitSizeArray
#include "versus_vd8_item_0097.cpp"
