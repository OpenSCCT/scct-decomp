// splitter_update_positions.cpp -- Versus GUI splitter position update

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_controls.h"

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;

enum EGUISplitterType {
    SPLIT_Vertical   = 0,
    SPLIT_Horizontal = 1
};

// UGUISplitter::SplitterUpdatePositions
void UGUISplitter::SplitterUpdatePositions()
{
    if (!bVisible)
        return;

    if (Controls.Num() < 2)
        return;

    if (Controls(0) == 0 || Controls(1) == 0)
        return;

    FLOAT W = ActualWidth();
    FLOAT H = ActualHeight();

    switch (SplitOrientation) {
    case SPLIT_Vertical: {
        FLOAT H1 = (H - SplitAreaSize) * SplitPosition;
        Controls(0)->SetDims(W, H1, 0.0f, 0.0f);
        Controls(1)->SetDims(W, H - H1 - SplitAreaSize, 0.0f, H1 + SplitAreaSize);
        break;
    }
    case SPLIT_Horizontal: {
        FLOAT W1 = (W - SplitAreaSize) * SplitPosition;
        Controls(0)->SetDims(W1, H, 0.0f, 0.0f);
        Controls(1)->SetDims(W - W1 - SplitAreaSize, H, W1 + SplitAreaSize, 0.0f);
        break;
    }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_15f390(UGUISplitter *Splitter)
{
    Escape(Splitter);
    Splitter->SplitterUpdatePositions();
}
