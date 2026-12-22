// versus_actor_set_base.cpp -- AActor::SetBase
#include "versus_engine_math.h"
#include "versus_actor_touching.h"

class AInfo : public AActor {
};
class AZoneInfo : public AInfo {
public:
#include "versus_script_members_zone_info.inl"
};
class ALevelInfo : public AZoneInfo {
public:
#include "versus_script_members_level_info.inl"
};

enum { ROLE_Authority = 4 };
enum { NM_Client = 3 };

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};
struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};
struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rot);
};

struct AActor_eventAttach_Parms {
    AActor *Other;
};
struct AActor_eventDetach_Parms {
    AActor *Other;
};

// The script event Detach.
inline void AActor::eventDetach(AActor *Other)
{
    if (IsProbing(NAME_Detach)) {
        AActor_eventDetach_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Detach), &Parms);
    }
}

// The script event Attach.
inline void AActor::eventAttach(AActor *Other)
{
    if (IsProbing(NAME_Attach)) {
        AActor_eventAttach_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Attach), &Parms);
    }
}

// The script event BaseChange.
inline void AActor::eventBaseChange()
{
    if (IsProbing(NAME_BaseChange))
        ProcessEvent(FindFunctionChecked(NAME_BaseChange), 0);
}

// AActor::SetBase
void AActor::SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor)
{
    // An actor cannot stand on something that stands on it.
    for (AActor *Loop = NewBase; Loop; Loop = Loop->Base) {
        if (Loop == this)
            return;
    }

    if (NewBase != Base) {
        if (Base && !Base->bWorldGeometry) {
            ((FTouchingArray &)Base->Attached).RemoveItem(this);
            Base->eventDetach(this);
        }

        Base = NewBase;
        if (Base && !Base->bWorldGeometry && AttachmentBone == NAME_None
            && !bOnlyDrawIfAttached) {
            if (!bHardAttach || Role == ROLE_Authority) {
                RelativeLocation = Location - Base->Location;
                UpdateRelativeRotation();
            }
            if (bHardAttach) {
                FMatrix WorldToBase = FTranslationMatrix(-Base->Location)
                    * FInverseRotationMatrix(Base->Rotation);
                FMatrix LocalToWorld = FRotationMatrix(Rotation) * FTranslationMatrix(Location);
                HardRelMatrix = LocalToWorld * WorldToBase;
            }
        }

        if (Base && !Base->bWorldGeometry) {
            ((FTouchingArray &)Base->Attached).AddItem(this);
            Base->eventAttach(this);
        }
        if (bNotifyActor)
            eventBaseChange();
    }

    if ((!Base || Base->bWorldGeometry) && Level->NetMode != NM_Client)
        AttachmentBone = NAME_None;
}

// Scaffolding for the link, not part of the unit. The bodies only give the calls the register
// conventions retail has.
struct FScaffoldPlane {
    FScaffoldPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}

    FLOAT X, Y, Z, W;
};
struct FScaffoldMatrix : public FMatrix {
    FScaffoldMatrix() {}
    FScaffoldMatrix(const FScaffoldPlane &InX, const FScaffoldPlane &InY, const FScaffoldPlane &InZ, const FScaffoldPlane &InW);
    void operator*=(const FMatrix &Other);
};
__declspec(noinline) FScaffoldMatrix::FScaffoldMatrix(const FScaffoldPlane &InX, const FScaffoldPlane &InY,
                                                      const FScaffoldPlane &InZ, const FScaffoldPlane &InW)
{
    *(FScaffoldPlane *)M[0] = InX;
    *(FScaffoldPlane *)M[1] = InY;
    *(FScaffoldPlane *)M[2] = InZ;
    *(FScaffoldPlane *)M[3] = InW;
}
__declspec(noinline) void FScaffoldMatrix::operator*=(const FMatrix &Other)
{
    *(FMatrix *)this = *this * Other;
}
__declspec(noinline) FRotationMatrix::FRotationMatrix(const FRotator &Rot)
{
    FLOAT SR, SP, SY, CR, CP, CY;
    GMath.SinCos(Rot.Yaw, &SY, &CY);
    GMath.SinCos(Rot.Pitch, &SP, &CP);
    GMath.SinCos(Rot.Roll, &SR, &CR);
    for (INT i = 0; i < 4; i++)
        M[i][3] = M[3][i] = i == 3 ? 1.f : 0.f;
    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
}
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    FScaffoldMatrix &This = *(FScaffoldMatrix *)this;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FScaffoldPlane W(0.f, 0.f, 0.f, 1.f);
    This = FScaffoldMatrix(FScaffoldPlane(C, S, 0.f, 0.f), FScaffoldPlane(-S, C, 0.f, 0.f),
                           FScaffoldPlane(0.f, 0.f, 1.f, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    This *= FScaffoldMatrix(FScaffoldPlane(C, 0.f, S, 0.f), FScaffoldPlane(0.f, 1.f, 0.f, 0.f),
                            FScaffoldPlane(-S, 0.f, C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    This *= FScaffoldMatrix(FScaffoldPlane(1.f, 0.f, 0.f, 0.f), FScaffoldPlane(0.f, C, -S, 0.f),
                            FScaffoldPlane(0.f, S, C, 0.f), W);
}

void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_SetBase(void *Where)
{
    Escape(new (Where) AActor);
}
