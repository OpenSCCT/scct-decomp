// gameplay_object_light_advert.cpp -- AEGameplayObjectLight: an advertisement that the object can show
// The names are those of the virtual functions of AActor that these methods replace.

#include "gameplay_object_light.h"

// VIEW: UEAdInfoObject, to be joined with its class. The members are those of the script class.
class UEAdInfoObject : public UObject {
public:
    FStringNoInit DefaultPubTextureName;
    FStringNoInit PublicityTargetName;
    CAdClientTargetInterface *m_SpotPtr;
};

// AEGameplayObjectLight::GetAdSpot (0x2f3430) -- the place the advertising library gave this object.
CAdClientTargetInterface *AEGameplayObjectLight::GetAdSpot()
{
    return AdSystemData ? AdSystemData->m_SpotPtr : 0;
}

// AEGameplayObjectLight::SetAdSpot (0x2f3450) -- keeps the place the advertising library gives.
void AEGameplayObjectLight::SetAdSpot(const CAdClientTargetInterface *spotPtr)
{
    if (AdSystemData)
        AdSystemData->m_SpotPtr = (CAdClientTargetInterface *)spotPtr;
}

// AEGameplayObjectLight::GetDefaultPubTextureName (0x2f34b0) -- the picture to show while there is no advertisement.
void AEGameplayObjectLight::GetDefaultPubTextureName(const TCHAR *&textureName)
{
    if (AdSystemData)
        textureName = *AdSystemData->DefaultPubTextureName;
}

// AEGameplayObjectLight::GetPublicityTargetName (0x2f34e0) -- the name of the place for the advertising library.
void AEGameplayObjectLight::GetPublicityTargetName(const TCHAR *&targetName)
{
    if (AdSystemData)
        targetName = *AdSystemData->PublicityTargetName;
}
