// w4_item_0133.cpp -- Versus RVA 0x1591e0 (UGUIComponent::ActualTop)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../engine/interactions.h"
#include "gui_core.h"

struct FGuid;

class UEngine;

class UViewport : public UObject
{
public:
    BYTE unk_28[0x78];
    INT SizeX;
    INT SizeY;
};

class UClient : public UObject
{
public:
    UEngine *Engine;
    TArray<UViewport *> Viewports;
};

// UGUIComponent::ActualTop -- returns the component's top coordinate in viewport pixels.
FLOAT UGUIComponent::ActualTop()
{
    if (!Controller || !Controller->Master || !Controller->Master->Client ||
        !Controller->Master->Client->Viewports.Num() || !Controller->Master->Client->Viewports(0))
        return 0.0f;

    if (WinTop <= 1.0f) {
        if (bBoundToParent && MenuOwner)
            return (WinTop * MenuOwner->ActualHeight()) + MenuOwner->ActualTop();
        return WinTop * Controller->Master->Client->Viewports(0)->SizeY;
    }

    if (bBoundToParent && MenuOwner)
        return MenuOwner->ActualTop() + WinTop;

    return WinTop;
}
