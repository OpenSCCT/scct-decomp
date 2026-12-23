#include "versus_mgm_contents.h"

void MgmArea::SetVisible(bool bValue, bool bIncludeChildren)
{
    Visible = bValue;
    if (bIncludeChildren)
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Visible = bValue;
}

void MgmArea::SetPlaying(bool bValue)
{
    if (Playing != bValue) {
        Playing = bValue;
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Content->SetPlaying(bValue);
    }
}

void MgmArea::SetTime(FLOAT Seconds, bool bUpdate)
{
    Time = Seconds;
    for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
        (*It)->SetTime(Seconds, MillisecondsPerFrame, bUpdate);
}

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

void MgmArea::Tick(FLOAT DeltaSeconds)
{
    if (Playing)
        Time += DeltaSeconds;
    for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
        (*It)->Tick(Time, DeltaSeconds, MillisecondsPerFrame, true);
}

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
