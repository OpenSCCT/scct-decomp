// widget_hint.cpp -- the box that tells what the widget under the mouse is for
#include "page.h"
#include "widget_hint_names.h"

// CWidgetHint::CWidgetHint
CWidgetHint::CWidgetHint(CMenuManager *InManager)
    : Manager(InManager), Page(0), OverArea(0), Instance(0), Area(0), Text(0), bOpened(false)
{
}

// CWidgetHint::Close
bool CWidgetHint::Close()
{
    if (bOpened) {
        Page = 0;
        OverArea = 0;
        Instance = 0;
        Area = 0;
        Text = 0;
        bOpened = false;
    }
    return true;
}

// CWidgetHint::~CWidgetHint
CWidgetHint::~CWidgetHint()
{
    Close();
}

// CWidgetHint::FindWidgets
bool CWidgetHint::FindWidgets()
{
    OverArea = Page->FindChild(::OverArea);
    if (OverArea) {
        OverArea->SetVisible(false);
        Instance = (magma::AreaInst *)OverArea->content;
    }
    if (Instance)
        Area = Instance->link.area;
    if (Area) {
        Text = (magma::Text *)Area->FindChild(::OverText)->content;
        return true;
    }
    return false;
}

// CWidgetHint::Hide
void CWidgetHint::Hide()
{
    if (bOpened) {
        OverArea->SetVisible(false);
        Area->SetPlaying(false);
    }
}

// CWidgetHint::Open
bool CWidgetHint::Open(magma::Page *InPage)
{
    if (bOpened)
        return true;
    Page = InPage;
    bool bFound = false;
    if (Page && FindWidgets())
        bFound = true;
    bOpened = bFound;
    return bFound;
}

// CWidgetHint::ShowAt
void CWidgetHint::ShowAt(const magma::Point &Position)
{
    Instance->keyframe->SetPosition(Position);
    magma::TimedKey *Key = OverArea->GetCurrentKey();
    if (Key) {
        magma::Keyframe *Keyframe = Key->value;
        if (Keyframe)
            Keyframe->SetPosition(Position);
    }
    OverArea->SetVisible(true);
    Area->SetTime(0, true);
    Area->SetPlaying(true);
}

// CWidgetHint::ShowUnder
void CWidgetHint::ShowUnder(magma::Widget &Widget)
{
    if (bOpened) {
        magma::Content *Content = Widget.content;
        magma::Point Mouse = Manager->GetPageStack()->mousePosition;
        magma::Region Bounds;
        Content->GetBounds(Bounds);
        ShowAt(magma::Point(Mouse.x, Bounds.top - 5));
    }
}

// CWidgetHint::SetText
void CWidgetHint::SetText(const TCHAR *InText)
{
    if (bOpened)
        Text->SetText(InText);
}
