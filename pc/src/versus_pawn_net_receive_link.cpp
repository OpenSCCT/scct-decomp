// versus_pawn_net_receive_link.cpp -- the functions ASBasePawn::PostNetReceive calls, linked in as
// context
//
// Never a unit of its own. Each function has a unit elsewhere; these copies are written on this
// header's classes, so that the link gives the callers the registers retail uses.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"


INT appRound(FLOAT Value);

// AActor::UpdateReplicatedAnim (retail 0x8ee50)
__declspec(noinline) void AActor::UpdateReplicatedAnim()
{
    Mesh->MeshGetInstance(this);
    MeshInstance->PlayAnim(0, SimAnim.AnimSequence, (SimAnim.AnimRate - 124.f) * (1.f / 31.f),
                           SimAnim.TweenRate * .25f, SimAnim.AnimLoop & ~0x80, 0, 0, 0);
}

// AActor::SetDrawType (retail 0x90440)
__declspec(noinline) void AActor::SetDrawType(EDrawType NewDrawType)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawType = (BYTE)NewDrawType;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

// AActor::eventBump (retail 0x92dc0)
struct Bump_Parms {
    AActor *Other;
};

__declspec(noinline) void AActor::eventBump(AActor *Other)
{
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 15))) {
        Bump_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Bump, 0), &Parms, 0);
    }
}

// FCoords::Transpose (retail 0x92c40)
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Origin.TransformVectorBy(*this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// FCoords::operator* (retail 0x92d00)
__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}

// FCoords::OrthoRotation (retail 0x50770)
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R;
    R.Pitch = appRound(appAtan2(XAxis.Z, appSqrt(XAxis.X * XAxis.X + XAxis.Y * XAxis.Y))
                       * 10430.378f);
    R.Yaw = appRound(appAtan2(XAxis.Y, XAxis.X) * 10430.378f);
    R.Roll = appRound(appAtan2(YAxis.Z, ZAxis.Z) * 10430.378f);
    return R;
}

// Scaffolding for the link.
void Driver_NetReceiveCallees(AActor *A, AActor *B, FCoords *C, FRotator *R, EDrawType Value)
{
    A->UpdateReplicatedAnim();
    B->UpdateReplicatedAnim();
    A->SetDrawType(Value);
    B->SetDrawType(DT_Sprite);
    A->eventBump(B);
    B->eventBump(A);
    C[0] = C[1].Transpose();
    C[2] = C[3].Transpose();
    C[4] = C[5] * C[6];
    C[7] = C[8] * C[9];
    R[0] = C[10].OrthoRotation();
    R[1] = C[11].OrthoRotation();
}
