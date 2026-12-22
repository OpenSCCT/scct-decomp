// versus_sbase_hud_enhanced_reality.cpp -- the marks that the HUD puts over the scene
#include "versus_sbase_hud_drawing_layout.h"

// ASHud::DrawEnhancedReality (name invented)
void ASHud::DrawEnhancedReality(UCanvas *Canvas)
{
    if (EnhancedRealityLevel == 1)
        UnkFunc_10af8c00(Canvas, 0);
    UnkFunc_10afb090(Canvas);
    DrawReticuleSpot(Canvas);
    Canvas->RenderMotionTracking(
        this, ((ASPlayerController *)PlayerOwner)->Goggle->MotionTrackingVision,
        Level->TimeSeconds);
}

// Scaffolding for the link, not part of the unit.
void Driver_HudEnhancedReality(ASHud *Hud, UCanvas *Canvas)
{
    Hud->DrawEnhancedReality(Canvas);
    Hud[1].DrawEnhancedReality(Canvas + 1);
}
