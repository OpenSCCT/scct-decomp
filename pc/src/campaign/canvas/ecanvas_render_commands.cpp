// ecanvas_render_commands.cpp -- ECanvas render commands consumed by the PC interpreter
#include "../script/script_frame.h"
#include "ucanvas.h"
#include "../object/class.h"
#include "../game/hud/echelon_canvas.h"

class APlayerController;

// Constructs the game's canvas over a copy of its defaults (0x332ff0). The name is invented.
void ConstructECanvas(void *Place)
{
    new(Place) UECanvas;
}

// UECanvas::execDrawPlayerPortal
void UECanvas::execDrawPlayerPortal(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APlayerController, Player);
    P_GET_INT_OPTX(ClearFlags, 0);
    P_FINISH;
}

// UECanvas::execSetRenderState
void UECanvas::execSetRenderState(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(State);
    P_GET_UBOOL(Value);
    P_FINISH;
}

// UECanvas::execSetRenderTarget
void UECanvas::execSetRenderTarget(FFrame &Stack, RESULT_DECL)
{
    EPortalTarget Handle = CBUFFER;
    Stack.Step(Stack.Object, &Handle);
    P_FINISH;
}
