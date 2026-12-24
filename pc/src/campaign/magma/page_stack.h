// page_stack.h -- the open pages and loaded packages of the Magma library
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_PAGE_STACK_H
#define CAMPAIGN_MAGMA_PAGE_STACK_H

#include "package.h"

namespace magma {

struct PageStackEntry {
    PageStackEntry(Page *inPage, bool inTopLevel, char inPriority);

    Page *page;
    bool topLevel;
    char priority;
};

// The open pages, last one on top. A top-level page hides the ones under it.
class PageStack {
public:
    PageStack(bool inPlayOnShow, bool inActive);

    Page *FindPage(bool top, char maxPriority) const;
    Page *GetTopPage(bool topLevel) const;
    void UpdateTopLevelIndex();
    void PushPage(Page *page, bool topLevel, char priority);
    void PopPage(bool all, char maxPriority);
    void Draw();
    bool KeyDown(const KeyEvent &event);
    bool KeyUp(const KeyEvent &event);
    bool MouseDown(const MouseEvent &event);
    bool MouseUp(const MouseEvent &event);
    bool MouseDblClick(const MouseEvent &event);
    bool MouseMove(const MouseEvent &event);
    void SetMousePosition(const Point &position);
    void Tick(int elapsed);

    std::vector<PageStackEntry, Allocator<PageStackEntry> > entries;
    int topLevelIndex;
    bool active;
    bool playOnShow;
    Point mousePosition;
};

// The list of loaded packages and the page stack. Vtable at VA 0x1113a96c.
class Manager {
public:
    Manager();
    virtual ~Manager();
    virtual Package *LoadPackage(const char *directory, const char *name);
    virtual void UnloadPackage(Package *&package);
    virtual void OnPageShown(int, int) {}
    virtual int OnPageHidden(int) { return 0; }

    PackageList packages;
    PageStack pages;
};

extern Manager *menuSystem;

// Focuses the page's default widget, or the first enabled one.
void SelectDefaultWidget(Page *page);

} // namespace magma

#endif // CAMPAIGN_MAGMA_PAGE_STACK_H
