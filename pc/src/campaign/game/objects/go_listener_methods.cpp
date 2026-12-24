// go_listener_methods.cpp -- AEGOListener: breaks linked objects loose
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "../../math/core_math.h"
#include "gameplay_object.h"
#include "go_listener.h"

// AEGOListener::execPropagateDamage: script native. Breaks the linked objects loose when the blow
// is hard enough.
void AEGOListener::execPropagateDamage(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(HitLocation);
    P_GET_VECTOR(HitNormal);
    P_GET_VECTOR(Momentum);
    P_FINISH;

    INT Strength = Momentum.Size();
    if (Strength < MomentumThreshold)
        return;
    FVector Impulse = GDefaultVector;
    switch (UseMomentumFrom) {
    case 0:
        Impulse = Momentum;
        break;
    case 1:
        Impulse = Rotation.Vector();
        Impulse *= Momentum.Size();
        break;
    }
    for (INT i = 0; i < LinkedObjects.Num(); i++) {
        AEGameplayObject *Linked = LinkedObjects(i);
        if (Linked) {
            Linked->SetCollision(1);
            Linked->ApplyDamageImpulse(0, 0, Impulse, HitLocation);
            Linked->bHidden = 0;
        }
    }
    LinkedObjects.ArrayNum = 0;
}
