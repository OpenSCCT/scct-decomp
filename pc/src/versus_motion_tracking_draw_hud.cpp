// versus_motion_tracking_draw_hud.cpp -- SBase.SMotionTrackingVision DrawHUD script native
#include "versus_build.h"
#include "versus_unreal_script.h"
#include "versus_motion_tracking_render.h"

// SBase.SMotionTrackingVision, as far as execDrawHUD reads it.
class ASMotionTrackingVision : public AMotionTrackingVision {
public:
    virtual ~ASMotionTrackingVision();
    void execDrawHUD(FFrame &Stack, void *const Result);
};

// ASMotionTrackingVision::execDrawHUD
void ASMotionTrackingVision::execDrawHUD(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;
    Canvas->RenderMotionTracking(PlayerOwner->myHUD, this, Level->TimeSeconds);
}
