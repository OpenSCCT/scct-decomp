// light_views.h -- methods of ALight that lights.h does not have yet
#ifndef CAMPAIGN_ACTOR_LIGHT_VIEWS_H
#define CAMPAIGN_ACTOR_LIGHT_VIEWS_H

#include "lights.h"

// VIEW: part of ALight, to be joined with lights.h. IsExcluded is an invented name.
class ALightView : public ALight {
public:
    virtual void PostBeginPlay();                           // slot 81
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);     // slot 142
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &smeshes, const FZoneBits *_zonebits = 0);     // slot 143
    bool IsExcluded(INT ZoneNumber, ALight **Lights);       // 0x181ef0
};

#endif // CAMPAIGN_ACTOR_LIGHT_VIEWS_H
