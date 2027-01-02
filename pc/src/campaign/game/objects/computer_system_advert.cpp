// computer_system_advert.cpp -- AEComputerSystem: an advertisement that the screen can show
// The names are those of the virtual functions of AActor that these methods replace.
#include "computer_system.h"

// VIEW: UEAdInfoObject, to be joined with its class. The members are those of the script class.
class UEAdInfoObject : public UObject {
public:
    FStringNoInit DefaultPubTextureName;
    FStringNoInit PublicityTargetName;
    CAdClientTargetInterface *m_SpotPtr;
};

// AEComputerSystem::GetAdSpot: overrides the virtual function in slot 159. The place the advertising library gave.
CAdClientTargetInterface *AEComputerSystem::GetAdSpot()
{
    return AdSystemData ? AdSystemData->m_SpotPtr : 0;
}

// AEComputerSystem::SetAdSpot: overrides the virtual function in slot 160. Keeps the place the library gives.
void AEComputerSystem::SetAdSpot(const CAdClientTargetInterface *spotPtr)
{
    if (AdSystemData)
        AdSystemData->m_SpotPtr = (CAdClientTargetInterface *)spotPtr;
}

// AEComputerSystem::IsPublicityTarget: overrides the virtual function in slot 161. Laptops show advertisements.
bool AEComputerSystem::IsPublicityTarget()
{
    if (AdSystemData && bIsLaptop)
        return true;
    return false;
}

// AEComputerSystem::HasAdvertisement: overrides the virtual function in slot 162.
bool AEComputerSystem::HasAdvertisement()
{
    if (AdSystemData && bIsLaptop)
        return true;
    return false;
}

// AEComputerSystem::GetDefaultPubTextureName: overrides the virtual function in slot 163. The picture to show
// while there is no advertisement.
void AEComputerSystem::GetDefaultPubTextureName(const TCHAR *&textureName)
{
    if (AdSystemData)
        textureName = *AdSystemData->DefaultPubTextureName;
}

// AEComputerSystem::GetPublicityTargetName: overrides the virtual function in slot 164. The name of the place
// for the advertising library.
void AEComputerSystem::GetPublicityTargetName(const TCHAR *&targetName)
{
    if (AdSystemData)
        targetName = *AdSystemData->PublicityTargetName;
}
