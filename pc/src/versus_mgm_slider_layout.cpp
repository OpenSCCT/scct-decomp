// versus_mgm_slider_layout.cpp -- construction and layout of the Magma slider

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

#define Max(A, B) ((A) > (B) ? (A) : (B))

// MgmSlider::Layout
void MgmSlider::Layout()
{
    if (Header.Area)
        Header.Area->GetBounds(HeaderBounds);
    else
        HeaderBounds = MgmImageRegion(0, 0, 0, 0);
    if (Handle.Area)
        Handle.Area->GetBounds(HandleBounds);
    else
        HandleBounds = MgmImageRegion(0, 0, 0, 0);
    if (Footer.Area)
        Footer.Area->GetBounds(FooterBounds);
    else
        FooterBounds = MgmImageRegion(0, 0, 0, 0);
    if (Knob.Area)
        Knob.Area->GetBounds(KnobBounds);
    else
        KnobBounds = MgmImageRegion(0, 0, 0, 0);

    const MgmPositionKeyframe *Origin = (const MgmPositionKeyframe *)Keyframe;
    INT Range = RangeMax - RangeMin;
    if (Orientation == 0) {
        INT Extent = Max(HeaderBounds.Bottom,
            Max(FooterBounds.Bottom, Max(KnobBounds.Bottom, HandleBounds.Bottom)));
        HeaderBounds.MoveTo(Origin->Position.X,
            (Extent - HeaderBounds.GetHeight()) / 2 + Origin->Position.Y);
        HandleBounds.MoveTo(HeaderBounds.Left + HeaderBounds.GetWidth(),
            (Extent - HandleBounds.GetHeight()) / 2 + Origin->Position.Y);
        FooterBounds.MoveTo(HandleBounds.Left + HandleBounds.GetWidth(),
            (Extent - FooterBounds.GetHeight()) / 2 + Origin->Position.Y);
        INT Travel = HandleBounds.GetWidth() - KnobBounds.GetWidth() - Margin * 2;
        INT Offset = 0;
        if (Range > 0) {
            if (bSnapping)
                Offset = (GetNearestValue() - RangeMin) * Travel / Range;
            else
                Offset = INT((Value - RangeMin) * Travel / Range);
        }
        if (Order == 1)
            Offset = Travel - Offset;
        KnobBounds.MoveTo(HandleBounds.Left + Margin + Offset,
            (Extent - KnobBounds.GetHeight()) / 2 + Origin->Position.Y);
    } else {
        INT Extent = Max(HeaderBounds.Right,
            Max(FooterBounds.Right, Max(KnobBounds.Right, HandleBounds.Right)));
        HeaderBounds.MoveTo((Extent - HeaderBounds.GetWidth()) / 2 + Origin->Position.X,
            Origin->Position.Y);
        HandleBounds.MoveTo((Extent - HandleBounds.GetWidth()) / 2 + Origin->Position.X,
            HeaderBounds.Top + HeaderBounds.GetHeight());
        FooterBounds.MoveTo((Extent - FooterBounds.GetWidth()) / 2 + Origin->Position.X,
            HandleBounds.Top + HandleBounds.GetHeight());
        INT Travel = HandleBounds.GetHeight() - KnobBounds.GetHeight() - Margin * 2;
        INT Offset = 0;
        if (Range > 0) {
            if (bSnapping)
                Offset = (GetNearestValue() - RangeMin) * Travel / Range;
            else
                Offset = INT((Value - RangeMin) * Travel / Range);
        }
        if (Order == 0)
            Offset = Travel - Offset;
        KnobBounds.MoveTo((Extent - KnobBounds.GetWidth()) / 2 + Origin->Position.X,
            HandleBounds.Top + Margin + Offset);
    }
}

// MgmSlider::GetBounds
MgmImageRegion &MgmSlider::GetBounds(MgmImageRegion &Bounds)
{
    Layout();
    Bounds = HeaderBounds;
    Bounds.SetUnion(Bounds, HandleBounds);
    Bounds.SetUnion(Bounds, FooterBounds);
    Bounds.SetUnion(Bounds, KnobBounds);
    return Bounds;
}

// MgmSlider::GetAnchor
MgmPoint MgmSlider::GetAnchor()
{
    Layout();
    return MgmPoint(KnobBounds.Left + KnobBounds.GetWidth() / 2,
        KnobBounds.Bottom - KnobBounds.GetHeight() / 4);
}

// MgmSlider::MgmSlider
MgmSlider::MgmSlider()
    : HeaderTime(0.0f), FooterTime(0.0f), KnobTime(0.0f), HandleTime(0.0f),
      RangeMin(0), RangeMax(10), Value(0.0f), Margin(0), PressedPart(MGMSLIDER_None),
      HoverPart(MGMSLIDER_None), Orientation(0), Order(0),
      HeaderPlaying(true), FooterPlaying(true), KnobPlaying(true), HandlePlaying(true),
      bFocused(false), bEnabled(true), bDragging(false), bSnapping(false), bEndsChanged(true)
{
    Keyframe = new MgmPositionKeyframe;
}

// MgmSlider::~MgmSlider
MgmSlider::~MgmSlider()
{
}
