// versus_hit_proxy_click.cpp -- a click on something the hit test drew
#include "versus_corona_render.h"

// Who handles the clicks. Name invented; only the slot this file calls.
class FHitObserver {
public:
    virtual void Click(const struct FHitCause &Cause, const HHitProxy &Hit);
};

struct FHitCause {
    FHitObserver *Observer;
};

// HHitProxy::Click: slot 2, which the classes made from it keep
void HHitProxy::Click(const FHitCause &Cause)
{
    Cause.Observer->Click(Cause, *this);
}
