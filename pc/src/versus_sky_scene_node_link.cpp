// versus_sky_scene_node_link.cpp -- link context for versus_sky_scene_node.cpp: the two
// matrices it builds, with the bodies recorded at 0x819b0 and 0x50ed0
typedef int INT;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    {
        X = InX;
        Y = InY;
        Z = InZ;
        W = InW;
    }
    FPlane(const FVector &V, FLOAT InW)
    {
        X = V.X;
        Y = V.Y;
        Z = V.Z;
        W = InW;
    }
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];

    // 0x4fbc0 stays undefined: with its body in view the link would know that it returns its own
    // address, which retail's constructors below do not use.
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    FMatrix() {}
    void operator*=(const FMatrix &Other); // 0x4fc30
};

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rot);
};

struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

// 0x819b0
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}

// 0x50ed0
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
                               FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f), FPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f), FPlane(0.f, +S, +C, 0.f), W);
}
