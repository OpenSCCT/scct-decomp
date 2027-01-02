// soldier_corner_checks.cpp -- what a soldier sees and knows at a corner
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"

#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../interactions/interact_object.h"
#include "../objects/base_door.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_manager.h"
#include "civilian_views.h"
#include "goal.h"
#include "nav_mesh_views.h"
#include "pattern.h"
#include "soldier_views.h"

// ABaseSoldier::execCornerCanSeePoint (0x47210): script native 1521, named by the script package.
void ABaseSoldier::execCornerCanSeePoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Point);
    P_GET_UBOOL_OPTX(bTestVisualModifiers, 0);
    P_GET_UBOOL_OPTX(bTestEnemy, 0);
    P_FINISH;

    UENavMesh *NavMesh = AI->CurrentNavMesh;
    *(DWORD *)Result = 0;
    FCheckResult Hit(1.0f);
    FVector Eye = NavMesh->Vertices(PeekCorner.IdxA) + FVector(0.0f, 0.0f, 160.0f);
    if (bTestEnemy) {
        XLevel->SingleLineCheck(Hit, AI->EPawn, Point, Eye, 0x80000, GDefaultVector);
        if (Hit.Actor == AI->Enemy) {
            UBOOL bVisible = AI->GetVisibility(Eye, Point) > 3;
            if (!bTestVisualModifiers || bVisible)
                *(DWORD *)Result = 1;
        }
    } else {
        XLevel->SingleLineCheck(Hit, AI->EPawn, Point, Eye, 0x80008, GDefaultVector);
        if (!Hit.Actor && (!bTestVisualModifiers || AI->GetVisibility(Eye, Point) != 3))
            *(DWORD *)Result = 1;
    }
}

// ABaseSoldier::IsCornerVertexUsable (0x47410): whether no door and no closed side stands at the
// vertex of a border. The name is invented.
UBOOL ABaseSoldierView::IsCornerVertexUsable(INT Index)
{
    UENavMesh *NavMesh = AI->CurrentNavMesh;
    INT Vertex = NavMesh->BorderVertices(Index);
    if (NavMesh->Borders(Index / 2 * 3 + 2) & 0x11)
        return 0;
    for (INT i = 0; i < NavMesh->Doors.Num(); i++) {
        for (INT j = 0; j < 2; j++) {
            for (INT k = 0; k < 3; k++) {
                if (NavMesh->Triangles((&NavMesh->Doors(i).TriangleA)[j]).Vertices[k] == Vertex)
                    return 0;
            }
        }
    }
    INT Other = (Index + 1) % 2;
    for (INT Border = 0; Border < NavMesh->Borders.Num(); Border += 3) {
        if (Vertex == NavMesh->Borders(Border + Other) && NavMesh->Borders(Border + 2) & 0x11)
            return 0;
    }
    return 1;
}

// ABaseSoldier::FindCoverEvent (0x47520): looks for a dynamic event that makes a special cover at a
// vertex of the mesh. The name is invented.
UBOOL ABaseSoldierView::FindCoverEvent(INT Vertex, INT &EventIdx)
{
    for (INT i = 0; i < Level->DynamicEvents.Num(); i++) {
        FsDynamicEvent *Event = &Level->DynamicEvents(i);
        if (AI->CurrentNavMesh && Event && Event->AffectedNavMeshActor
            && ((ANavMeshActorView *)Event->AffectedNavMeshActor)->NavMesh
            && AI->CurrentNavMesh == ((ANavMeshActorView *)Event->AffectedNavMeshActor)->NavMesh && Event->NPCSpecialCover
            && !Event->bDone) {
            for (INT j = 0; j < Event->BorderInfo.Num(); j += 3) {
                if (Event->BorderInfo(j) == Vertex || Event->BorderInfo(j + 1) == Vertex) {
                    EventIdx = i;
                    return 1;
                }
            }
        }
    }
    EventIdx = -1;
    return 0;
}

// ABaseSoldier::AreEnemiesLost (0x478a0): whether nobody has known for 15 or 25 seconds where the
// enemies are. The name is invented.
UBOOL ABaseSoldierView::AreEnemiesLost()
{
    if (!AI)
        return 0;
    FLOAT MaxAge = ((ABaseCivilianView *)this)->AmIAloneInTeam() ? 25.0f : 15.0f;
    if (bShouldHandleOtherEnemy && (AI->iOtherEnemy < 0 || AI->iOtherEnemy >= AI->EnemyInfo.Num()
        || Level->TimeSeconds - AI->EnemyInfo(AI->iOtherEnemy).LastKnownEnemyTime < MaxAge))
        return 0;
    if (AI->iEnemy < 0 || AI->iEnemy >= AI->EnemyInfo.Num()
        || Level->TimeSeconds - AI->EnemyInfo(AI->iEnemy).LastKnownEnemyTime < MaxAge)
        return 0;
    return 1;
}
