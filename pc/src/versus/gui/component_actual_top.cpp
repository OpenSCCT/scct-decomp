// w4_item_0133.cpp -- Versus RVA 0x1591e0 (UGUIComponent::ActualTop)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../engine/interactions.h"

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

class UGUIController : public UInteraction
{
public:
};

class UGUI : public UObject
{
public:
    UGUIController *Controller;
};

class UGUIComponent : public UGUI
{
public:
    virtual void PreDraw();
    virtual void Draw();
    virtual void PerformHitTest();
    virtual void UpdateBounds();
    virtual FLOAT ActualWidth();
    virtual FLOAT ActualHeight();
    virtual FLOAT ActualLeft();
    virtual FLOAT ActualTop();

    UGUIComponent *MenuOwner;
    BYTE unk_30[0x2c];
    BITFIELD bBoundToParent : 1;
    BITFIELD bScaleToParent : 1;
    BYTE unk_60[0x10];
    FLOAT WinTop;
    FLOAT WinLeft;
    FLOAT WinWidth;
    FLOAT WinHeight;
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
