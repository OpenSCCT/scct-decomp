// zone_visibility.cpp -- whether something can be seen through the portals of a zone
//
// The names of the functions are invented.
#include "zone_visibility.h"

// FZoneVisibility::FZoneVisibility -- a zone that nothing is seen of yet
FZoneVisibility::FZoneVisibility()
{
    AntiPortals = 0;
    Portals = 0;
    unk_c = 1000000.0f;
}

// FZoneVisibility::FilterFrustum -- whether a frustum reaches into one of the portals
UBOOL FZoneVisibility::FilterFrustum(const FViewFrustum &Frustum)
{
    for (TList<FConvexVolume *> *Portal = Portals; Portal; Portal = Portal->Next) {
        if (IsFrustumOutside(Frustum, Portal->Element)) {
            return 1;
        }
    }
    return 0;
}

// FZoneVisibility::FilterSphere -- whether a sphere is seen through a portal and no anti-portal hides it
UBOOL FZoneVisibility::FilterSphere(FSphere Sphere)
{
    UBOOL bVisible = 0;
    for (TList<FConvexVolume *> *Portal = Portals; Portal; Portal = Portal->Next) {
        if (Portal->Element->SphereCheck(Sphere) & SHAPE_Outside) {
            bVisible = 1;
            break;
        }
    }
    if (bVisible) {
        for (TList<FConvexVolume *> *AntiPortal = AntiPortals; AntiPortal; AntiPortal = AntiPortal->Next) {
            if (!(AntiPortal->Element->SphereCheck(Sphere) & SHAPE_Inside)) {
                bVisible = 0;
                break;
            }
        }
    }
    return bVisible;
}

// FZoneVisibility::FilterBox -- whether a box is seen through a portal and no anti-portal hides it
UBOOL FZoneVisibility::FilterBox(FBox Box)
{
    FVector Origin;
    FVector Extent;
    Origin = (Box.Min + Box.Max) * 0.5f;
    Extent = Box.Max - Origin;
    UBOOL bVisible = 0;
    for (TList<FConvexVolume *> *Portal = Portals; Portal; Portal = Portal->Next) {
        if (Portal->Element->BoxCheck(Origin, Extent) & SHAPE_Outside) {
            bVisible = 1;
            break;
        }
    }
    if (bVisible) {
        for (TList<FConvexVolume *> *AntiPortal = AntiPortals; AntiPortal; AntiPortal = AntiPortal->Next) {
            if (!(AntiPortal->Element->BoxCheck(Origin, Extent) & SHAPE_Inside)) {
                bVisible = 0;
                break;
            }
        }
    }
    return bVisible;
}
