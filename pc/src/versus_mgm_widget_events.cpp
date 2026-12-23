// versus_mgm_widget_events.cpp -- the states of a Magma widget, and what it tells its handlers

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_globals.h"

// The sounds of the menus. The names are invented.
enum EMgmSound {
    MGMSOUND_Focus,
    MGMSOUND_Press,
    MGMSOUND_Cancel
};

static __forceinline void PlayMgmSound(INT Sound)
{
    if (GMgmSoundPlayer)
        GMgmSoundPlayer->PlaySound(Sound);
}

// MgmWidget::SetPressed
void MgmWidget::SetPressed(bool bValue)
{
    if (bPressed != bValue && bEnabled) {
        bPressed = bValue;
        Content->OnStateChanged(*this, 0);
    }
}

// MgmWidget::SetHovered
void MgmWidget::SetHovered(bool bValue)
{
    if (bHovered != bValue && bEnabled) {
        bHovered = bValue;
        Content->OnStateChanged(*this, 0);
    }
}

// MgmWidget::SetFocus
bool MgmWidget::SetFocus()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnSetFocus(*this))
            return true;
    return false;
}

// MgmWidget::KillFocus
bool MgmWidget::KillFocus()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnKillFocus(*this))
            return true;
    return false;
}

// MgmWidget::Activate
bool MgmWidget::Activate()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnActivate(*this))
            return true;
    return false;
}

// MgmWidget::Escape
bool MgmWidget::Escape()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnEscape(*this))
            return true;
    return false;
}

// MgmWidget::KeyDown
bool MgmWidget::KeyDown(const MgmKeyEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnKeyDown(*this, Event))
            return true;
    return false;
}

// MgmWidget::KeyUp
bool MgmWidget::KeyUp(const MgmKeyEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnKeyUp(*this, Event))
            return true;
    return false;
}

// MgmWidget::MouseDown
bool MgmWidget::MouseDown(const MgmMouseEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseDown(*this, Event))
            return true;
    return false;
}

// MgmWidget::MouseUp
bool MgmWidget::MouseUp(const MgmMouseEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseUp(*this, Event))
            return true;
    return false;
}

// MgmWidget::MouseDblClick
bool MgmWidget::MouseDblClick(const MgmMouseEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseDblClick(*this, Event))
            return true;
    return false;
}

// MgmWidget::MouseMove
bool MgmWidget::MouseMove(const MgmMouseEvent &Event)
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseMove(*this, Event))
            return true;
    return false;
}

// MgmWidget::MouseEnter
bool MgmWidget::MouseEnter()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseEnter(*this))
            return true;
    return false;
}

// MgmWidget::MouseLeave
bool MgmWidget::MouseLeave()
{
    for (MgmWidgetHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend();
        ++It)
        if ((*It)->bActive && (*It)->OnMouseLeave(*this))
            return true;
    return false;
}

// MgmWidget::BeginFocus
bool MgmWidget::BeginFocus(INT Direction)
{
    if (bEnabled) {
        bFocused = true;
        Content->OnStateChanged(*this, Direction);
        PlayMgmSound(MGMSOUND_Focus);
        return SetFocus();
    }
    return false;
}

// MgmWidget::EndFocus
bool MgmWidget::EndFocus()
{
    bFocused = false;
    Content->OnStateChanged(*this, 0);
    return KillFocus();
}

// MgmWidget::Press
bool MgmWidget::Press()
{
    if (bEnabled) {
        PlayMgmSound(MGMSOUND_Press);
        return Activate();
    }
    return false;
}

// MgmWidget::Cancel
bool MgmWidget::Cancel()
{
    if (bEnabled) {
        PlayMgmSound(MGMSOUND_Cancel);
        return Escape();
    }
    return false;
}
