// saved_animation_state.cpp -- the animations of a character that has no instance for a while
#include "pawn_animation_views.h"

typedef char CheckPawnLayout[sizeof(APawn) == 0x524 ? 1 : -1];

// Retail calls these in the code of this file.
template<> INT TArray<UMeshAnimation *>::AddItem(UMeshAnimation *const &Item);              // 0xe8ae0
template<> void TSArray<FAnimLink>::Empty(INT Slack);                                       // 0xe9330

// USkeletalMeshInstance::SaveAnimState: slot 65. Only the characters that the game moves keep anything. The name is invented.
void USkeletalMeshInstance::SaveAnimState()
{
    APawn *Pawn = (APawn *)Owner;
    if (Pawn && Pawn->bIsNPCPawn) {
        if (BoneDirections.Num()) {
            Pawn->SavedBoneDirections.Empty(BoneDirections.Num());
            for (INT i = 0; i < BoneDirections.Num(); i++)
                Pawn->SavedBoneDirections.AddItem(BoneDirections(i));
        }
        if (AnimSets.Num()) {
            Pawn->SavedAnimSets.Empty(AnimSets.Num());
            for (INT i = 0; i < AnimSets.Num(); i++)
                Pawn->SavedAnimSets.AddItem(AnimSets(i));
        }
    }
}

// USkeletalMeshInstance::RestoreAnimState: slot 66. The links to the animations are made anew later. The name is invented.
void USkeletalMeshInstance::RestoreAnimState()
{
    APawn *Pawn = (APawn *)Owner;
    if (Pawn && Pawn->bIsNPCPawn) {
        if (Pawn->SavedBoneDirections.Num()) {
            BoneDirections.Empty();
            for (INT i = 0; i < Pawn->SavedBoneDirections.Num(); i++)
                BoneDirections.AddItem(Pawn->SavedBoneDirections(i));
            Pawn->SavedBoneDirections.Empty();
        }
        if (Pawn->SavedAnimSets.Num()) {
            AnimLinks.Empty(0);
            AnimSets.Empty();
            for (INT i = 0; i < Pawn->SavedAnimSets.Num(); i++)
                AnimSets.AddItem(Pawn->SavedAnimSets(i));
            Pawn->SavedAnimSets.Empty();
        }
    }
}
