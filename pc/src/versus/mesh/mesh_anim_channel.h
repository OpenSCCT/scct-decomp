// mesh_anim_channel.h -- FMeshAnimChannel, the state of one animation channel
#ifndef VERSUS_MESH_MESH_ANIM_CHANNEL_H
#define VERSUS_MESH_MESH_ANIM_CHANNEL_H

// The state of one animation channel. The names are guesses from the functions that use them.
struct FMeshAnimChannel {
    INT   unk_0[2];
    FName AnimSequence;
    FLOAT AnimRate;
    FLOAT AnimFrame;
    INT   unk_14[3];
    FLOAT OrigRate;
    INT   unk_24[5];
    UBOOL bBlending;
    INT   unk_3c[4];
    UBOOL bGlobalPose;
    FLOAT BlendAlpha;
    FLOAT BlendInTime;
    FLOAT BlendOutTime;
    FLOAT BlendSeconds;
    FLOAT TargetAlpha;
    INT   unk_64;
    INT   StartBone;
    INT   unk_6c[9];
};

#endif // VERSUS_MESH_MESH_ANIM_CHANNEL_H
