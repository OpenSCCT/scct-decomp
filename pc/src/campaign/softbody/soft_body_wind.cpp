// soft_body_wind.cpp -- the wind and the inertia that move the particles of a soft body
#include "../core/compiled_out_check.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "soft_body.h"
#include "wind_maker.h"

// UESoftBody::UpdateWind (slot 40): gives each free particle a wind between the least and the greatest one, from
// noise at the particle's texture coordinates, and moves the noise on. The name is invented.
void UESoftBody::UpdateWind()
{
    UWindMaker *Wind = Owner->Wind;
    if (Wind) {
        FLOAT ScaleU = Wind->windScale.X;
        FLOAT ScaleV = Wind->windScale.Y;
        FLOAT PanU = Wind->windPan.X;
        FLOAT PanV = Wind->windPan.Y;
        FVector Min, Max;
        Min = Wind->windMin;
        Max = Wind->windMax;
        // A wind that blows along an axis sets the limits of that axis.
        if (Wind->noisedWindBlow.X != 0.f && Wind->windMinMaxSensitivity.X != 0.f) {
            FLOAT Sensitivity = Wind->windMinMaxSensitivity.X;
            FLOAT Strength = Abs(Sensitivity * Wind->noisedWindBlow.X);
            Min.X = -Strength;
            Max.X = Strength;
        }
        if (Wind->noisedWindBlow.Y != 0.f && Wind->windMinMaxSensitivity.Y != 0.f) {
            FLOAT Sensitivity = Wind->windMinMaxSensitivity.Y;
            FLOAT Strength = Abs(Sensitivity * Wind->noisedWindBlow.Y);
            Min.Y = -Strength;
            Max.Y = Strength;
        }
        for (INT i = 0; i < Particles.Num(); i++) {
            FESBParticle &Particle = Particles(i);
            if (!Particle.IsFixed()) {
                FLOAT Point[2];
                Point[0] = appFmod((Particle.U + WindPhaseU) * ScaleU, 256.0);
                Point[1] = appFmod((Particle.V + WindPhaseV) * ScaleV, 256.0);
                FVector Noise(0, 0, 0);
                if (Max.X != 0.f || Min.X != 0.f)
                    Noise.X = (Owner->GetLevel()->Noise.Noise2(Point) + 1.f) * 0.5f;
                if (Max.Y != 0.f || Min.Y != 0.f) {
                    Point[0] = appFmod(Point[0] + 12.34f, 256.0);
                    Point[1] = appFmod(Point[1] + 56.78f, 256.0);
                    Noise.Y = (Owner->GetLevel()->Noise.Noise2(Point) + 1.f) * 0.5f;
                }
                if (Max.Z != 0.f || Min.Z != 0.f) {
                    Point[0] = appFmod(Point[0] + 90.12f, 256.0);
                    Point[1] = appFmod(Point[1] + 34.56f, 256.0);
                    Noise.Z = (Owner->GetLevel()->Noise.Noise2(Point) + 1.f) * 0.5f;
                }
                Noise *= Max - Min;
                Noise += Min;
                Particles(i).WindForce = Noise + Wind->noisedWindBlow;
            }
        }
        WindPhaseU = appFmod(PanU * DeltaTime + WindPhaseU, 256.0);
        WindPhaseV = appFmod(PanV * DeltaTime + WindPhaseV, 256.0);
    }
    if (Owner->Base && (OldOwnerLocation != Owner->Location || OldOwnerRotation != Owner->Rotation))
        AddInertia();
}

// UESoftBody::AddInertia (slot 41): pushes the particles against the movement of the actor that carries the body.
// The name is invented.
void UESoftBody::AddInertia()
{
    for (INT i = 0; i < Particles.Num(); i++) {
        FESBParticle &Particle = Particles(i);
        if (!Particle.IsFixed()) {
            check(Owner);
            FVector New = Particle.Location.TransformVectorBy(GMath.UnitCoords * Owner->Rotation) + Owner->Location;
            FVector Old = Particle.Location.TransformVectorBy(GMath.UnitCoords * OldOwnerRotation)
                          + OldOwnerLocation;
            Particles(i).Force += Owner->ToLocalDir((Old - New) * DragForce);
        }
    }
}
