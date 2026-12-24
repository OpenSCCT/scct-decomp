// dynamic_light.h -- FDynamicLight, a light as the materials see it while a frame is drawn
#ifndef CAMPAIGN_RENDER_DYNAMIC_LIGHT_H
#define CAMPAIGN_RENDER_DYNAMIC_LIGHT_H

#include "../actor/lights.h"

// The names are invented where the actor does not give them.
struct FDynamicLight {
    ALight *Actor;              // 0x0
    FVector DiffuseColor;       // 0x4
    BYTE unk_10[0x4];
    FVector SpecularColor;      // 0x14
    BYTE unk_20[0x4];
    FVector Position;           // 0x24
    BYTE unk_30[0x58];
    FLOAT unk_88;               // 0x88
    FLOAT unk_8c;               // 0x8c
    FLOAT unk_90;               // 0x90
    FLOAT ShadowDistance;       // 0x94: scales the slope of the shadow bias; unproved
    DWORD Flags;                // 0x98: 0x800 the light is in the constants of a pass already
    BYTE unk_9c[0x268];
    FMatrix WorldToLight;       // 0x304: the first column gives the distance along the light
    BYTE unk_344[0x7c];
    FMatrix WorldToTexture;     // 0x3c0: for the texture of a spot light
};

// A list of the lights that reach something.
struct FDynamicLightLink {
    FDynamicLight *Light;
    FDynamicLightLink *Next;
};

#endif // CAMPAIGN_RENDER_DYNAMIC_LIGHT_H
