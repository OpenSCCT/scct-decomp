// player_hands.cpp -- what the player of AEPlayerController holds in his hands and how he carries it
#include "player_controller_view.h"
#include "../../mesh/skeletal_mesh.h"
#include "../objects/gameplay_object.h"
#include "../objects/knife.h"
#include "../objects/weapon.h"

// In echelon_player_controller_methods.cpp
void SetPartVisible(AEPlayerController *Controller, AActor *Part, UBOOL bVisible);

// AEPlayerController::execPlayCarryDoors (0x2bced0) -- script native 1394.
void AEPlayerController::execPlayCarryDoors(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bCrouched);
    P_GET_UBOOL(bLeftSide);
    P_GET_UBOOL(bSlide);
    P_FINISH;

    static FName CrouchLeft(L"CaryCrAlDr0L", FNAME_Intrinsic);
    static FName CrouchRight(L"CaryCrAlDr0R", FNAME_Intrinsic);
    static FName StandLeft(L"CaryStAlDr0L", FNAME_Intrinsic);
    static FName StandRight(L"CaryStAlDr0R", FNAME_Intrinsic);
    static FName CrouchSlideLeft(L"CaryCrSlDr0L", FNAME_Intrinsic);
    static FName CrouchSlideRight(L"CaryCrSlDr0R", FNAME_Intrinsic);
    static FName StandSlideLeft(L"CaryStSlDr0L", FNAME_Intrinsic);
    static FName StandSlideRight(L"CaryStSlDr0R", FNAME_Intrinsic);

    if (bCrouched) {
        if (bLeftSide)
            EPawn->PlayAnimOnly(bSlide ? CrouchSlideLeft : CrouchLeft, 1.0f, 0.1f, 0, 0, 0, 0);
        else
            EPawn->PlayAnimOnly(bSlide ? CrouchSlideRight : CrouchRight, 1.0f, 0.1f, 0, 0, 0, 0);
    } else {
        if (bLeftSide)
            EPawn->PlayAnimOnly(bSlide ? StandSlideLeft : StandLeft, 1.0f, 0.1f, 0, 0, 0, 0);
        else
            EPawn->PlayAnimOnly(bSlide ? StandSlideRight : StandRight, 1.0f, 0.1f, 0, 0, 0, 0);
    }
}

// AEPlayerController::ShowHandledObject (0x2c3290) -- shows or hides the object that the player handles from close by.
void AEPlayerController::ShowHandledObject(const eObjectType &Type, UBOOL bShow, UBOOL bKeepView)
{
    AEGameplayObject **Slot = 0;
    switch (Type) {
    case EOBJTYPE_Hacking:
        Slot = &HighResHacking;
        break;
    case EOBJTYPE_Lockpick:
        Slot = &HighResLockpick;
        break;
    case EOBJTYPE_Keypad:
        Slot = &HighResKeypad;
        break;
    case EOBJTYPE_Elevator:
        Slot = &HighResElevator;
        break;
    case EOBJTYPE_Detonator:
        Slot = &HighResDetonator;
        break;
    case EOBJTYPE_CryoTank:
        Slot = &HighResCryoTank;
        break;
    case EOBJTYPE_MissileHead:
        Slot = &HighResMissileHead;
        break;
    case EOBJTYPE_Crane:
        Slot = &HighResCrane;
        break;
    }

    UBOOL bOn = bShow;
    (*Slot)->bStasis = !bOn;
    (*Slot)->bIgnoreStasis = bOn;
    if (!bKeepView) {
        SetPartVisible(this, *Slot, bOn);
        bViewBlurred = bOn;
        eCurrentGUIType = bOn ? Type : 0;
        SetObjectLights(bShow, Type, *Slot);
    }
}

// AEPlayerController::AdjustHandItem (0x2bda50) -- closes the hand around the thing that the player holds, by the pose
// that the thing asks for or by its size.
void AEPlayerController::AdjustHandItem()
{
    if (XLevel->Engine->bMultiplayer && XLevel->Engine->bOnline)
        return;

    static FName HandTiny(L"ThroStNmTi0", FNAME_Intrinsic);
    static FName HandSmall(L"ThroStNmSm0", FNAME_Intrinsic);
    static FName HandMedium(L"ThroStNmMd0", FNAME_Intrinsic);
    static FName HandLarge(L"ThroStNmLg0", FNAME_Intrinsic);

    if (!EPawn)
        return;
    if (EPawn->HandItem && EPawn->HandItem != MainGun && EPawn->HandItem != HandGun
        && EPawn->HandItem != Knife) {
        if (!EPawn->HandItem->bHidden) {
            if (EPawn->HandItem->bDeleteMe) {
                EPawn->AnimBlendToAlpha(15, 0.0f, 0.2f);
                return;
            }
            switch (EPawn->HandItem->eHandPoseWhenPick) {
            case PHANDP_TINY:
                EPawn->PlayAnim(15, HandTiny, 1.0f, 0.0f, 1, 0, 0, 0);
                if (EPawn->MeshInstance)
                    ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                        0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                return;
            case PHANDP_SMALL:
                EPawn->PlayAnim(15, HandSmall, 1.0f, 0.0f, 1, 0, 0, 0);
                if (EPawn->MeshInstance)
                    ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                        0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                return;
            case PHANDP_MEDIUM:
                EPawn->PlayAnim(15, HandMedium, 1.0f, 0.0f, 1, 0, 0, 0);
                if (EPawn->MeshInstance)
                    ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                        0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                return;
            case PHANDP_LARGE:
                EPawn->PlayAnim(15, HandLarge, 1.0f, 0.0f, 1, 0, 0, 0);
                if (EPawn->MeshInstance)
                    ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                        0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                return;
            case PHANDP_WIDE:
                EPawn->PlayAnim(15, HandSmall, 1.0f, 0.0f, 1, 0, 0, 0);
                if (EPawn->MeshInstance)
                    ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                        0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                return;
            default:
                if (EPawn->HandItem) {
                    INT Size = (INT)EPawn->HandItem->CollisionRadius;
                    if (Size <= 2)
                        EPawn->PlayAnim(15, HandTiny, 1.0f, 0.0f, 1, 0, 0, 0);
                    else if (Size <= 4)
                        EPawn->PlayAnim(15, HandSmall, 1.0f, 0.0f, 1, 0, 0, 0);
                    else if (Size <= 6)
                        EPawn->PlayAnim(15, HandMedium, 1.0f, 0.0f, 1, 0, 0, 0);
                    else
                        EPawn->PlayAnim(15, HandLarge, 1.0f, 0.0f, 1, 0, 0, 0);
                    if (EPawn->MeshInstance)
                        ((USkeletalMeshInstance *)EPawn->MeshInstance)->ApplyBlendParams(15, 1.0f,
                            0.0f, 0.0f, FName(L"B R Hand", FNAME_Find));
                    return;
                }
                break;
            }
        }
        EPawn->AnimBlendToAlpha(15, 0.0f, 0.2f);
        return;
    }
    EPawn->AnimBlendToAlpha(15, 0.0f, 0.2f);
}

// AEPlayerController::execChooseAttachTag (0x2c4dc0) -- script native 3502.
void AEPlayerController::execChooseAttachTag(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Obj);
    P_FINISH;

    static FName TagTiny(L"tagPickUpTiny", FNAME_Intrinsic);
    static FName TagSmall(L"tagPickUpSmall", FNAME_Intrinsic);
    static FName TagMedium(L"tagPickUpMedium", FNAME_Intrinsic);
    static FName TagLarge(L"tagPickUpLarge", FNAME_Intrinsic);
    static FName TagWide(L"tagPickUpWide", FNAME_Intrinsic);

    AEGameplayObject *Item = (AEGameplayObject *)Obj;
    if (Item) {
        switch (Item->eHandPoseWhenPick) {
        case PHANDP_TINY:
            eventAttachObject(Item, TagTiny, -1, 0, NAME_None, NAME_None, NAME_None,
                GDefaultVector, FRotator(0, 0, 0));
            break;
        case PHANDP_SMALL:
            eventAttachObject(Item, TagSmall, -1, 0, NAME_None, NAME_None, NAME_None,
                GDefaultVector, FRotator(0, 0, 0));
            break;
        case PHANDP_MEDIUM:
            eventAttachObject(Item, TagMedium, -1, 0, NAME_None, NAME_None, NAME_None,
                GDefaultVector, FRotator(0, 0, 0));
            break;
        case PHANDP_LARGE:
            eventAttachObject(Item, TagLarge, -1, 0, NAME_None, NAME_None, NAME_None,
                GDefaultVector, FRotator(0, 0, 0));
            break;
        case PHANDP_WIDE:
            eventAttachObject(Item, TagWide, -1, 0, NAME_None, NAME_None, NAME_None,
                GDefaultVector, FRotator(0, 0, 0));
            break;
            default: {
                INT Size = (INT)Item->CollisionRadius;
                if (Size <= 2)
                    eventAttachObject(Item, TagTiny, -1, 0, NAME_None, NAME_None, NAME_None,
                        GDefaultVector, FRotator(0, 0, 0));
                else if (Size <= 4)
                    eventAttachObject(Item, TagSmall, -1, 0, NAME_None, NAME_None, NAME_None,
                        GDefaultVector, FRotator(0, 0, 0));
                else if (Size <= 6)
                    eventAttachObject(Item, TagMedium, -1, 0, NAME_None, NAME_None, NAME_None,
                        GDefaultVector, FRotator(0, 0, 0));
                else
                    eventAttachObject(Item, TagLarge, -1, 0, NAME_None, NAME_None, NAME_None,
                        GDefaultVector, FRotator(0, 0, 0));
                break;
            }
        }
    }
}
