// echelon_volume_methods.cpp -- AEVolume: what lies in a volume
#include "../../script/script_frame.h"
#include "echelon_volume.h"

// AEVolume::execEVolCheckExplosive: script native. Looks whether an explosion lies in the volume.
void AEVolume::execEVolCheckExplosive(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(explosivePos);
    P_FINISH;
    EVolCheckExplosive(explosivePos);
}
