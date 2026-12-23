// versus_sgad_sticky_cam_destructor.cpp -- the SGadStickyCam destructor of the Versus executable
#include "versus_build.h"
#include "versus_sgad_sticky_cam.h"
#include "versus_memory_operators.h"

// ASGadStickyCam::~ASGadStickyCam
ASGadStickyCam::~ASGadStickyCam()
{
    ConditionalDestroy();
}
