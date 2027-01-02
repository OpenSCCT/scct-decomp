// collision_hit_proxies.cpp -- the collision shapes of a soft body that the mouse can pick in the editor
#include "../engine/hit_proxies.h"

class AESoftBodyActor;

// A collision plane of a soft body. The members are invented.
struct HSBPlane : public HHitProxy {
    AESoftBodyActor *Owner;     // 0xc
    INT              Index;     // 0x10

    HSBPlane(AESoftBodyActor *InOwner, INT InIndex) : Owner(InOwner), Index(InIndex) {}
    DECLARE_HIT_PROXY(HSBPlane, HHitProxy)
};

// A collision box of a soft body. The members are invented.
struct HSBBox : public HHitProxy {
    AESoftBodyActor *Owner;     // 0xc
    INT              Index;     // 0x10

    HSBBox(AESoftBodyActor *InOwner, INT InIndex) : Owner(InOwner), Index(InIndex) {}
    DECLARE_HIT_PROXY(HSBBox, HHitProxy)
};

// A collision sphere of a soft body. The members are invented.
struct HSBSphere : public HHitProxy {
    AESoftBodyActor *Owner;     // 0xc
    INT              Index;     // 0x10

    HSBSphere(AESoftBodyActor *InOwner, INT InIndex) : Owner(InOwner), Index(InIndex) {}
    DECLARE_HIT_PROXY(HSBSphere, HHitProxy)
};

// The places at which the constructors stand on their own. The array is invented.
extern HHitProxy *GSoftBodyHits[3];

// Makes one proxy of each kind, which puts the functions of the three classes into this object.
void MakeSoftBodyHits(AESoftBodyActor *Owner, INT Index)
{
    GSoftBodyHits[0] = new HSBPlane(Owner, Index);
    GSoftBodyHits[1] = new HSBBox(Owner, Index);
    GSoftBodyHits[2] = new HSBSphere(Owner, Index);
}
