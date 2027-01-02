// anim_channel.cpp -- a channel of a skeletal mesh instance at its start and in an archive
#include "skeletal_views.h"

// FAnimChannel::FAnimChannel
FAnimChannel::FAnimChannel()
{
    bNotifyDisabled = 0;
    bPaused = 0;
    unk_28_8 = 0;
    BlendAlpha = 0.5f;
    AnimSet = 255;
    StartFrame = -1.f;
    BlendMode = 0;
    LastRootPosition = GDefaultVector;
    LastRootMove = GDefaultVector;
    LastRootRotation = FRotator(0, 0, 0);
    LastRootTurn = FRotator(0, 0, 0);
}

// operator<<: a channel. Packages before version 103 have a byte for bBlending. Those before version 102 lack unk_1c.
FArchive &operator<<(FArchive &Ar, FAnimChannel &Channel)
{
    Ar << Channel.unk_4;
    Ar << Channel.AnimSet;
    Ar << Channel.AnimSequence;
    Ar << Channel.AnimRate;
    Ar << Channel.AnimFrame;
    Ar << Channel.AnimLast;
    Ar << Channel.unk_14;
    Ar << Channel.ForcedFrame;
    Ar << Channel.unk_20;
    Ar << Channel.OrigRate;
    Ar << Channel.Flags;
    if (Ar.GetPackageVer() <= 102) {
        BYTE bBlending;
        Ar << bBlending;
        Channel.bBlending = bBlending;
    }
    Ar << Channel.StartFrame;
    Ar << Channel.BlendAlpha;
    Ar << Channel.BlendInTime;
    Ar << Channel.BlendOutTime;
    Ar << Channel.BlendTime;
    Ar << Channel.BlendTarget;
    Ar << Channel.BlendMode;
    Ar << Channel.StartBone;
    Ar << Channel.unk_48;
    Ar << Channel.unk_4c;
    Ar << Channel.LastRootPosition;
    Ar << Channel.LastRootMove;
    Ar << Channel.LastRootRotation;
    Ar << Channel.LastRootTurn;
    if (Ar.GetPackageVer() >= 102)
        Ar << Channel.unk_1c;
    return Ar;
}
