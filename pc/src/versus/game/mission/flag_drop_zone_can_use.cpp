// flag_drop_zone_can_use.cpp -- SBase.SFlagDropZoneInteraction CanUse script native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "../objects/interact_objects.h"
#include "../player/splayer_controller.h"
#include "../../script/frame.h"


#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASFlagDropZoneInteraction::execCanUse
// guess: the parameter is an object reference; the image shows only a zeroed four-byte value.
void ASFlagDropZoneInteraction::execCanUse(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UObject, Other);
    P_FINISH;
    *(DWORD *)Result = CanUse((ASPlayerController *)Other);
}
