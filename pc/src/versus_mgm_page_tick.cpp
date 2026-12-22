// versus_mgm_page_tick.cpp -- advances a Magma page

#include "versus_mgm_heap.h"
#include "versus_mgm_reference.h"
#include "unreal_types.h"

// Class and member names are invented.

class MgmElement;
class MgmPage;
class MgmWidget;

// A named timeline of elements.
class MgmArea {
public:
    virtual ~MgmArea();
    virtual void Accept(void *Visitor);
    virtual void Tick(FLOAT DeltaSeconds);

    MagmaString Name;
    DWORD Id;
    std::vector<MgmElement *, MagmaAllocator<MgmElement *> > Elements;
    FLOAT Time;
    INT MillisecondsPerFrame;
    BYTE Playing, Visible;
};

// Hears about a page's events. A true result ends the walk over the handlers.
struct MgmHandler : SharedObject {
    virtual bool OnActivate(MgmPage *Page);
    virtual bool OnDeactivate(MgmPage *Page);
    virtual bool HandlerSlot3();
    virtual bool HandlerSlot4();
    virtual bool OnTick(MgmPage *Page, FLOAT DeltaSeconds);

    BYTE bActive;
};

typedef MgmReference<MgmHandler> MgmHandlerReference;
typedef std::vector<MgmHandlerReference, MagmaAllocator<MgmHandlerReference> > MgmHandlerVector;

// Something a page keeps on a stack. Only the last one advances.
class MgmPageTicker {
public:
    virtual ~MgmPageTicker();
    virtual void TickerSlot1();
    virtual void Tick(FLOAT DeltaSeconds);
};

// 0x70 bytes; vtable at VA 0x10bf141c.
class MgmPage : public MgmArea {
public:
    virtual void Tick(FLOAT DeltaSeconds);

    MgmWidget *Focused, *Hovered, *unk_48, *Captured;
    MgmHandlerVector Handlers;
    std::vector<MgmPageTicker *, MagmaAllocator<MgmPageTicker *> > Tickers;
};

// MgmPage::Tick
void MgmPage::Tick(FLOAT DeltaSeconds)
{
    if (DeltaSeconds > 0.1f)
        DeltaSeconds = 0.1f;
    MgmArea::Tick(DeltaSeconds);
    if (!Tickers.empty())
        Tickers.back()->Tick(DeltaSeconds);
    for (MgmHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend(); ++It)
        if ((*It)->bActive && (*It)->OnTick(this, DeltaSeconds))
            break;
}
