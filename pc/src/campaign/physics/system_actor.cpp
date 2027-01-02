// system_actor.cpp -- AEHkSystem, an actor that stands for a whole set of bodies and joints, each
// of them an actor of its own
#include "../actor/actor.h"

// Engine.EHkSystem. The members are those of the script class.
class AEHkSystem : public AActor {
public:
    FString SystemName;             // 0x2b4
    TArray<AActor *> SubActors;     // 0x2c0

    virtual void PostScriptDestroyed();                         // 61: 0xa4110
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);  // 106: 0xa4150
};

// AEHkSystem::PostScriptDestroyed: destroys the parts with the whole
void AEHkSystem::PostScriptDestroyed()
{
    AActor::PostScriptDestroyed();
    for (INT i = 0; i < SubActors.ArrayNum; i++)
        SubActors(i)->Destroy();
}

// AEHkSystem::SelectLinked: adds the parts to what the editor selects together
void AEHkSystem::SelectLinked(TArray<AActor *> &LinkedActors)
{
    AActor::SelectLinked(LinkedActors);
    for (INT i = 0; i < SubActors.ArrayNum; i++) {
        AActor *SubActor = SubActors(i);
        LinkedActors.AddUniqueItem(SubActor);
    }
}
