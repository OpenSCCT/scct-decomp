// simple_natives.cpp -- Versus natives that read scalar parameters and call one method
//
// The called method is named after the native; its own name is not recorded.
#include "../build.h"
#include "script_frame.h"
#include "../engine/engine_classes.h"
#include "../game/sbase_classes.h"

// UCanvas::execRenderMotionTracking
void UCanvas::execRenderMotionTracking(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(class AHUD, HUD);
    P_GET_OBJECT(AMotionTrackingVision, Vision);
    P_GET_FLOAT(TimeSeconds);
    P_FINISH;
    RenderMotionTracking(HUD, Vision, TimeSeconds);
}

// ASWeaponDefense::execGetAccuracy
void ASWeaponDefense::execGetAccuracy(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FLOAT *)Result = GetAccuracy();
}

// ASGadget::execGetUniqueIDByClass
void ASGadget::execGetUniqueIDByClass(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = GetUniqueIDByClass();
}

// ASBasePawn::execExecuteAction
void ASBasePawn::execExecuteAction(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Action);
    P_FINISH;
    ExecuteAction(Action);
}
