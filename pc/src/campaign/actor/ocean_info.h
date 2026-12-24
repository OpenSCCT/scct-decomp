// ocean_info.h -- AEOceanInfo, the surface of a body of water
#ifndef CAMPAIGN_ACTOR_OCEAN_INFO_H
#define CAMPAIGN_ACTOR_OCEAN_INFO_H

#include "level_infos.h"

class UEOceanPrimitive;

// Engine.EOceanInfo: 0x328 bytes
class AEOceanInfo : public AInfo {
public:
    UTexture *SkyTexture;
    UTexture *DropTexture;
    UTexture *CutoutTexture;
    FLOAT SizeX;
    FLOAT SizeY;
    FLOAT TileX;
    FLOAT TileY;
    DWORD m_bTransparent : 1;
    UEOceanPrimitive *oceanPrimitive;
    FLOAT m_fDropletFreq;
    FLOAT m_fDropletMinSize;
    FLOAT m_fDropletMaxSize;
    FLOAT m_fWindX;
    FLOAT m_fWindY;
    FLOAT m_fScrollU;
    FLOAT m_fScrollV;
    FLOAT m_fBlurDist;
    FLOAT m_fForceFactor;
    FLOAT m_fVelFactor;
    FLOAT m_fEqRestore_factor;
    FLOAT m_fPosAtten;
    FLOAT m_fNrmlSTScale;
    FLOAT m_fDispSc;
    FLOAT m_fTxCrdDispScale;
    FColor m_cFresnelColor;
    DWORD m_bReset : 1;
    FLOAT m_fElapsedTime;
    FLOAT m_fFresnelScale;
    FLOAT m_fFresnelOffset;

    DECLARE_LAZY_CLASS_IN(AEOceanInfo, L"Engine")
};

#endif // CAMPAIGN_ACTOR_OCEAN_INFO_H
