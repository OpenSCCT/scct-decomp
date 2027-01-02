// player_cam_collision.cpp -- AEPlayerCam: how far the camera can go and how much room there is
// The names come from the C++ block of the class in the scripts.

#include "../../collision/collision_hash.h"
#include "../../core/mem_stack.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../actor/level_infos.h"
#include "../objects/echelon_volume.h"
#include "../pawn/echelon_pawn.h"
#include "player_cam.h"

// AEPlayerCam::CheckCollision (0x307bc0) -- the place where a way from one point to another ends, a little in front of what
// it hits. Tells whether that is the world itself.
FVector AEPlayerCam::CheckCollision(FVector &startPos, FVector &endPos, FVector &extent, DWORD TRACE_Flags, UBOOL BSPOnly,
    UBOOL &HitBsp)
{
    FCheckResult Hit;
    if (!BSPOnly) {
        if (XLevel->SingleLineCheck(Hit, m_sam, endPos, startPos, TRACE_Flags | 0x208, extent))
            return endPos;
    } else {
        if (!XLevel->Model->LineCheck(Hit, 0, endPos, startPos, extent, 0))
            goto Found;
        return endPos;
    }
Found:
    HitBsp = BSPOnly || (Hit.Actor && Hit.Actor->bBSPGeometry);
    FVector HitPos = Hit.Location;
    if (!HitBsp && !BSPOnly) {
        if (!XLevel->Model->LineCheck(Hit, 0, endPos, startPos, extent, 0))
            HitBsp = 1;
    }
    FVector Way = HitPos - startPos;
    FVector Step = (endPos - startPos).SafeNormal() * 0.1f;
    if (Way.Size() > 0.1f)
        return startPos + (Way - Step);
    return startPos;
}

// AEPlayerCam::FindVolumeSize (0x307ee0) -- how much room there is around an actor: that of its zone, or more in one of
// the volumes that it stands in.
EVolumeSize AEPlayerCam::FindVolumeSize(AActor *Actor)
{
    INT Size = 0;
    if (Actor->Region.Zone)
        Size = Actor->Region.Zone->VolumeSize;
    FMemMark Mark(GMem);
    FCollisionHashBase *Hash = XLevel->Hash;
    FVector Extent(1, 1, 1);
    for (FCheckResult *Link = Hash->ActorBoxCheck(GMem, Actor->Location, Extent); Link;
         Link = (FCheckResult *)Link->Next) {
        if (Link->Actor->bIsVolume && Link->Actor->IsA(AEVolume::StaticClass())
            && ((AEVolume *)Link->Actor)->Encompasses(Actor->Location)) {
            INT VolumeSize = ((AEVolume *)Link->Actor)->VolumeSize;
            if (VolumeSize >= Size)
                Size = VolumeSize;
        }
    }
    Mark.Pop();
    return (EVolumeSize)Size;
}
