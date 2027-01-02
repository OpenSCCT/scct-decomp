// sprinkler_touching.cpp -- AESprinkler: what happens when somebody steps into the water
#include "sprinkler.h"

// VIEW: a method of AActor, to be joined with actor/actor.h. The name is invented.
class AActorZones : public AActor {
public:
    UBOOL SharesZoneWith(AActor *Other);                // 0x90a60
};

// AESprinkler::CheckTouching: tells an actor that it came into the water or left it. One in another zone does not
// touch the sprinkler.
void AESprinkler::CheckTouching(UBOOL bAdding, AActor *other)
{
    if (eState != SPRST_Activated)
        return;
    if (bAdding) {
        if (((AActorZones *)this)->SharesZoneWith(other))
            other->TouchRain(Weather);
        else {
            Touching.RemoveItem(other);
            other->Touching.RemoveItem(this);
        }
    } else
        other->UnTouchRain(Weather);
}
