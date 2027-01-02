// bed.h -- AEBed
#ifndef CAMPAIGN_GAME_OBJECTS_BED_H
#define CAMPAIGN_GAME_OBJECTS_BED_H

#include "furniture.h"

// EchelonIngredient.EBed: 0x34c bytes, 166 virtual functions
class AEBed : public AEFurniture {
public:
    DWORD bEnterRight : 1;
    DWORD bEnterLeft : 1;

    virtual ~AEBed() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual eFurnitureKind GetFurnitureKind() { return FK_Bed; }
    virtual void GetEnterSides(UBOOL &_bEnterRight, UBOOL &_bEnterLeft);

    DECLARE_LAZY_CLASS_IN(AEBed, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_BED_H
