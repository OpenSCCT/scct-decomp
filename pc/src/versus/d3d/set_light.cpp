// set_light.cpp -- how a material setup hands one light to the device
//
// Function names are invented unless a comment says otherwise.

#include "set_light.h"

#define MAX_LIGHTS 8

/*
================
GetLightAttenuation

How much of a light with this radius arrives at a distance. The curve starts at 2 and ends at 0.
================
*/
FLOAT GetLightAttenuation(FLOAT Distance, FLOAT Radius)
{
    if (Distance <= Radius) {
        FLOAT A = Distance / Radius;
        FLOAT B = 2 * A * A * A - 3 * A * A + 1;
        return B / A * A * 2.f;
    }
    return 0.f;
}

/*
================
FD3DLitSetup::SetLight

Without a light the slot is switched off.
================
*/
void FD3DLitSetup::SetLight(FD3DRenderInterface *Interface, INT Index, FDynamicLight *Light)
{
    // FAKEMATCH: the original of this alias is not known. Retail keeps a second copy of the
    // parameter on the stack.
    FD3DRenderInterface *RI = Interface;
    static FLOAT MaxRange = D3DLIGHT_RANGE_MAX;

    if (Index >= MAX_LIGHTS) {
        return;
    }
    if (Light) {
        D3DLIGHT8 *D3DLight = &RI->CurrentState->Lights[Index];
        appMemzero(D3DLight, sizeof(D3DLIGHT8));
        if (Light->Actor && Light->Actor->LightEffect == LE_Sunlight) {
            D3DLight->Type = D3DLIGHT_DIRECTIONAL;
            D3DLight->Direction.x = Light->Direction.X;
            D3DLight->Direction.y = Light->Direction.Y;
            D3DLight->Direction.z = Light->Direction.Z;
            D3DLight->Diffuse.r = Light->Color.X * Light->Alpha * 1.75f;
            D3DLight->Diffuse.g = Light->Color.Y * Light->Alpha * 1.75f;
            D3DLight->Diffuse.b = Light->Color.Z * Light->Alpha * 1.75f;
        } else if (Light->Actor && Light->Actor->LightEffect == LE_QuadraticNonIncidence ||
            RI->CurrentState->LitSphere.W == -1.f) {
            // There is no sphere to fit the attenuation to.
            D3DLight->Type = D3DLIGHT_POINT;
            D3DLight->Position.x = Light->Position.X;
            D3DLight->Position.y = Light->Position.Y;
            D3DLight->Position.z = Light->Position.Z;
            D3DLight->Attenuation0 = 0.f;
            D3DLight->Attenuation1 = 0.f;
            D3DLight->Attenuation2 = 8.f / Square(Light->Radius);
            D3DLight->Range = Light->Radius;
            D3DLight->Diffuse.r = Light->Color.X * Light->Alpha;
            D3DLight->Diffuse.g = Light->Color.Y * Light->Alpha;
            D3DLight->Diffuse.b = Light->Color.Z * Light->Alpha;
            D3DLight->Diffuse.a = 1.f;
        } else {
            D3DLight->Position.x = Light->Position.X;
            D3DLight->Position.y = Light->Position.Y;
            D3DLight->Position.z = Light->Position.Z;
            if (Light->Actor && (Light->Actor->LightEffect == LE_StaticSpot ||
                Light->Actor->LightEffect == LE_Spotlight)) {
                D3DLight->Type = D3DLIGHT_SPOT;
                D3DLight->Direction.x = Light->Direction.X;
                D3DLight->Direction.y = Light->Direction.Y;
                D3DLight->Direction.z = Light->Direction.Z;
                FLOAT Angle = appAcos(Square(1.f - Light->Actor->LightCone / 256.f));
                D3DLight->Phi = Angle * 1.15f;
                D3DLight->Falloff = 1.f;
                D3DLight->Theta = D3DLight->Phi * 0.05f;

                // Direct3D's attenuation is 1 / (Attenuation0 + Attenuation1 * Distance). The two
                // factors make it agree with the engine's own curve at the near and at the far side
                // of the object's sphere.
                // FAKEMATCH: the original of this alias is not known. Retail loads the light once
                // here, where the code around it loads the parameter again for each use.
                FDynamicLight *FittedLight = Light;
                FPlane LightPosition(FittedLight->Position, 0.f);
                FRenderState *State = RI->CurrentState;

                FLOAT Distance = Max(0.1f, (State->LitSphere - LightPosition).Size());
                FLOAT Far = Clamp(Distance + State->LitSphere.W, 0.05f * FittedLight->Radius,
                    0.9f * FittedLight->Radius);
                FLOAT Near = Clamp(Distance - State->LitSphere.W, 0.1f * FittedLight->Radius,
                    0.95f * FittedLight->Radius);
                FLOAT InvNear = 1.f / GetLightAttenuation(Near, FittedLight->Radius);
                FLOAT InvFar = 1.f / GetLightAttenuation(Far, FittedLight->Radius);
                if (Abs(InvNear - InvFar) < SMALL_NUMBER) {
                    D3DLight->Attenuation0 = InvNear;
                    D3DLight->Attenuation1 = 0.f;
                } else {
                    D3DLight->Attenuation0 =
                        Max(0.01f, InvNear - (InvFar - InvNear) / (Far - Near) * Near);
                    D3DLight->Attenuation1 = Max(0.f, (InvNear - D3DLight->Attenuation0) / Near);
                }
                D3DLight->Attenuation2 = 0.f;
                D3DLight->Range =
                    (256.f - D3DLight->Attenuation0) / Max(0.01f, D3DLight->Attenuation1);
                // LE_PointAmbient lights only add to the ambient light.
                if (Light->Actor && Light->Actor->LightEffect == LE_PointAmbient) {
                    D3DLight->Ambient.r = Light->Color.X * Light->Alpha;
                    D3DLight->Ambient.g = Light->Color.Y * Light->Alpha;
                    D3DLight->Ambient.b = Light->Color.Z * Light->Alpha;
                } else {
                    D3DLight->Diffuse.r = Light->Color.X * Light->Alpha;
                    D3DLight->Diffuse.g = Light->Color.Y * Light->Alpha;
                    D3DLight->Diffuse.b = Light->Color.Z * Light->Alpha;
                }
            } else {
                D3DLight->Type = D3DLIGHT_POINT;

                // Direct3D's attenuation is 1 / (Attenuation0 + Attenuation1 * Distance). The two
                // factors make it agree with the engine's own curve at the near and at the far side
                // of the object's sphere.
                // FAKEMATCH: the original of this alias is not known. Retail loads the light once
                // here, where the code around it loads the parameter again for each use.
                FDynamicLight *FittedLight = Light;
                FPlane LightPosition(FittedLight->Position, 0.f);
                FRenderState *State = RI->CurrentState;

                FLOAT Distance = Max(0.1f, (State->LitSphere - LightPosition).Size());
                FLOAT Far = Clamp(Distance + State->LitSphere.W, 0.05f * FittedLight->Radius,
                    0.9f * FittedLight->Radius);
                FLOAT Near = Clamp(Distance - State->LitSphere.W, 0.1f * FittedLight->Radius,
                    0.95f * FittedLight->Radius);
                FLOAT InvNear = 1.f / GetLightAttenuation(Near, FittedLight->Radius);
                FLOAT InvFar = 1.f / GetLightAttenuation(Far, FittedLight->Radius);
                if (Abs(InvNear - InvFar) < SMALL_NUMBER) {
                    D3DLight->Attenuation0 = InvNear;
                    D3DLight->Attenuation1 = 0.f;
                } else {
                    D3DLight->Attenuation0 =
                        Max(0.01f, InvNear - (InvFar - InvNear) / (Far - Near) * Near);
                    D3DLight->Attenuation1 = Max(0.f, (InvNear - D3DLight->Attenuation0) / Near);
                }
                D3DLight->Attenuation2 = 0.f;
                D3DLight->Range =
                    (256.f - D3DLight->Attenuation0) / Max(0.01f, D3DLight->Attenuation1);
                // LE_PointAmbient lights only add to the ambient light.
                if (Light->Actor && Light->Actor->LightEffect == LE_PointAmbient) {
                    D3DLight->Ambient.r = Light->Color.X * Light->Alpha;
                    D3DLight->Ambient.g = Light->Color.Y * Light->Alpha;
                    D3DLight->Ambient.b = Light->Color.Z * Light->Alpha;
                } else {
                    D3DLight->Diffuse.r = Light->Color.X * Light->Alpha;
                    D3DLight->Diffuse.g = Light->Color.Y * Light->Alpha;
                    D3DLight->Diffuse.b = Light->Color.Z * Light->Alpha;
                }
            }
            D3DLight->Diffuse.a = 1.f;
        }
        D3DLight->Range = Clamp(D3DLight->Range, 0.f, MaxRange);
        D3DLight->Attenuation0 = Max(0.f, D3DLight->Attenuation0);
        D3DLight->Attenuation1 = Max(0.f, D3DLight->Attenuation1);
        D3DLight->Attenuation2 = Max(0.f, D3DLight->Attenuation2);
        appMemcpy(&RI->RenDev->DeferredState.Lights[Index], D3DLight, sizeof(D3DLIGHT8));
        RI->RenDev->DeferredState.LightEnabled[Index] = 1;
        RI->CurrentState->LightEnabled[Index] = 1;
    } else {
        RI->RenDev->DeferredState.LightEnabled[Index] = 0;
        RI->CurrentState->LightEnabled[Index] = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_set_light(void *Memory)
{
    Escape(new(Memory) FD3DLitSetup);
}

// The link reads the functions below as context. Other sources record them.

FLOAT MaxOf(FLOAT A, FLOAT B) { return Max(A, B); }
FLOAT ClampTo(FLOAT X, FLOAT A, FLOAT B) { return Clamp(X, A, B); }
FLOAT AbsOf(FLOAT A) { return Abs(A); }
FLOAT (*MaxAddress)(const FLOAT, const FLOAT) = &Max<FLOAT>;
FLOAT (*ClampAddress)(const FLOAT, const FLOAT, const FLOAT) = &Clamp<FLOAT>;
FLOAT (*AbsAddress)(const FLOAT) = &Abs<FLOAT>;
