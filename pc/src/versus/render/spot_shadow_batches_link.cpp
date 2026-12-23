// spot_shadow_batches_link.cpp -- link context for render/spot_shadow_scene.cpp: the drawing
// of the static mesh batches (0x14b900), which takes its arguments and `this` on the stack

// The shadow scene declares the scene node as a class and the batch source as a struct. This
// declaration gives both files the same decorated name.
class FLevelSceneNode;
#include "../static_mesh/batch_render.cpp"
