// area.cpp -- constructors and destructors of the Magma areas
#include "heap.h"
#include "contents.h"
#include "files.h"
#include "draw_state.h"
#include "interface/library.h"

// MagmaString::assign(const char *)
template MagmaString &MagmaString::assign(const char *);

// MgmAreaLink::MgmAreaLink
MgmAreaLink::MgmAreaLink()
    : Area(0), Package(0), Names(new MgmResourceName)
{
    SetTiming(0);
}

// MgmAreaLink::~MgmAreaLink
MgmAreaLink::~MgmAreaLink()
{
    DeleteNames();
}

// MgmFrameAction::MgmFrameAction
MgmFrameAction::MgmFrameAction()
    : Frame(0)
{
}

// MgmResourceName::SetName
void MgmResourceName::SetName(const char *InName)
{
    PackageName = InName;
    SetId(MgmNameId(InName));
}

// MgmArea::GetFrame
INT MgmArea::GetFrame() const
{
    FLOAT Frame = Time * 1000.0f / MillisecondsPerFrame;
    FLOAT Fraction = Frame;
    while (Fraction > 1.0f)
        Fraction -= 1.0f;
    if (Fraction >= 0.5f)
        Frame += 1.0f - Fraction;
    else
        Frame -= Fraction;
    return INT(Frame);
}

// MgmArea::SetVisible
void MgmArea::SetVisible(bool bValue, bool bIncludeChildren)
{
    Visible = bValue;
    if (bIncludeChildren)
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Visible = bValue;
}

// MgmArea::Render
void MgmArea::Render()
{
    if (Visible) {
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Draw();
    }
}

// MgmArea::SetPlaying
void MgmArea::SetPlaying(bool bValue)
{
    if (Playing != bValue) {
        Playing = bValue;
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Content->SetPlaying(bValue);
    }
}

// MgmArea::SetTime
void MgmArea::SetTime(FLOAT Seconds, bool bUpdate)
{
    Time = Seconds;
    for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
        (*It)->SetTime(Seconds, MillisecondsPerFrame, bUpdate);
}

// MgmArea::Tick
void MgmArea::Tick(FLOAT DeltaSeconds)
{
    if (Playing)
        Time += DeltaSeconds;
    for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
        (*It)->Tick(Time, DeltaSeconds, MillisecondsPerFrame, true);
}

// MgmArea::GetBounds
MgmImageRegion &MgmArea::GetBounds(MgmImageRegion &Bounds) const
{
    Bounds.Left = Bounds.Right = Bounds.Top = Bounds.Bottom = 0;
    for (MgmChildVector::const_iterator It = Children.begin(); It != Children.end(); ++It) {
        MgmImageRegion ChildBounds;
        ChildBounds.Left = 0;
        ChildBounds.Right = 0;
        ChildBounds.Top = 0;
        ChildBounds.Bottom = 0;
        (*It)->Content->GetBounds(ChildBounds);
        Bounds.Left = Bounds.Left < ChildBounds.Left ? Bounds.Left : ChildBounds.Left;
        Bounds.Right = Bounds.Right > ChildBounds.Right ? Bounds.Right : ChildBounds.Right;
        Bounds.Top = Bounds.Top < ChildBounds.Top ? Bounds.Top : ChildBounds.Top;
        Bounds.Bottom = Bounds.Bottom > ChildBounds.Bottom ? Bounds.Bottom : ChildBounds.Bottom;
    }
    return Bounds;
}

// MgmArea::MgmArea
MgmArea::MgmArea()
    : Id(0), Time(0.0f), MillisecondsPerFrame(100), Playing(true), Visible(true)
{
}

// MgmArea::~MgmArea
MgmArea::~MgmArea()
{
    MgmChildVector::iterator It;
    for (It = Children.begin(); It != Children.end(); ++It)
        delete *It;
    Children.clear();
}

// MgmArea::AddChild
void MgmArea::AddChild(MgmChild *Element)
{
    Children.push_back(Element);
}

// MgmPackage::AddArea
void MgmPackage::AddArea(MgmArea *Area)
{
    Areas.push_back(Area);
}

// MgmPage::MgmPage
MgmPage::MgmPage()
    : Focused(0), Hovered(0), unk_48(0), Captured(0)
{
}

// MgmTimingTable::MgmTimingTable
MgmTimingTable::MgmTimingTable()
{
    Timings[MGMTIMING_None] = new MgmNoTiming;
    Timings[MGMTIMING_Independent] = new MgmIndependentTiming;
    Timings[MGMTIMING_Synchronized] = new MgmSynchronizedTiming;
}

// MgmTimingTable::GetTiming
MgmTiming *MgmTimingTable::GetTiming(INT Index)
{
    return Timings[Index];
}

// MgmStateArea::MgmStateArea
MgmStateArea::MgmStateArea()
{
    StateFrames.push_back(0);
    StateFrames.push_back(10);
    StateFrames.push_back(20);
    StateFrames.push_back(30);
    StateFrames.push_back(40);
}

// MgmToggleArea::MgmToggleArea
MgmToggleArea::MgmToggleArea()
{
    StateFrames.push_back(50);
    StateFrames.push_back(60);
    StateFrames.push_back(70);
    StateFrames.push_back(80);
    StateFrames.push_back(90);
}

// MgmAreaContent::ClearOverrides
void MgmAreaContent::ClearOverrides()
{
    GMgmRenderState->TextOverride = 0;
    GMgmRenderState->MaterialOverride = 0;
}

// MgmAreaContent::ClearDefaultText
void MgmAreaContent::ClearDefaultText()
{
    if (DefaultText && !bNamedText)
        DefaultText = 0;
}

// MgmChild::Draw
void MgmChild::Draw()
{
    if (Suspended || !Visible || CurrentKey == -1)
        return;
    GMgmRenderState->SetMode(MaskMode);
    MgmDrawHandlerVector::reverse_iterator It;
    for (It = DrawHandlers.rbegin(); It != DrawHandlers.rend(); ++It)
        if ((*It)->bActive && (*It)->BeginDraw(this))
            break;
    Content->Draw();
    for (It = DrawHandlers.rbegin(); It != DrawHandlers.rend(); ++It)
        if ((*It)->bActive && (*It)->EndDraw(this))
            break;
}
