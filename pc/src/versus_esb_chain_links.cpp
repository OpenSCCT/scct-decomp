// versus_esb_chain_links.cpp -- keeping the links of a soft body chain at their length
//
// No name survives for the function or for the members: they are named after what the code does.
#include "versus_build.h"
#include "versus_unreal_object.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
};

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// One mass point of the body.
struct FESBParticle {
    DWORD bFixed : 1;
    FVector Location;
    BYTE unk_10[0x48 - 0x10];
};

// A link that holds two particles at a distance.
struct FESBLink {
    INT A;
    INT B;
    FLOAT Length;
};

class UESoftBody : public UObject {
public:
    BYTE unk_28[0x70 - 0x28];
    TArray<FESBParticle> Particles;
    TArray<FESBLink> Links;
    BYTE unk_88[0x104 - 0x88];
    INT NumNormalizeIterations;
};

class UESBChain : public UESoftBody {
public:
    void NormalizeLinks();
};

// UESBChain::NormalizeLinks: slot 36 of the class's vtable, where UESoftBody has 0x9bd80. The pass
// in the middle moves the second particle of a link four times as far as the first. The other
// passes move both alike.
void UESBChain::NormalizeLinks()
{
    for (INT Iteration = 0; Iteration < NumNormalizeIterations; Iteration++) {
        for (INT i = 0; i < Links.Num(); i++) {
            FESBLink &Link = Links(i);
            FESBParticle &A = Particles(Link.A);
            FESBParticle &B = Particles(Link.B);
            FVector Delta;
            Delta = B.Location - A.Location;
            FLOAT Distance = Delta.Size();
            if (Distance > 0.f) {
                if (!A.bFixed && !B.bFixed) {
                    if (Iteration == NumNormalizeIterations / 2) {
                        Delta *= (Distance - Link.Length) / Distance;
                        A.Location += Delta * 0.2f;
                        B.Location -= Delta * 0.8f;
                    } else {
                        FLOAT Error = (Distance - Link.Length) * 0.5f;
                        Delta *= Error / Distance;
                        A.Location += Delta;
                        B.Location -= Delta;
                    }
                } else {
                    Delta *= (Distance - Link.Length) / Distance;
                    if (!A.bFixed)
                        A.Location += Delta;
                    else
                        B.Location -= Delta;
                }
            } else if (!A.bFixed) {
                A.Location.X += 0.1f;
            } else {
                B.Location.X += 0.1f;
            }
        }
    }
}
