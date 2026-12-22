// versus_soft_body_wind.cpp -- the wind on a soft body
#include "versus_soft_body_layout.h"

extern "C" double __cdecl fmod(double, double);
#pragma intrinsic(fmod)
inline FLOAT appFmod(FLOAT X, FLOAT Y)
{
    FLOAT Remainder = (FLOAT)fmod(X, Y);
    return Remainder;
}

// The name is the one its own unit uses. Gradient noise that repeats every 256 units on each axis.
class FPerlinNoise_9e1f0 {
public:
    FLOAT Noise2(const FLOAT *Point);
};

// A point of the noise plane.
struct FNoisePoint {
    void Set(FLOAT InX, FLOAT InY)
    {
        X = InX;
        Y = InY;
    }

    FLOAT X;
    FLOAT Y;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x1ac - 0x28];
    FPerlinNoise_9e1f0 Noise;               // +0x1ac
};

// UESoftBody::UpdateWind: gives each free particle a wind between the least and the greatest one,
// from noise at the particle's texture coordinates, and moves the noise on.
void UESoftBody::UpdateWind()
{
    for (INT i = 0; i < Particles.Num(); i++) {
        if (!Particles(i).bFixed) {
            FESBParticle &Particle = Particles(i);
            FNoisePoint Point;
            Point.Set(appFmod((WindPhaseU + Particle.U) * WindUScale, 256.0f),
                appFmod((WindPhaseV + Particle.V) * WindVScale, 256.0f));
            FVector Noise(0.0f, 0.0f, 0.0f);
            if (WindMax.X != 0.0f || WindMin.X != 0.0f)
                Noise.X = (Owner->GetLevel()->Noise.Noise2(&Point.X) + 1.0f) * 0.5f;
            if (WindMax.Y != 0.0f || WindMin.Y != 0.0f) {
                Point.Set(appFmod(Point.X + 12.34f, 256.0f),
                    appFmod(Point.Y + 56.78f, 256.0f));
                Noise.Y = (Owner->GetLevel()->Noise.Noise2(&Point.X) + 1.0f) * 0.5f;
            }
            if (WindMax.Z != 0.0f || WindMin.Z != 0.0f) {
                Point.Set(appFmod(Point.X + 90.12f, 256.0f),
                    appFmod(Point.Y + 34.56f, 256.0f));
                Noise.Z = (Owner->GetLevel()->Noise.Noise2(&Point.X) + 1.0f) * 0.5f;
            }
            // FAKEMATCH: the original has one more vector between the difference and the product.
            // Starting from zero is one of several forms that give it; which one is not known.
            FVector Range(0.0f, 0.0f, 0.0f);
            Range += WindMax - WindMin;
            Noise *= Range;
            Noise += WindMin;
            Particle.WindForce = Noise;
        }
    }
    WindPhaseU = appFmod(WindUPan * DeltaTime + WindPhaseU, 256.0f);
    WindPhaseV = appFmod(WindVPan * DeltaTime + WindPhaseV, 256.0f);
    if (Owner->Base
        && (OldOwnerLocation != Owner->Location || OldOwnerRotation != Owner->Rotation))
        AddInertia();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_SoftBody(void *Where)
{
    Escape(new (Where) UESoftBody);
}
