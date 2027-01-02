// ai_controller_locked_way.cpp -- AEAIController at a narrow place of the navigation mesh that another one holds
#include "../../math/app_math.h"
#include "ai_controller_action_views.h"
#include "nav_mesh_views.h"

// VIEW: part of UENavMesh, to be joined with nav_mesh_views.h. The names are invented.
class UENavMeshVertices : public UENavMesh {
public:
    void GetVertex(INT Index, FVector &Vertex);                                                     // 0x158a50
};

// Whether a triangle can be locked by one character at a time. Retail has it only inside its callers.
inline UBOOL IsLockable(UENavMesh *NavMesh, INT TriangleIdx)
{
    return NavMesh && NavMesh->Triangles.Num() > TriangleIdx && (NavMesh->Triangles(TriangleIdx).Flags & 2);
}

// AEAIController::WaitForLockedTriangle (0x2b7460) -- looks along the next triangles of the way for a narrow place. In
// front of one that another character holds it waits, otherwise it asks whether the edge can be passed. The name is
// invented.
UBOOL AEAIControllerView::WaitForLockedTriangle(TArray<INT> &Path)
{
    for (INT i = 2; i < Path.Num() && i < 6; i++) {
        UBOOL bWait = 0;
        if ((CurrentNavMesh->Triangles(Path(i)).Flags & 1) && (CurrentNavMesh->Triangles(Path(i - 1)).Flags & 1)) {
            if ((IsLockable(CurrentNavMesh, Path(i)) || IsLockable(CurrentNavMesh, Path(i - 1)))
                && (LockedTriangle[0] != Path(i) || LockedTriangle[1] != Path(i - 1))
                && (LockedTriangle[1] != Path(i) || LockedTriangle[0] != Path(i - 1)))
                bWait = 1;
            INT Edge[2];
            FVector EdgeA, EdgeB;
            INT Last = Path(i - 1);
            INT First = Path(i - 2);
            CurrentNavMesh->GetCommonEdge(Last, First, Edge);
            ((UENavMeshVertices *)CurrentNavMesh)->GetVertex(Edge[0], EdgeA);
            ((UENavMeshVertices *)CurrentNavMesh)->GetVertex(Edge[1], EdgeB);
            if (bWait) {
                FVector Middle = (EdgeB + EdgeA) * 0.5f;
                if ((Middle - EPawn->Location).Size2D() < 140.0f) {
                    Wait(GetDefaultFocus(0), 1, NAME_None, 1, GDefaultVector, 0, 0);
                    return 1;
                }
                return 0;
            }
            return PassNarrowEdge(EdgeA, EdgeB) != 0;
        }
    }
    return 0;
}
