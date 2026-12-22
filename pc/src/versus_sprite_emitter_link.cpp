// versus_sprite_emitter_link.cpp -- the matrix routines the particle render functions call
//
// Context for the link, never a unit of its own. Each body is the one recorded, byte for byte, at
// the address its comment gives.
typedef int INT;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    // At 0x4fbc0, and left undefined: with its body in view this link would know that it returns
    // its own address, which retail's FTranslationMatrix does not use.
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    FMatrix operator*(const FMatrix &Other) const;
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FScaleMatrix : public FMatrix {
    FScaleMatrix(const FVector &Scale);
};

struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;

// FTranslationMatrix::FTranslationMatrix (0x819b0)
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}

// FScaleMatrix::FScaleMatrix (0x81910)
__declspec(noinline) FScaleMatrix::FScaleMatrix(const FVector &Scale)
    : FMatrix(FPlane(Scale.X, 0, 0, 0), FPlane(0, Scale.Y, 0, 0), FPlane(0, 0, Scale.Z, 0),
              FPlane(0, 0, 0, 1))
{
}

// FRotationMatrix::FRotationMatrix (0x81810)
__declspec(noinline) FRotationMatrix::FRotationMatrix(const FRotator &Rot)
{
    FLOAT SR, SP, SY, CR, CP, CY;
    GMath.SinCos(Rot.Yaw, &SY, &CY);
    GMath.SinCos(Rot.Pitch, &SP, &CP);
    GMath.SinCos(Rot.Roll, &SR, &CR);

    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[0][3] = 0.f;

    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[1][3] = 0.f;

    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
    M[2][3] = 0.f;

    M[3][0] = 0.f;
    M[3][1] = 0.f;
    M[3][2] = 0.f;
    M[3][3] = 1.f;
}

// FMatrix::operator* (0x7b110)
#include "versus_matrix_product.inl"

// Scaffolding for the link: a stand-in for the other callers of the matrix constructor.
void Escape(void *);
void Driver_Matrices(const FVector *V, const FRotator *R)
{
    Escape(&GMath);
    FMatrix Result = FTranslationMatrix(V[0]) * FRotationMatrix(R[0]) * FTranslationMatrix(V[1]);
    Escape(&Result);
}
