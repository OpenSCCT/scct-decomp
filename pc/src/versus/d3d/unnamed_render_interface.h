// unnamed_render_interface.h -- the Direct3D interface, as far as its light projector shows it
#ifndef VERSUS_D3D_UNNAMED_RENDER_INTERFACE_H
#define VERSUS_D3D_UNNAMED_RENDER_INTERFACE_H

// The includer brings FMatrix, FVector and FRotator. The names are placeholders.

// Neutral names: the actor-like object the projector follows.
struct UnnamedProjectedActor {
    char unk_0[0x80];
    FVector Location;                   // +0x80
    char unk_8c[0xe0 - 0x8c];
    FRotator Rotation;                  // +0xe0
    char unk_ec[0x2d7 - 0xec];
    BYTE Angle;                         // +0x2d7
};
struct UnnamedProjectorSource {
    UnnamedProjectedActor *Actor;       // +0x00
    char unk_4[0x30 - 4];
    FLOAT Range;                        // +0x30
};
struct UnnamedTransformState2 {
    char unk_0[0x78];
    FMatrix View;                       // +0x78
};
struct UnnamedRenderInterface2 {
    virtual void Slot9c(UnnamedProjectorSource *Source);

    char unk_4[0x7c - 4];
    struct UnnamedProjector {
        DWORD Field0;
        UnnamedProjectorSource *Source; // +0x04
        FMatrix Matrix;                 // +0x08
        void SetSource(UnnamedProjectorSource *NewSource, UnnamedRenderInterface2 *Owner);
    } Projector;                        // +0x7c
    char unk_c4[0x2af10 - 0x7c - 0x48];
    UnnamedTransformState2 *State;      // +0x2af10
};

#endif
