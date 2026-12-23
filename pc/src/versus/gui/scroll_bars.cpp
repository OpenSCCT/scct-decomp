// w4_item_0144.cpp -- Versus GUI scroll bar and list box layout/drawing methods

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../math/core_math.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline FLOAT floorf(FLOAT F)
{
    return (FLOAT)floor((double)F);
}

struct FGuid;
struct FStateFrame;
class UClass;
class UCanvas;
class UMaterial;

class UMaterial : public UObject {
public:
    virtual ~UMaterial();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
};

#include "../canvas/canvas.h"
#include "gui_controls.h"

// UGUIVertScrollZone::Draw (RVA 0x15ce70)
void UGUIVertScrollZone::Draw(UCanvas *Canvas)
{
    if (!bVisible || !Style)
        return;

    if (ActualWidth() <= 1.0f || ActualHeight() <= 1.0f)
        return;

    UGUIComponent::Draw(Canvas);
    Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop() + 2.0f,
                ActualWidth(), ActualHeight());
}

// UGUIVertScrollBar::PreDraw (RVA 0x15cf10)
void UGUIVertScrollBar::PreDraw(UCanvas *Canvas)
{
    UGUIScrollBarBase::PreDraw(Canvas);

    if (!bVisible || !MyList || MyList->ItemCount == 0)
        return;

    FLOAT W = ActualWidth();
    FLOAT H = ActualHeight();

    Controls(0)->SetDims(W, H - (2 * W), ActualLeft() + 1.0f, ActualTop() + W);
    Controls(1)->SetDims(W, W, ActualLeft() + 1.0f, ActualTop() + 1.0f);
    Controls(2)->SetDims(W, W, ActualLeft() + 1.0f, ActualTop() + H - W + 1.0f);

    FLOAT ZoneHeight = Controls(0)->ActualHeight();
    GripHeight = 20.0f;
    FLOAT Y = Controls(0)->ActualTop() + (INT)floorf((ZoneHeight - GripHeight) * GripTop);

    Controls(3)->SetDims(W - 2.0f, GripHeight, ActualLeft() + 2.0f, Y + 1.0f);
}

// UGUIVertScrollBar::Draw (RVA 0x15d0c0)
void UGUIVertScrollBar::Draw(UCanvas *Canvas)
{
    if (!bVisible || !MyList || MyList->ItemCount == 0)
        return;

    UGUIScrollBarBase::Draw(Canvas);

    if (Style)
        Style->Draw(Canvas, MenuState, ActualLeft(), ActualTop(),
                    ActualWidth(), ActualHeight());
}

// UGUIListBoxBase::PreDraw (RVA 0x15d140)
void UGUIListBoxBase::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);

    if (!bVisible)
        return;

    UGUIListBase *List = (UGUIListBase *)Controls(0);
    if (List->ItemsPerPage > 0 && List->ItemCount > List->ItemsPerPage)
        Controls(1)->bVisible = 1;
    else
        Controls(1)->bVisible = 0;

    FLOAT ScrollWidth = Controls(1)->bVisible ? Controls(1)->ActualWidth() : 0.0f;
    Controls(0)->SetDims(ActualWidth() - ScrollWidth, ActualHeight(), ActualLeft(), ActualTop());
    Controls(1)->SetDims(Controls(1)->ActualWidth(), ActualHeight() - 1.0f,
                         Controls(0)->ActualLeft() + Controls(0)->ActualWidth() - 1.0f,
                         ActualTop());
}

// UGUIListBoxBase::Draw (RVA 0x15d260)
void UGUIListBoxBase::Draw(UCanvas *Canvas)
{
    SelHeight = Controls(0)->SelHeight;
    SelWidth = Controls(0)->SelWidth;
    SelLeft = Controls(0)->SelLeft;
    SelTop = Controls(0)->SelTop;
    UGUIMultiComponent::Draw(Canvas);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UCanvas *GetCanvas();
void UGUIStyles::Draw(UCanvas *Canvas, BYTE MenuState, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height)
{
    if (!Canvas)
        Canvas = GetCanvas();
    if (MenuState > 5)
        return;

    if (delegateOnDraw(Canvas, MenuState, Left, Top, Width, Height))
        return;

    if (!Images[MenuState])
        return;

    if (MenuState == 4)
        Canvas->DrawColor = FColor(64, 64, 64, 255);
    else
        Canvas->DrawColor = FColor(128, 128, 128, 255);

    UMaterial *Img = Images[MenuState];
    if (!Img)
        return;

    FLOAT USize = (FLOAT)Img->MaterialUSize();
    FLOAT VSize = (FLOAT)Img->MaterialVSize();

    Canvas->Style = RStyles[MenuState];
    Canvas->DrawColor = ImgColors[MenuState];

    switch (ImgStyle[MenuState]) {
    case 0:
        Canvas->DrawTile(Img, Left, Top, USize, VSize, 0.0f, 0.0f, USize, VSize, 0.0f, FColor(128, 128, 128, 255));
        break;
    case 1:
        Canvas->DrawTileStretched(Img, Left, Top, Width, Height);
        break;
    case 2:
        Canvas->DrawTileScaleBound(Img, Left, Top, Width, Height);
        break;
    }
}

void Driver_15ce70(UGUIStyles *Style, BYTE State, FLOAT L, FLOAT T, FLOAT W, FLOAT H)
{
    UGUIVertScrollZone Zone;
    UGUIVertScrollBar Bar;
    Escape(&Zone);
    Escape(&Bar);
    Style->Draw(GetCanvas(), State, L, T, W, H);
}
