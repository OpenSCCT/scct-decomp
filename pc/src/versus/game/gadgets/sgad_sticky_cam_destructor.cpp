// sgad_sticky_cam_destructor.cpp -- the SGadStickyCam destructor of the Versus executable
#include "../../build.h"
#include "sgad_sticky_cam.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASGadStickyCam::~ASGadStickyCam
ASGadStickyCam::~ASGadStickyCam()
{
    ConditionalDestroy();
}
