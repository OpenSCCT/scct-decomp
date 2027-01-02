// humanik_solver.cpp -- speaks with HumanIK in the terms of the game: effectors, poses and axes
#include "humanik_views.h"

// FHumanIKSolver::GetEffectorId: the library's number of an effector of the game, -1 for none. The
// name is invented.
INT FHumanIKSolver::GetEffectorId(INT Effector)
{
    INT Id = -1;
    switch (Effector) {
    case 1:
        Id = 0;
        break;
    case 2:
        Id = 16;
        break;
    case 3:
        Id = 17;
        break;
    case 4:
        Id = 10;
        break;
    case 5:
        Id = 15;
        break;
    case 6:
        Id = 3;
        break;
    case 7:
        Id = 4;
        break;
    case 8:
        Id = 1;
        break;
    case 9:
        Id = 2;
        break;
    case 10:
        Id = 11;
        break;
    case 11:
        Id = 12;
        break;
    }
    return Id;
}

// FHumanIKSolver::GetEffectorIndex: the game's number of an effector of the library, 0 for none.
// The name is invented.
INT FHumanIKSolver::GetEffectorIndex(INT Id)
{
    INT Effector = 0;
    switch (Id) {
    case 0:
        Effector = 1;
        break;
    case 16:
        Effector = 2;
        break;
    case 17:
        Effector = 3;
        break;
    case 10:
        Effector = 4;
        break;
    case 15:
        Effector = 5;
        break;
    case 3:
        Effector = 6;
        break;
    case 4:
        Effector = 7;
        break;
    case 1:
        Effector = 8;
        break;
    case 2:
        Effector = 9;
        break;
    case 11:
        Effector = 10;
        break;
    case 12:
        Effector = 11;
        break;
    }
    return Effector;
}

// FHumanIKSolver::Solve: lets the library move the pose of a character to its effectors. The name
// is invented.
void FHumanIKSolver::Solve(FHumanIKCharacter *Character, FHumanIKInstance *Instance)
{
    HIKResetEffectors(Effectors, 0x61f8);
    HIKSolve(Character->State.Skeleton, Character->State.Nodes, Effectors);
}

// FHumanIKSolver::ReadEffectors: puts the effectors where the pose has them. The name is invented.
void FHumanIKSolver::ReadEffectors(FHumanIKSkeleton *Skeleton, FHumanIKEffectors *Effectors,
                                   FHumanIKNodes *Nodes, bool bClearPositions, bool bClearRotations)
{
    HIKEffectorsFromNodes(Skeleton, Effectors, Nodes);
    if (bClearPositions) {
        HIKSetReachPosition(Effectors, 0, 0.f);
        HIKSetReachPosition(Effectors, 16, 0.f);
        HIKSetReachPosition(Effectors, 17, 0.f);
        HIKSetReachPosition(Effectors, 15, 0.f);
        HIKSetReachPosition(Effectors, 10, 0.f);
        HIKSetReachPosition(Effectors, 3, 0.f);
        HIKSetReachPosition(Effectors, 4, 0.f);
        HIKSetReachPosition(Effectors, 2, 0.f);
        HIKSetReachPosition(Effectors, 1, 0.f);
        HIKSetReachPosition(Effectors, 12, 0.f);
        HIKSetReachPosition(Effectors, 11, 0.f);
    }
    if (bClearRotations) {
        HIKSetReachRotation(Effectors, 0, 0.f);
        HIKSetReachRotation(Effectors, 16, 0.f);
        HIKSetReachRotation(Effectors, 17, 0.f);
        HIKSetReachRotation(Effectors, 15, 0.f);
        HIKSetReachRotation(Effectors, 10, 0.f);
        HIKSetReachRotation(Effectors, 3, 0.f);
        HIKSetReachRotation(Effectors, 4, 0.f);
        HIKSetReachRotation(Effectors, 2, 0.f);
        HIKSetReachRotation(Effectors, 1, 0.f);
        HIKSetReachRotation(Effectors, 12, 0.f);
        HIKSetReachRotation(Effectors, 11, 0.f);
    }
}

// FHumanIKSolver::ClearEffectors: no effector asks for anything any more. The name is invented.
void FHumanIKSolver::ClearEffectors(FHumanIKEffectors *Effectors)
{
    for (INT i = 0; i < 44; i++) {
        HIKSetReachPosition(Effectors, i, 0.f);
        HIKSetReachRotation(Effectors, i, 0.f);
        HIKSetPull(Effectors, i, 0.f);
    }
}

// FHumanIKSolver::SwapAxes: exchanges the second and the third axis. The name is invented.
void FHumanIKSolver::SwapAxes(FHumanIKMatrix &Matrix)
{
    FLOAT Old[16];
    Old[1] = Matrix.M[1];
    Old[2] = Matrix.M[2];
    Old[4] = Matrix.M[4];
    Old[5] = Matrix.M[5];
    Old[6] = Matrix.M[6];
    Old[8] = Matrix.M[8];
    Old[9] = Matrix.M[9];
    Old[10] = Matrix.M[10];
    Old[13] = Matrix.M[13];
    Old[14] = Matrix.M[14];
    Matrix.M[1] = Old[2];
    Matrix.M[2] = Old[1];
    Matrix.M[4] = Old[8];
    Matrix.M[5] = Old[10];
    Matrix.M[6] = Old[9];
    Matrix.M[8] = Old[4];
    Matrix.M[9] = Old[6];
    Matrix.M[10] = Old[5];
    Matrix.M[13] = Old[14];
    Matrix.M[14] = Old[13];
}

// FHumanIKSolver::SwapAxesBack: the exchange undoes itself. The name is invented.
void FHumanIKSolver::SwapAxesBack(FHumanIKMatrix &Matrix)
{
    SwapAxes(Matrix);
}

// FHumanIKSolver::CoordsToMatrix: the axes become the columns, the origin the last row. The name is
// invented.
inline void FHumanIKSolver::CoordsToMatrix(FMatrix &Result, const FCoords &Coords)
{
    Result.M[0][0] = Coords.XAxis.X;
    Result.M[1][0] = Coords.XAxis.Y;
    Result.M[2][0] = Coords.XAxis.Z;
    Result.M[0][1] = Coords.YAxis.X;
    Result.M[1][1] = Coords.YAxis.Y;
    Result.M[2][1] = Coords.YAxis.Z;
    Result.M[0][2] = Coords.ZAxis.X;
    Result.M[1][2] = Coords.ZAxis.Y;
    Result.M[2][2] = Coords.ZAxis.Z;
    Result.M[3][0] = Coords.Origin.X;
    Result.M[3][1] = Coords.Origin.Y;
    Result.M[3][2] = Coords.Origin.Z;
    Result.M[0][3] = 0.f;
    Result.M[1][3] = 0.f;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
}

// FHumanIKSolver::CopyMatrix: to the order of the library. The name is invented.
void FHumanIKSolver::CopyMatrix(const FMatrix &Matrix, FHumanIKMatrix &Result)
{
    Result.M[0] = Matrix.M[0][0];
    Result.M[1] = Matrix.M[0][1];
    Result.M[2] = Matrix.M[0][2];
    Result.M[3] = Matrix.M[0][3];
    Result.M[4] = Matrix.M[1][0];
    Result.M[5] = Matrix.M[1][1];
    Result.M[6] = Matrix.M[1][2];
    Result.M[7] = Matrix.M[1][3];
    Result.M[8] = Matrix.M[2][0];
    Result.M[9] = Matrix.M[2][1];
    Result.M[10] = Matrix.M[2][2];
    Result.M[11] = Matrix.M[2][3];
    Result.M[12] = Matrix.M[3][0];
    Result.M[13] = Matrix.M[3][1];
    Result.M[14] = Matrix.M[3][2];
    Result.M[15] = Matrix.M[3][3];
}

// FHumanIKSolver::CopyMatrix: from the order of the library. The name is invented.
void FHumanIKSolver::CopyMatrix(const FHumanIKMatrix &Matrix, FMatrix &Result)
{
    Result.M[0][0] = Matrix.M[0];
    Result.M[0][1] = Matrix.M[1];
    Result.M[0][2] = Matrix.M[2];
    Result.M[0][3] = Matrix.M[3];
    Result.M[1][0] = Matrix.M[4];
    Result.M[1][1] = Matrix.M[5];
    Result.M[1][2] = Matrix.M[6];
    Result.M[1][3] = Matrix.M[7];
    Result.M[2][0] = Matrix.M[8];
    Result.M[2][1] = Matrix.M[9];
    Result.M[2][2] = Matrix.M[10];
    Result.M[2][3] = Matrix.M[11];
    Result.M[3][0] = Matrix.M[12];
    Result.M[3][1] = Matrix.M[13];
    Result.M[3][2] = Matrix.M[14];
    Result.M[3][3] = Matrix.M[15];
}

// FHumanIKSolver::Transpose: works on a matrix in its place too. The name is invented.
void FHumanIKSolver::Transpose(FMatrix &Result, FHumanIKMatrix &Matrix)
{
    if (&Result.M[0][0] == Matrix.M) {
        FLOAT Old[16];
        for (INT i = 0; i < 16; i++)
            Old[i] = Matrix.M[i];
        for (INT i = 0; i < 4; i++)
            for (INT j = 0; j < 4; j++)
                Matrix.M[i * 4 + j] = Old[j * 4 + i];
    } else {
        for (INT i = 0; i < 4; i++)
            for (INT j = 0; j < 4; j++)
                Result.M[i][j] = Matrix.M[j * 4 + i];
    }
}

// FHumanIKSolver::Multiply: the product of two placements; the last row stays as it is. The name is
// invented.
void FHumanIKSolver::Multiply(FHumanIKMatrix &Result, const FHumanIKMatrix &A,
                              const FHumanIKMatrix &B)
{
    if (&Result != &A && &Result != &B) {
        Result.M[0] = A.M[0] * B.M[0] + A.M[4] * B.M[1] + A.M[8] * B.M[2];
        Result.M[1] = A.M[1] * B.M[0] + A.M[5] * B.M[1] + A.M[9] * B.M[2];
        Result.M[2] = A.M[2] * B.M[0] + A.M[6] * B.M[1] + A.M[10] * B.M[2];
        Result.M[3] = 0.f;
        Result.M[4] = A.M[0] * B.M[4] + A.M[4] * B.M[5] + A.M[8] * B.M[6];
        Result.M[5] = A.M[1] * B.M[4] + A.M[5] * B.M[5] + A.M[9] * B.M[6];
        Result.M[6] = A.M[2] * B.M[4] + A.M[6] * B.M[5] + A.M[10] * B.M[6];
        Result.M[7] = 0.f;
        Result.M[8] = A.M[0] * B.M[8] + A.M[4] * B.M[9] + A.M[8] * B.M[10];
        Result.M[9] = A.M[1] * B.M[8] + A.M[5] * B.M[9] + A.M[9] * B.M[10];
        Result.M[10] = A.M[2] * B.M[8] + A.M[6] * B.M[9] + A.M[10] * B.M[10];
        Result.M[11] = 0.f;
    } else {
        FLOAT Product[16] = {
            1.f, 0.f, 0.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f
        };
        Product[0] = A.M[0] * B.M[0] + A.M[4] * B.M[1] + A.M[8] * B.M[2];
        Product[1] = A.M[1] * B.M[0] + A.M[5] * B.M[1] + A.M[9] * B.M[2];
        Product[2] = A.M[2] * B.M[0] + A.M[6] * B.M[1] + A.M[10] * B.M[2];
        Product[3] = 0.f;
        Product[4] = A.M[0] * B.M[4] + A.M[4] * B.M[5] + A.M[8] * B.M[6];
        Product[5] = A.M[1] * B.M[4] + A.M[5] * B.M[5] + A.M[9] * B.M[6];
        Product[6] = A.M[2] * B.M[4] + A.M[6] * B.M[5] + A.M[10] * B.M[6];
        Product[7] = 0.f;
        Product[8] = A.M[0] * B.M[8] + A.M[4] * B.M[9] + A.M[8] * B.M[10];
        Product[9] = A.M[1] * B.M[8] + A.M[5] * B.M[9] + A.M[9] * B.M[10];
        Product[10] = A.M[2] * B.M[8] + A.M[6] * B.M[9] + A.M[10] * B.M[10];
        Product[11] = 0.f;
        for (INT i = 0; i < 12; i++)
            Result.M[i] = Product[i];
    }
}

// FHumanIKSolver::FHumanIKSolver: builds the matrices that exchange the two axes. The name is
// invented.
FHumanIKSolver::FHumanIKSolver() : Effectors(0)
{
    ToLibrary.M[0] = 1.f;
    ToLibrary.M[1] = 0.f;
    ToLibrary.M[2] = 0.f;
    ToLibrary.M[3] = 0.f;
    ToLibrary.M[4] = 0.f;
    ToLibrary.M[5] = 0.f;
    ToLibrary.M[6] = 1.f;
    ToLibrary.M[7] = 0.f;
    ToLibrary.M[8] = 0.f;
    ToLibrary.M[9] = 1.f;
    ToLibrary.M[10] = 0.f;
    ToLibrary.M[11] = 0.f;
    ToLibrary.M[12] = 0.f;
    ToLibrary.M[13] = 0.f;
    ToLibrary.M[14] = 0.f;
    ToLibrary.M[15] = 1.f;
    Transpose(FromLibrary, ToLibrary);
}

// FHumanIKSolver::ConvertAxes: from the game's axes to the library's. The name is invented.
void FHumanIKSolver::ConvertAxes(FHumanIKMatrix &Matrix)
{
    SwapAxes(Matrix);
}

// FHumanIKSolver::MatrixToCoords: the placement that a matrix stands for. The name is invented.
void FHumanIKSolver::MatrixToCoords(FCoords &Result, const FMatrix &Matrix)
{
    Result = FMatrix(Matrix).Coords();
}

// FHumanIKSolver::CoordsToLibrary: a placement as the library's matrix. The name is invented.
inline void FHumanIKSolver::CoordsToLibrary(const FCoords &Coords, FHumanIKMatrix &Result)
{
    FMatrix Matrix;
    CoordsToMatrix(Matrix, Coords);
    CopyMatrix(Matrix, Result);
    SwapAxes(Result);
}

// FHumanIKSolver::CoordsFromLibrary: the library's matrix as a placement. The name is invented.
void FHumanIKSolver::CoordsFromLibrary(FHumanIKMatrix &Matrix, FCoords &Result)
{
    FMatrix Copy;
    SwapAxes(Matrix);
    CopyMatrix(Matrix, Copy);
    Result = FMatrix(Copy).Coords();
}

// FHumanIKSolver::SetPose: gives the library the place of each bone that it knows. The name is
// invented.
void FHumanIKSolver::SetPose(FHumanIKCharacter *Character, FHumanIKNodes *Nodes,
                             const TArray<FCoords> &Coords)
{
    FHumanIKMatrix Matrix = {
        1.f, 0.f, 0.f, 0.f,
        0.f, 1.f, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        0.f, 0.f, 0.f, 1.f
    };
    for (INT i = 0; i < Character->Links.ArrayNum; i++) {
        if (Character->Links(i).Node != -1) {
            CoordsToLibrary(Coords(i), Matrix);
            HIKSetNode(Nodes, Character->Links(i).Node, Matrix.M);
        }
    }
}

// FHumanIKSolver::GetPose: takes from the library the place of each bone that it knows. The name is
// invented.
void FHumanIKSolver::GetPose(FHumanIKCharacter *Character, TArray<FCoords> &Coords,
                             FHumanIKNodes *Nodes)
{
    FHumanIKMatrix Matrix = {
        1.f, 0.f, 0.f, 0.f,
        0.f, 1.f, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        0.f, 0.f, 0.f, 1.f
    };
    for (INT i = 0; i < Character->Links.ArrayNum; i++) {
        if (Character->Links(i).Node != -1) {
            FCoords Bone;
            HIKGetNode(Nodes, Character->Links(i).Node, Matrix.M);
            CoordsFromLibrary(Matrix, Bone);
            Coords(i) = Bone;
        }
    }
}

// FHumanIKSolver::SetRest: tells the library where a bone rests. The name is invented.
void FHumanIKSolver::SetRest(FHumanIKSkeleton *Skeleton, INT Node, const FCoords &Coords)
{
    FHumanIKMatrix Matrix = {
        1.f, 0.f, 0.f, 0.f,
        0.f, 1.f, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        0.f, 0.f, 0.f, 1.f
    };
    CoordsToLibrary(Coords, Matrix);
    HIKSetRestNode(Skeleton, Node, Matrix.M);
}

// FHumanIKSolver::Reach: asks for a place and a rotation of an effector, in mode 1 and 2 relative
// to where it is. The name is invented.
void FHumanIKSolver::Reach(FHumanIKEffectors *Effectors, INT Effector, INT Mode,
                           const FCoords &Target, bool bPosition, FLOAT Position,
                           bool bRotation, FLOAT Rotation)
{
    FCoords Coords = Target;
    INT Id = GetEffectorId(Effector);
    FHumanIKMatrix Matrix = {
        1.f, 0.f, 0.f, 0.f,
        0.f, 1.f, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        0.f, 0.f, 0.f, 1.f
    };
    CoordsToLibrary(Coords, Matrix);
    switch (Mode) {
    case 1: {
        FHumanIKMatrix Old = {
            1.f, 0.f, 0.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f
        };
        HIKGetEffector(Effectors, Id, Old.M);
        Multiply(Matrix, Matrix, Old);
        Matrix.M[12] = Old.M[12] + Matrix.M[12];
        Matrix.M[13] = Old.M[13] + Matrix.M[13];
        Matrix.M[14] = Old.M[14] + Matrix.M[14];
        break;
    }
    case 2: {
        FHumanIKMatrix Old = {
            1.f, 0.f, 0.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f
        };
        HIKGetEffector(Effectors, Id, Old.M);
        Multiply(Matrix, Old, Matrix);
        break;
    }
    }
    if (bPosition || bRotation) {
        HIKSetEffector(Effectors, Id, Matrix.M);
        if (bPosition)
            HIKSetReachPosition(Effectors, Id, Position);
        if (bRotation)
            HIKSetReachRotation(Effectors, Id, Rotation);
    }
}

// FHumanIKSolver::GetEffector: where the library holds an effector now. The name is invented.
void FHumanIKSolver::GetEffector(FHumanIKEffectors *Effectors, INT Effector, FCoords &Coords)
{
    FHumanIKMatrix Matrix;
    HIKGetEffector(Effectors, GetEffectorId(Effector), Matrix.M);
    CoordsFromLibrary(Matrix, Coords);
}
