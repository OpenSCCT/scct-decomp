// animation_channel.h -- the state of one channel of a skinned mesh, and what scripts ask of its bones
#ifndef VERSUS_MESH_ANIMATION_CHANNEL_H
#define VERSUS_MESH_ANIMATION_CHANNEL_H

#include "../math/core_math.h"
#include "../core/name.h"

// One channel of an instance: 0x90 bytes
struct MeshAnimChannel {
    INT   unk_0;
    INT   MeshAnimIndex;                    // +0x04, into AnimLinkups
    FName AnimSequence;                     // +0x08
    FLOAT AnimRate;                         // +0x0c
    FLOAT AnimFrame;                        // +0x10
    FLOAT AnimLast;                         // +0x14
    FLOAT TweenRate;                        // +0x18
    FLOAT RateAfterTween;                   // +0x1c
    FLOAT OrigRate;                         // +0x20
    INT   unk_24;
    INT   unk_28;
    UBOOL bAnimFinished;                    // +0x2c
    UBOOL bAnimLoop;                        // +0x30
    UBOOL bNotifies;                        // +0x34
    UBOOL bBlending;                        // +0x38
    INT   unk_3c;
    INT   unk_40;
    UBOOL bAnimBackwards;                   // +0x44
    UBOOL bNotifyDisabled;                  // +0x48
    UBOOL bGlobalPose;                      // +0x4c
    FLOAT CurrentAlpha;                     // +0x50
    FLOAT CurrentInTime;                    // +0x54
    FLOAT CurrentOutTime;                   // +0x58
    FLOAT BlendTimeLeft;                    // +0x5c
    FLOAT BlendTarget;                      // +0x60
    FLOAT TweenProgress;                    // +0x64
    INT   StartBoneIndex;                   // +0x68
    FLOAT CachedAnimFrame;                  // +0x6c
    FName CachedSequence;                   // +0x70
    BYTE  bMirror;                          // +0x74
    FName QueuedSequence;                   // +0x78, set by PlayAnimAfter
    FLOAT QueuedRate;                       // +0x7c
    FLOAT QueuedTween;                      // +0x80
    UBOOL bQueuedLoop;                      // +0x84
    UBOOL bQueuedBackwards;                 // +0x88
    UBOOL bQueued;                          // +0x8c
};

// 0x3c bytes
struct FBoneScaler {
    INT     Bone;                           // +0x00
    FName   BoneName;                       // +0x04
    FLOAT   ScaleUniform;                   // +0x08
    FCoords Coords;                         // +0x0c
};

// What a script asks of one bone: 0x44 bytes
struct FBoneControl {
    INT      BoneIndex;                     // +0x00
    FName    BoneName;                      // +0x04
    FRotator Turn;                          // +0x08
    FVector  Trans;                         // +0x14
    INT      Space;                         // +0x20
    FLOAT    RotationAlpha;                 // +0x24
    FLOAT    TranslationAlpha;              // +0x28
    FLOAT    RotationFadeIn;                // +0x2c
    FLOAT    TranslationFadeIn;             // +0x30
    FLOAT    RotationFadeOut;               // +0x34
    FLOAT    TranslationFadeOut;            // +0x38
    UBOOL    bTranslationFading;            // +0x3c
    UBOOL    bRotationFading;               // +0x40
};

#endif // VERSUS_MESH_ANIMATION_CHANNEL_H
