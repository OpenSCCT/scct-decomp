// versus_soft_body_normalize_links.cpp -- keeping the links of a soft body at their length
//
// No name survives for the function or for the members: they are named after what the code does.
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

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
    void NormalizeLinks();

    BYTE unk_28[0x70 - 0x28];
    TArray<FESBParticle> Particles;
    TArray<FESBLink> Links;
    BYTE unk_88[0x104 - 0x88];
    INT NumNormalizeIterations;
};

// UESoftBody::NormalizeLinks: slot 36 of the class's vtable. Each pass brings every link back to its
// length: two free particles share the error, a fixed one leaves all of it to the other.
void UESoftBody::NormalizeLinks()
{
    for (INT Iteration = 0; Iteration < NumNormalizeIterations; Iteration++) {
        for (INT i = 0; i < Links.Num(); i++) {
            FESBLink &Link = Links(i);
            FESBParticle &A = Particles(Link.A);
            FESBParticle &B = Particles(Link.B);
            FVector Delta = B.Location - A.Location;
            FLOAT Distance = Delta.Size();
            if (Distance > 0.f) {
                FVector &LocationA = A.Location;
                FVector &LocationB = B.Location;
                if (A.bFixed || B.bFixed) {
                    FLOAT Scale = (Distance - Link.Length) / Distance;
                    Delta *= Scale;
                    if (!A.bFixed)
                        LocationA += Delta;
                    else
                        LocationB -= Delta;
                } else {
                    FLOAT Error = (Distance - Link.Length) * 0.5f;
                    Delta *= Error / Distance;
                    LocationA += Delta;
                    LocationB -= Delta;
                }
            } else if (!A.bFixed) {
                A.Location.X += 0.1f;
            } else {
                B.Location.X += 0.1f;
            }
        }
    }
}
