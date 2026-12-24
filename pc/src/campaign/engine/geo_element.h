// geo_element.h -- FGeoElement: an edge of the level that a player can hang from, climb or walk along
// ULevel's slot 47 gives the elements that touch a box. All names here are invented. Retail shows the slots, the
// flags and what the callers do with the results.
#ifndef CAMPAIGN_ENGINE_GEO_ELEMENT_H
#define CAMPAIGN_ENGINE_GEO_ELEMENT_H

#include "../math/core_math.h"
#include "../object/object.h"

class FGeoElement {
public:
    BYTE unk_04[4];
    DWORD Flags;

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual INT GetType();                                          // 4: 7 is an edge to hang from, 8 a ledge
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual FLOAT DistanceTo(const FVector &Point);                 // 8
    // 9: the place on the element that is nearest to Point, and a direction there
    virtual void FindNearestPoint(FVector &OutPoint, FVector &OutDirection, const FVector &Point);

    UBOOL HasFlag4() const;                                         // 0x1edf80
    UBOOL IsDisabled() const;                                       // 0x1edfa0
};

#endif // CAMPAIGN_ENGINE_GEO_ELEMENT_H
