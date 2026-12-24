// page_stack.cpp -- opens and closes the pages of the Magma library
#include "page_stack.h"
#include "render_state.h"

namespace magma {

// PageStackEntry::PageStackEntry
PageStackEntry::PageStackEntry(Page *inPage, bool inTopLevel, char inPriority)
    : page(inPage), topLevel(inTopLevel), priority(inPriority)
{
}

// PageStack::FindPage gives the page all others hang on, or the topmost one up to a priority.
Page *PageStack::FindPage(bool top, char maxPriority) const
{
    if (entries.empty())
        return 0;
    if (top)
        return entries[topLevelIndex].page;
    int index = entries.size() - 1;
    while (index >= 0 && entries[index].priority > maxPriority)
        --index;
    return entries[index].page;
}

// PageStack::Tick
void PageStack::Tick(int elapsed)
{
    for (unsigned int i = topLevelIndex; i < entries.size(); ++i)
        entries[i].page->Tick(elapsed);
}

// PageStack::UpdateTopLevelIndex
void PageStack::UpdateTopLevelIndex()
{
    topLevelIndex = 0;
    for (int i = entries.size() - 1; i >= 0; --i) {
        if (entries[i].topLevel) {
            topLevelIndex = i;
            break;
        }
    }
}

// PageStack::GetTopPage
Page *PageStack::GetTopPage(bool topLevel) const
{
    if (entries.empty())
        return 0;
    if (topLevel)
        return entries[topLevelIndex].page;
    return entries.back().page;
}

// PageStack::Draw draws every page from the top-level one up, and the cursor over them.
void PageStack::Draw()
{
    renderState->ResetDepth();
    renderState->ForgetBlending();
    renderState->ForgetAddressing();
    for (unsigned int i = topLevelIndex; i < entries.size(); ++i)
        entries[i].page->Draw();
    if (!entries.empty())
        entries.back().page->DrawCursor(mousePosition);
}

// PageStack::KeyDown
bool PageStack::KeyDown(const KeyEvent &event)
{
    if (entries.empty())
        return false;
    return entries.back().page->KeyDown(event);
}

// PageStack::KeyUp
bool PageStack::KeyUp(const KeyEvent &event)
{
    if (entries.empty())
        return false;
    return entries.back().page->KeyUp(event);
}

// PageStack::MouseDown
bool PageStack::MouseDown(const MouseEvent &event)
{
    mousePosition = event.position;
    if (entries.empty())
        return false;
    return entries.back().page->MouseDown(event);
}

// PageStack::MouseUp
bool PageStack::MouseUp(const MouseEvent &event)
{
    mousePosition = event.position;
    if (entries.empty())
        return false;
    return entries.back().page->MouseUp(event);
}

// PageStack::MouseDblClick
bool PageStack::MouseDblClick(const MouseEvent &event)
{
    mousePosition = event.position;
    if (entries.empty())
        return false;
    return entries.back().page->MouseDblClick(event);
}

// PageStack::MouseMove
bool PageStack::MouseMove(const MouseEvent &event)
{
    mousePosition = event.position;
    if (entries.empty())
        return false;
    return entries.back().page->MouseMove(event);
}

// PageStack::SetMousePosition
void PageStack::SetMousePosition(const Point &position)
{
    MouseEvent event(0, position);
    mousePosition = position;
    if (!entries.empty())
        entries.back().page->MouseMove(event);
}

// PageStack::PopPage closes the topmost page up to a priority, or all of them.
void PageStack::PopPage(bool all, char maxPriority)
{
    bool removedTopLevel = false;
    int index;
    do {
        index = entries.size() - 1;
        for (; index >= 0; --index) {
            if (entries[index].priority <= maxPriority)
                break;
        }
        if (index < 0)
            return;

        PageStackEntry removed = entries[index];
        entries.erase(entries.begin() + index);
        if (active)
            removed.page->Deactivate();
        if (removed.topLevel) {
            removedTopLevel = true;
            break;
        }
        if (active) {
            for (int i = index - 1; i >= 0; --i) {
                entries[i].page->PagePopped(removed.page);
                if (entries[i].topLevel)
                    break;
            }
        }
    } while (all);

    UpdateTopLevelIndex();
    if (removedTopLevel) {
        for (int i = topLevelIndex; i < index; ++i) {
            if (playOnShow)
                entries[i].page->SetTime(0, true);
            if (active)
                entries[i].page->Activate();
        }
    }
    if (!entries.empty())
        entries.back().page->MouseMove(MouseEvent(0, mousePosition));
}

// PageStack::PushPage opens a page under the pages of a higher priority.
void PageStack::PushPage(Page *page, bool topLevel, char priority)
{
    int index = entries.size();
    while (index > 0 && priority < entries[index - 1].priority)
        --index;

    topLevel = topLevel || entries.empty();
    if (active) {
        if (topLevel) {
            for (int i = index - 1; i >= topLevelIndex; --i)
                entries[i].page->Deactivate();
        } else {
            for (int i = index - 1; i >= topLevelIndex; --i)
                entries[i].page->PagePushed(page);
        }
    }

    entries.insert(entries.begin() + index, 1, PageStackEntry(page, topLevel, priority));
    if (topLevel && index > topLevelIndex)
        topLevelIndex = index;
    if (active)
        page->Activate();
    if (playOnShow) {
        page->SetTime(0, true);
        page->SetPlaying(true);
    }
    page->MouseMove(MouseEvent(0, mousePosition));
}

} // namespace magma
