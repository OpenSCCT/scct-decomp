// chair.h -- AEChair
#ifndef CAMPAIGN_GAME_OBJECTS_CHAIR_H
#define CAMPAIGN_GAME_OBJECTS_CHAIR_H

#include "furniture.h"

// EchelonIngredient.EChair: 0x34c bytes, 166 virtual functions
class AEChair : public AEFurniture {
public:
    DWORD bDeskChair : 1;

    virtual ~AEChair() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual eFurnitureKind GetFurnitureKind() { return FK_Chair; }
    virtual UBOOL IsDeskChair() { return bDeskChair; }

    DECLARE_LAZY_CLASS_IN(AEChair, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CHAIR_H
