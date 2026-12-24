// helicopter_methods.cpp -- AEHelicopter: the parts of a helicopter
#include "../../engine/rotation_component.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "dynamic_light.h"
#include "helicopter.h"

// AEHelicopter::UpdatePart: puts one part in its place and makes it when it is missing.
void AEHelicopter::UpdatePart(AEGameplayObject **part, const FsPartInfo &info)
{
    if (info.PartMesh) {
        if (!*part)
            *part = Cast<AEGameplayObject>(XLevel->SpawnActor(
                AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        (*part)->SetCollision(0);
        (*part)->bUseSimpleCol = 0;
        (*part)->SetStaticMesh(info.PartMesh);
        (*part)->SetBase(this);
        (*part)->SetRelativeLocation(info.PartTranslation);
        (*part)->SetRelativeRotation(FRotator(0, 0, 0));
        (*part)->SetPhysics(4, 0, FVector(0, 0, 1.0f), 0);
        if (!(*part)->RotationComponent)
            (*part)->RotationComponent =
                ConstructObject<URotationComponent>(URotationComponent::StaticClass(),
                    (*part)->GetOuter());
        (*part)->RotationComponent->bFixedRotationDir = 1;
        (*part)->RotationComponent->RotationRate = info.PartRotation;
    }
}

// AEHelicopter::RefreshAllParts: overrides the virtual function in slot 168. Makes the rotors and
// the light.
void AEHelicopter::RefreshAllParts()
{
    UpdatePart(&goMainRotor, MainRotor);
    UpdatePart(&goMainRotorBlured, MainRotorBlured);
    UpdatePart(&goTailRotor, TailRotor);
    UpdatePart(&goTailRotorBlured, TailRotorBlured);
    if (!lgtSpot)
        lgtSpot = Cast<AEDynamicLight>(XLevel->SpawnActor(
            AEDynamicLight::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    lgtSpot->SetBase(this);
    lgtSpot->SetRelativeLocation(FVector(220.0f, 0, -100.0f));
    lgtSpot->SetRelativeRotation(FRotator(-10000, 0, 0));
    lgtSpot->SpotNearWidth = 5.0f;
    lgtSpot->SpotNearHeight = 5.0f;
    lgtSpot->SpotCenterZ = 10.0f;
    lgtSpot->LightEffect = 3;
    lgtSpot->MaxDistance = 1000.0f;
}
