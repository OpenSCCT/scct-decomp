// versus_perspective_matrix.h -- the perspective projection matrix (Versus)
#ifndef VERSUS_PERSPECTIVE_MATRIX_H
#define VERSUS_PERSPECTIVE_MATRIX_H

typedef float FLOAT;
typedef double DOUBLE;

extern "C" DOUBLE __cdecl tan(DOUBLE X);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT X) { return (FLOAT)tan(X); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    __declspec(noinline) FMatrix(const FPlane &InX, const FPlane &InY,
                                 const FPlane &InZ, const FPlane &InW)
    {
        M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
        M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
        M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
        M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
    }
};

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ, FLOAT MaxZ);
};

#endif
