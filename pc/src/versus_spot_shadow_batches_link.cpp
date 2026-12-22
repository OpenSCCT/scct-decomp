// versus_spot_shadow_batches_link.cpp -- link context for versus_spot_shadow_scene.cpp: the drawing
// of the static mesh batches (0x14b900), which takes its arguments and `this` on the stack

// The shadow scene declares the scene node as a class and the batch source as a struct. This
// declaration gives both files the same decorated name.
class FLevelSceneNode;
#include "versus_static_mesh_batch_render.cpp"
