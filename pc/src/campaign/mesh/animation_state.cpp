// animation_state.cpp -- what stays of the instance of a skeletal mesh while an actor has none
#include "skeletal_views.h"

// UAnimInfo::UAnimInfo
UAnimInfo::UAnimInfo() {}

// UAnimInfo::~UAnimInfo
UAnimInfo::~UAnimInfo()
{
    ConditionalDestroy();
}

// UAnimInfo::SaveInstance: takes the state over from an instance. The name is invented.
void UAnimInfo::SaveInstance(USkeletalMeshInstance *Instance)
{
    AnimSets = Instance->AnimSets;
    AnimLinks = Instance->AnimLinks;
    unk_38 = Instance->unk_88;
    Channels = Instance->Channels;
    Scalers = Instance->Scalers;
    BoneAdjustments = Instance->BoneAdjustments;
    BoneDirections = Instance->BoneDirections;
    NotifyChannel = Instance->NotifyChannel;
    unk_68 = Instance->unk_c4;
    BoneQuats = Instance->BoneQuats;
    unk_78 = Instance->unk_d4;
    BonePositions = Instance->BonePositions;
    unk_90 = Instance->unk_ec;
    unk_9c = Instance->unk_f8;
    unk_a8 = Instance->unk_104;
    unk_ac = Instance->unk_108;
    unk_b0 = Instance->unk_10c;
    unk_b4 = Instance->unk_110;
    unk_b8 = Instance->unk_114;
    unk_bc = Instance->unk_118;
    unk_c0 = Instance->unk_11c;
    BoneChains = Instance->BoneChains;
    unk_cc = Instance->unk_158;
    bMirrored = Instance->bMirrored;
    unk_d4 = Instance->unk_164;
    MeshCoords = Instance->MeshCoords;
    BodyTurn = Instance->BodyTurn;
    BodyTurnTarget = Instance->BodyTurnTarget;
    unk_ec = Instance->unk_17c;
    BoneCoords = Instance->BoneCoords;
    unk_104 = Instance->unk_194;
    RootCoords = Instance->RootCoords;
    unk_140 = Instance->unk_1d0;
    StepDamping = Instance->StepDamping;
    StepDampingTarget = Instance->StepDampingTarget;
    unk_158 = Instance->unk_1e8;
    unk_15c = Instance->unk_28c;
    FeetIKFloorNormals = Instance->FeetIKFloorNormals;
    unk_16c = Instance->unk_2b4;
    unk_170 = Instance->unk_290;
    unk_17c = Instance->unk_29c;
    AimYaw1 = Instance->AimYaw1;
    AimPitch1 = Instance->AimPitch1;
    AimRoll = Instance->AimRoll;
    AimPitch2 = Instance->AimPitch2;
    AimYaw2 = Instance->AimYaw2;
    AimYaw3 = Instance->AimYaw3;
    AimPitch3 = Instance->AimPitch3;
    AimYaw4 = Instance->AimYaw4;
    AimPitch4 = Instance->AimPitch4;
    AimYaw5 = Instance->AimYaw5;
    AimPitch5 = Instance->AimPitch5;
    AimDeltaTime = Instance->AimDeltaTime;
    AimFlags = Instance->AimFlags;
    AimMinYaw = Instance->AimMinYaw;
    AimMaxYaw = Instance->AimMaxYaw;
    AimMinPitch = Instance->AimMinPitch;
    AimMaxPitch = Instance->AimMaxPitch;
    AimTarget = Instance->AimTarget;
    AimForward = Instance->AimForward;
    unk_1e4 = Instance->unk_314;
    unk_1f0 = Instance->unk_320;
    AimYawAxis = Instance->AimYawAxis;
    AimRollAxis = Instance->AimRollAxis;
    AimSpeed = Instance->AimSpeed;
    AimReturnSpeed = Instance->AimReturnSpeed;
    bRootLocked = Instance->bRootLocked;
    unk_220 = Instance->unk_350;
    RootLockCoords = Instance->RootLockCoords;
    RootMove = Instance->RootMove;
    RootTurn = Instance->RootTurn;
    unk_26c = Instance->unk_214;
    unk_278 = Instance->unk_220;
    unk_284 = Instance->unk_22c;
    unk_290 = Instance->unk_238;
    unk_29c = Instance->unk_244;
    unk_2a8 = Instance->unk_250;
    unk_2b4 = Instance->unk_25c;
    AimedBones = Instance->AimedBones;
}

// UAnimInfo::RestoreInstance: gives the state to an instance. The name is invented.
void UAnimInfo::RestoreInstance(USkeletalMeshInstance *Instance)
{
    Instance->AnimSets = AnimSets;
    Instance->AnimLinks = AnimLinks;
    Instance->unk_88 = unk_38;
    Instance->Channels = Channels;
    Instance->Scalers = Scalers;
    Instance->BoneAdjustments = BoneAdjustments;
    Instance->BoneDirections = BoneDirections;
    Instance->NotifyChannel = NotifyChannel;
    Instance->unk_c4 = unk_68;
    Instance->BoneQuats = BoneQuats;
    Instance->unk_d4 = unk_78;
    Instance->BonePositions = BonePositions;
    Instance->unk_ec = unk_90;
    Instance->unk_f8 = unk_9c;
    Instance->unk_104 = unk_a8;
    Instance->unk_108 = unk_ac;
    Instance->unk_10c = unk_b0;
    Instance->unk_110 = unk_b4;
    Instance->unk_114 = unk_b8;
    Instance->unk_118 = unk_bc;
    Instance->unk_11c = unk_c0;
    Instance->BoneChains = BoneChains;
    Instance->unk_158 = unk_cc;
    Instance->bMirrored = bMirrored;
    Instance->unk_164 = unk_d4;
    Instance->MeshCoords = MeshCoords;
    Instance->BodyTurn = BodyTurn;
    Instance->BodyTurnTarget = BodyTurnTarget;
    Instance->unk_17c = unk_ec;
    Instance->BoneCoords = BoneCoords;
    Instance->unk_194 = unk_104;
    Instance->RootCoords = RootCoords;
    Instance->unk_1d0 = unk_140;
    Instance->StepDamping = StepDamping;
    Instance->StepDampingTarget = StepDampingTarget;
    Instance->unk_1e8 = unk_158;
    Instance->unk_28c = unk_15c;
    Instance->FeetIKFloorNormals = FeetIKFloorNormals;
    Instance->unk_2b4 = unk_16c;
    Instance->unk_290 = unk_170;
    Instance->unk_29c = unk_17c;
    Instance->AimYaw1 = AimYaw1;
    Instance->AimPitch1 = AimPitch1;
    Instance->AimRoll = AimRoll;
    Instance->AimPitch2 = AimPitch2;
    Instance->AimYaw2 = AimYaw2;
    Instance->AimYaw3 = AimYaw3;
    Instance->AimPitch3 = AimPitch3;
    Instance->AimYaw4 = AimYaw4;
    Instance->AimPitch4 = AimPitch4;
    Instance->AimYaw5 = AimYaw5;
    Instance->AimPitch5 = AimPitch5;
    Instance->AimDeltaTime = AimDeltaTime;
    Instance->AimFlags = AimFlags;
    Instance->AimMinYaw = AimMinYaw;
    Instance->AimMaxYaw = AimMaxYaw;
    Instance->AimMinPitch = AimMinPitch;
    Instance->AimMaxPitch = AimMaxPitch;
    Instance->AimTarget = AimTarget;
    Instance->AimForward = AimForward;
    Instance->unk_314 = unk_1e4;
    Instance->unk_320 = unk_1f0;
    Instance->AimYawAxis = AimYawAxis;
    Instance->AimRollAxis = AimRollAxis;
    Instance->AimSpeed = AimSpeed;
    Instance->AimReturnSpeed = AimReturnSpeed;
    Instance->bRootLocked = bRootLocked;
    Instance->unk_350 = unk_220;
    Instance->RootLockCoords = RootLockCoords;
    Instance->RootMove = RootMove;
    Instance->RootTurn = RootTurn;
    Instance->unk_214 = unk_26c;
    Instance->unk_220 = unk_278;
    Instance->unk_22c = unk_284;
    Instance->unk_238 = unk_290;
    Instance->unk_244 = unk_29c;
    Instance->unk_250 = unk_2a8;
    Instance->unk_25c = unk_2b4;
    Instance->AimedBones = AimedBones;
}

// UAnimInfo::Serialize
void UAnimInfo::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << AnimSets << AnimLinks << unk_38 << Channels << Scalers << BoneAdjustments
       << BoneDirections << NotifyChannel << unk_68 << BoneQuats << unk_78 << BonePositions
       << unk_90 << unk_9c << unk_a8 << unk_ac << unk_b0 << unk_b4 << unk_b8 << unk_bc << unk_c0
       << BoneChains << unk_cc << bMirrored << unk_d4 << MeshCoords << BodyTurn
       << BodyTurnTarget << unk_ec << BoneCoords << unk_104 << RootCoords << unk_140
       << StepDamping << StepDampingTarget << unk_158 << unk_15c << FeetIKFloorNormals
       << unk_16c << unk_170 << unk_17c << AimYaw1 << AimPitch1 << AimRoll << AimPitch2
       << AimYaw2 << AimYaw3 << AimPitch3 << AimYaw4 << AimPitch4 << AimYaw5 << AimPitch5
       << AimDeltaTime << AimFlags << AimMinYaw << AimMaxYaw << AimMinPitch << AimMaxPitch
       << AimTarget << AimForward << unk_1e4 << unk_1f0 << AimYawAxis << AimRollAxis << AimSpeed
       << AimReturnSpeed << bRootLocked << unk_220 << RootLockCoords << RootMove << RootTurn
       << unk_26c << unk_278 << unk_284 << unk_290 << unk_29c << unk_2a8 << unk_2b4
       << AimedBones;
}
