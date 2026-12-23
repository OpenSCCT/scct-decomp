// splitter_mouse_move.cpp -- UGUISplitter::MouseMove

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "gui_controls.h"

struct FGuid;
struct FStateFrame;
class UClass;

enum EMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

enum EGUISplitterType {
    SPLIT_Vertical   = 0,
    SPLIT_Horizontal = 1
};

FLOAT Clamp(FLOAT Value, FLOAT Min, FLOAT Max);

// UGUISplitter::MouseMove
UBOOL UGUISplitter::MouseMove(INT XDelta, INT YDelta)
{
    if (MenuState == MSAT_Pressed && bCaptureMouse)
        delegateOnCapturedMouseMove((FLOAT)XDelta, (FLOAT)YDelta);

    if (!Controller)
        return 1;

    if (MenuState == MSAT_Pressed) {
        switch (SplitOrientation) {
        case SPLIT_Vertical:
            SplitPosition = Clamp((Controller->MouseY - ActualTop()) / ActualHeight(), 0.0f, 1.0f);
            break;
        case SPLIT_Horizontal:
            SplitPosition = Clamp((Controller->MouseX - ActualLeft()) / ActualWidth(), 0.0f, 1.0f);
            break;
        }

        SplitterUpdatePositions();
        return 0;
    }

    bCaptureMouse = 0;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void ExternalSink(FLOAT);
void Escape(void *);

// UGUISplitter::SplitterUpdatePositions
void UGUISplitter::SplitterUpdatePositions()
{
    if (bVisible && Controls.Num() >= 2 && Controls(0) && Controls(1)) {
        ExternalSink(ActualWidth());
        ExternalSink(ActualHeight());
        ExternalSink(ActualLeft());
        ExternalSink(ActualTop());
    }
}

void Driver_15f720(UGUISplitter *S, INT XDelta, INT YDelta)
{
    UGUISplitter Local;
    Escape(&Local);
    S->MouseMove(XDelta, YDelta);
}
