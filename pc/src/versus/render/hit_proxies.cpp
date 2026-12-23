// hit_proxies.cpp -- what the actor and the surface hit proxies call themselves
//
// The names are the constants that IsA of the same class compares with.
#include "../particles/corona_render.h"

struct HBspSurf : public HHitProxy {
    virtual const TCHAR *GetName() const;
};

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

// HActor::GetName
const TCHAR *HActor::GetName() const
{
    return L"HActor";
}

// HBspSurf::GetName
const TCHAR *HBspSurf::GetName() const
{
    return L"HBspSurf";
}
