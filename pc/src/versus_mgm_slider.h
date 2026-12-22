// versus_mgm_slider.h -- the slider of the Magma menu library
#ifndef VERSUS_MGM_SLIDER_H
#define VERSUS_MGM_SLIDER_H

#include "versus_mgm_elements.h"

enum EMgmSliderPart {
    MGMSLIDER_None,
    MGMSLIDER_Header,
    MGMSLIDER_Footer,
    MGMSLIDER_Knob,
    MGMSLIDER_Handle
};

// A knob the player drags between two ends.
class MgmSlider : public MgmContent {
public:
    MgmSlider();
    virtual ~MgmSlider();
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMoved(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseLeft(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT unk_08);
    virtual bool IsDragging();

    INT GetNearestValue() const { return INT(Value + 0.5f); }
    __forceinline bool IsReversed() const
    {
        return (Orientation == 1 && Order == 0) || (Orientation == 0 && Order == 1);
    }
    bool IsBelowMax() const;
    bool IsAboveMin() const;
    bool CanMoveHeader() const;
    bool CanMoveFooter() const;
    void UpdateHeader();
    void UpdateFooter();
    void UpdateKnob();
    void UpdateHandle();
    void UpdatePart(INT Part);
    void Layout();
    MgmPoint GetPointerPosition();
    void SetRange(INT InMin, INT InMax);
    void SetWholeValue(INT NewValue);
    void SetValue(FLOAT NewValue);
    void DragTo(const MgmPoint &Position);
    INT FindPart(const MgmPoint &Position) const;
    void Increase();
    void Decrease();
    void SetHoverPart(INT Part);
    void SetPressedPart(INT Part);

    FLOAT HeaderTime;
    FLOAT FooterTime;
    FLOAT KnobTime;
    FLOAT HandleTime;
    MgmAreaLink Header;
    MgmAreaLink Footer;
    MgmAreaLink Knob;
    MgmAreaLink Handle;
    INT RangeMin;
    INT RangeMax;
    FLOAT Value;
    INT Margin;
    INT PressedPart;
    INT HoverPart;
    INT Orientation;
    INT Order;
    MgmImageRegion HeaderBounds;
    MgmImageRegion FooterBounds;
    MgmImageRegion KnobBounds;
    MgmImageRegion HandleBounds;
    bool HeaderPlaying;
    bool FooterPlaying;
    bool KnobPlaying;
    bool HandlePlaying;
    BYTE bFocused : 1;
    BYTE bEnabled : 1;
    BYTE bDragging : 1;
    BYTE bSnapping : 1;
    BYTE bEndsChanged : 1;
};

#endif
