// humanik_views.h -- what the game keeps for the library HumanIK: characters, their instances and
// the manager of both
//
// The tags of the allocations call them mostCharacter, mostCharacterInstance and
// mostCharacterManager. The names of the types follow mesh/skeletal_shutdown.cpp, the names of
// members, functions and library functions are invented.
#ifndef CAMPAIGN_MESH_HUMANIK_VIEWS_H
#define CAMPAIGN_MESH_HUMANIK_VIEWS_H

#include "../core/containers.h"
#include "../math/core_math.h"

struct FMeshBone;
class FCameraSceneNode;

// Objects of the library. Only the library looks into them.
struct FHumanIKSkeleton;
struct FHumanIKNodes;
struct FHumanIKEffectors;

// The nodes of a skeleton, as the library wants them: 0x2ac bytes
struct FHumanIKNodeList {
    INT NumNodes;
    INT Nodes[170];
};

// A matrix in the order of the library
struct FHumanIKMatrix {
    FLOAT M[16];
};

typedef void *(__cdecl *FHumanIKMalloc)(DWORD Size);
typedef void (__cdecl *FHumanIKFree)(void *Block);

// The library HumanIK
extern "C" {
void HIKResetEffectors(FHumanIKEffectors *Effectors, INT Flags);                         // 0x5a5afc
void HIKGetNode(const FHumanIKNodes *Nodes, INT Node, FLOAT *Matrix);                    // 0x5a7470
void HIKSetNode(FHumanIKNodes *Nodes, INT Node, const FLOAT *Matrix);                    // 0x5a84b4
void HIKSetPull(FHumanIKEffectors *Effectors, INT Effector, FLOAT Amount);               // 0x5a8ac4
void HIKSetReachPosition(FHumanIKEffectors *Effectors, INT Effector, FLOAT Amount);      // 0x5a8b04
void HIKSetReachRotation(FHumanIKEffectors *Effectors, INT Effector, FLOAT Amount);      // 0x5a8b44
void HIKGetEffector(const FHumanIKEffectors *Effectors, INT Effector, FLOAT *Matrix);    // 0x5a9234
void HIKSetEffector(FHumanIKEffectors *Effectors, INT Effector, const FLOAT *Matrix);    // 0x5a9528
// 0x5a9884
void HIKEffectorsFromNodes(FHumanIKSkeleton *Skeleton, FHumanIKEffectors *Effectors,
    FHumanIKNodes *Nodes);
// 0x5aa094
void HIKSolve(FHumanIKSkeleton *Skeleton, FHumanIKNodes *Nodes,
    FHumanIKEffectors *Effectors);
void HIKFinishSkeleton(FHumanIKSkeleton *Skeleton);                                      // 0x5aa464
void HIKSetRestNode(FHumanIKSkeleton *Skeleton, INT Node, const FLOAT *Matrix);          // 0x5aa7f0
void HIKFreeNodes(FHumanIKNodes *Nodes, FHumanIKFree Free);                              // 0x5aab68
void HIKFreeEffectors(FHumanIKEffectors *Effectors, FHumanIKFree Free);                  // 0x5aab80
void HIKFreeSkeleton(FHumanIKSkeleton *Skeleton, FHumanIKFree Free);                     // 0x5aab98
FHumanIKNodes *HIKCreateNodes(FHumanIKSkeleton *Skeleton, FHumanIKMalloc Malloc);        // 0x5aabb0
FHumanIKEffectors *HIKCreateEffectors(FHumanIKMalloc Malloc);                            // 0x5aad24
// 0x5aad5c
FHumanIKSkeleton *HIKCreateSkeleton(const FHumanIKNodeList *Nodes,
    FHumanIKMalloc Malloc);
}

void *HumanIKMalloc(DWORD Size);                                                         // 0x1d0be0
void HumanIKFree(void *Block);                                                           // 0x1d0c00

// How a bone of a character hangs on the others: 4 bytes
struct FHumanIKLink {
    short Parent;
    short Node;             // the library's number of the bone, -1 for none
};

// Where a bone stands below its parent: 0x34 bytes
struct FHumanIKBone {
    BYTE    bMoves;
    FCoords Coords;         // 0x4
};

// What a character holds of the library: 0x14 bytes
struct FHumanIKCharacterState {
    TArray<FHumanIKBone> Bones;
    FHumanIKNodes       *Nodes;             // 0xc
    FHumanIKSkeleton    *Skeleton;          // 0x10

    FHumanIKCharacterState() : Nodes(0), Skeleton(0) {}
    ~FHumanIKCharacterState();                                                           // 0x1d0ff0
};

// The skeleton of a mesh in HumanIK: 0x28 bytes
struct FHumanIKCharacter {
    TArray<FHumanIKLink>   Links;           // 0x4
    INT                    NumInstances;    // 0x10
    FHumanIKCharacterState State;           // 0x14

    FHumanIKCharacter();                                                                 // 0x1d1060
    virtual ~FHumanIKCharacter();                                                // 0x1d1090, slot 0

    void AddInstance();                                                                  // 0x1d0c20
    void RemoveInstance();                                                               // 0x1d0c30
    void Create(const TArray<FCoords> &Coords, TArray<FMeshBone> &Skeleton);             // 0x1d0cc0
};

// The state of one copy of the mesh in HumanIK: 8 bytes
struct FHumanIKInstance {
    BYTE               bNewPose;
    BYTE               bMoved;              // an effector asks for more than nothing
    BYTE               bStarted;
    BYTE               bSolved;
    FHumanIKCharacter *Character;           // 0x4

    FHumanIKInstance(FHumanIKCharacter *InCharacter);                                    // 0x1d1150
    ~FHumanIKInstance();                                                                 // 0x1d1180

    void ReachPosition(INT Effector, INT Mode, const FCoords &Target, FLOAT Amount);     // 0x1d1190
    void ReachRotation(INT Effector, INT Mode, const FCoords &Target, FLOAT Amount);     // 0x1d1200
    // 0x1d1270
    void Reach(INT Effector, INT Mode, const FCoords &Target, FLOAT Position,
        FLOAT Rotation);
    void SetPositionAmount(INT Effector, FLOAT Amount);                                  // 0x1d12f0
    void SetRotationAmount(INT Effector, FLOAT Amount);                                  // 0x1d1340
    static void GetEffector(FCoords &Coords, INT Effector);                              // 0x1d13d0
    void ReadPose(const TArray<FCoords> &Coords);                                        // 0x1d13f0
    void WritePose(TArray<FCoords> &Coords);                                             // 0x1d14d0
    void Begin(TArray<FCoords> &Coords);                                                 // 0x1d15e0
    void End(TArray<FCoords> &Coords, FCameraSceneNode *SceneNode, BYTE bSolve);         // 0x1d1620
};

// Speaks with the library: 0x84 bytes. No function but the first ones uses the object.
struct FHumanIKSolver {
    FHumanIKEffectors *Effectors;
    FHumanIKMatrix     ToLibrary;           // 0x4
    FMatrix            FromLibrary;         // 0x44

    FHumanIKSolver();                                                                    // 0x211d10
    ~FHumanIKSolver();                                                            // 0x211420, empty
    void Start();                                                                        // 0x211d60
    void Stop();                                                                         // 0x211430

    INT GetEffectorId(INT Effector);                                                     // 0x211450
    INT GetEffectorIndex(INT Id);                                                        // 0x2114f0
    void Solve(FHumanIKCharacter *Character, FHumanIKInstance *Instance);                // 0x2115b0
    void ReadEffectors(FHumanIKSkeleton *Skeleton, FHumanIKEffectors *Effectors,
                       FHumanIKNodes *Nodes, bool bClearPositions, bool bClearRotations); // 0x2115e0
    void ClearEffectors(FHumanIKEffectors *Effectors);                                   // 0x211700
    void SetPositionAmount(FHumanIKEffectors *Effectors, INT Effector, FLOAT Amount);    // 0x211740
    void SetRotationAmount(FHumanIKEffectors *Effectors, INT Effector, FLOAT Amount);    // 0x211760
    static void SwapAxes(FHumanIKMatrix &Matrix);                                        // 0x2117a0
    static void SwapAxesBack(FHumanIKMatrix &Matrix);                                    // 0x211830
    void Transpose(FMatrix &Result, FHumanIKMatrix &Matrix);                             // 0x211840
    void CoordsToMatrix(FMatrix &Result, const FCoords &Coords);                         // 0x211930
    void CopyMatrix(const FMatrix &Matrix, FHumanIKMatrix &Result);                      // 0x2119a0
    void CopyMatrix(const FHumanIKMatrix &Matrix, FMatrix &Result);                      // 0x211a10
    // 0x211a80
    void Multiply(FHumanIKMatrix &Result, const FHumanIKMatrix &A,
        const FHumanIKMatrix &B);
    void ConvertAxes(FHumanIKMatrix &Matrix);                                            // 0x211d80
    void MatrixToCoords(FCoords &Result, const FMatrix &Matrix);                         // 0x211d90
    void CoordsToLibrary(const FCoords &Coords, FHumanIKMatrix &Result);                 // 0x211dd0
    void CoordsFromLibrary(FHumanIKMatrix &Matrix, FCoords &Result);                     // 0x211e10
    // 0x211e70
    void SetPose(FHumanIKCharacter *Character, FHumanIKNodes *Nodes,
        const TArray<FCoords> &Coords);
    // 0x212020
    void GetPose(FHumanIKCharacter *Character, TArray<FCoords> &Coords,
        FHumanIKNodes *Nodes);
    void SetRest(FHumanIKSkeleton *Skeleton, INT Node, const FCoords &Coords);           // 0x212130
    void Reach(FHumanIKEffectors *Effectors, INT Effector, INT Mode, const FCoords &Target,
               bool bPosition, FLOAT Position, bool bRotation, FLOAT Rotation);          // 0x212210
    void GetEffector(FHumanIKEffectors *Effectors, INT Effector, FCoords &Coords);       // 0x212500
};

// Holds the characters of the library HumanIK: 0x90 bytes.
struct FHumanIKManager : public FHumanIKSolver {
    bool bStarted;                          // 0x84
    INT  NumCharacters;                     // 0x88
    INT  NumInstances;                      // 0x8c

    FHumanIKManager() : bStarted(false), NumCharacters(0), NumInstances(0) {}            // 0x1cdde0

    void Start();                                                                        // 0x1cde10
    void Stop();                                                                         // 0x1cde30
    BYTE IsReady();                                                                      // 0x1cde50
    FHumanIKCharacter *CreateCharacter();                                                // 0x1cdef0
    FHumanIKInstance *CreateInstance(FHumanIKCharacter *Character);                      // 0x1cdf30
    void ReleaseCharacter(FHumanIKCharacter *Character);                                 // 0x1cdfd0
    void ReleaseState(FHumanIKInstance *Instance);                                       // 0x1ce020
};

FHumanIKManager *GetHumanIKManager();                                                    // 0x1cde60
void DeleteHumanIKManager();                                                             // 0x1cdfa0

#endif // CAMPAIGN_MESH_HUMANIK_VIEWS_H
