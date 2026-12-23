// w4_item_0132.cpp -- UGUIComponent::ActualLeft (Versus RVA 0x159120)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../engine/interactions.h"
#include "gui_core.h"

struct FGuid;
struct FStateFrame;
class UClass;
class UClient;
class UViewport;

class UViewport : public UObject {
public:
    BYTE unk_28[0x78];
    INT  SizeX;
    INT  SizeY;
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;
};

// UGUIComponent::ActualLeft
FLOAT UGUIComponent::ActualLeft()
{
    if (!Controller || !Controller->Master || !Controller->Master->Client ||
        !Controller->Master->Client->Viewports.Num() || !Controller->Master->Client->Viewports(0))
        return 0.0f;

    if (WinLeft <= 1.0f) {
        if (bBoundToParent && MenuOwner)
            return MenuOwner->ActualLeft() + MenuOwner->ActualWidth() * WinLeft;
        else
            return Controller->Master->Client->Viewports(0)->SizeX * WinLeft;
    } else {
        if (bBoundToParent && MenuOwner)
            return MenuOwner->ActualLeft() + WinLeft;
        else
            return WinLeft;
    }
}
