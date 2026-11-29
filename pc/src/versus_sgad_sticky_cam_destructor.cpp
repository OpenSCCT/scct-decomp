// versus_sgad_sticky_cam_destructor.cpp -- the SGadStickyCam destructor of the Versus executable
#include "versus_build.h"
#include "versus_sgad_sticky_cam.h"

// ASGadStickyCam::~ASGadStickyCam
ASGadStickyCam::~ASGadStickyCam()
{
    ConditionalDestroy();
}
