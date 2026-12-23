// pawn_damage.cpp -- the falling, hurt and dying pawn: its script events and its death animations
#include "pawn_action_events.h"
#include "../../mesh/mesh_instance_types.h"
#include "../../mesh/skeletal_animation_types.h"

// Direction spellings are inferred from the named actions in ASBasePawn::ExecuteAction.
enum EDeathDirection { DeathDown, DeathForward, DeathBack, DeathLeft, DeathRight, DeathDropAttack };

// PlayDeathAnimation is a descriptive name. The pawn type selects its attack or death sequence.
void ASBasePawn::PlayDeathAnimation(INT Direction)
{
    bLyingOnGround = 1;
    IK_Type = IKT_NONE;
    if (!bIsCrouched) {
        switch (Direction) {
        case DeathDropAttack:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, NAME_XxxxStAlAk0, 1.f, .25f);
            else
                PlayAnim(0, NAME_XxxxStAlAk2, 1.f, .25f);
            break;
        case DeathForward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStForward);
            else
                PlayAnim(0, ADeathStForward2H);
            break;
        case DeathBack:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStBack);
            else
                PlayAnim(0, ADeathStBack2H);
            break;
        case DeathLeft:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStLeft);
            else
                PlayAnim(0, ADeathStLeft2H);
            break;
        case DeathRight:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStRight);
            else
                PlayAnim(0, ADeathStRight2H);
            break;
        case DeathDown:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStDown);
            else
                PlayAnim(0, ADeathStDown2H);
            break;
        }
    } else {
        switch (Direction) {
        case DeathDropAttack:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, NAME_XxxxCrAlAk0);
            else
                PlayAnim(0, NAME_XxxxCrAlAk2);
            break;
        case DeathForward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrForward);
            else
                PlayAnim(0, ADeathCrForward2H);
            break;
        case DeathBack:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrBack);
            else
                PlayAnim(0, ADeathCrBack2H);
            break;
        case DeathLeft:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrLeft);
            else
                PlayAnim(0, ADeathCrLeft2H);
            break;
        case DeathRight:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrRight);
            else
                PlayAnim(0, ADeathCrRight2H);
            break;
        case DeathDown:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrDown);
            else
                PlayAnim(0, ADeathCrDown2H);
            break;
        }
    }
}

enum {
    SA_DIE_FORWARD = 40,
    SA_DIE_BACKWARD = 41,
    SA_DIE_LEFT = 42,
    SA_DIE_RIGHT = 43,
    SA_DIE_INPLACE = 44,
    SA_DIE_DROPATTACK = 46
};

void ASBasePawn::eventBeginStickySkin()
{
    ProcessEvent(FindFunctionChecked(NAME_BeginStickySkin, 0), 0, 0);
}

struct ASBasePawn_eventevStickyShockSfx_Parms {
    UBOOL bSpawn;
};

void ASBasePawn::eventevStickyShockSfx(UBOOL bSpawn)
{
    ASBasePawn_eventevStickyShockSfx_Parms Parms;
    Parms.bSpawn = bSpawn;
    ProcessEvent(FindFunctionChecked(NAME_evStickyShockSfx, 0), &Parms, 0);
}

struct ASBasePawn_eventPlayFirstPersonDamage_Parms {
    INT TheAction;
};

inline void ASBasePawn::eventPlayFirstPersonDamage(INT TheAction)
{
    ASBasePawn_eventPlayFirstPersonDamage_Parms Parms;
    Parms.TheAction = TheAction;
    ProcessEvent(FindFunctionChecked(NAME_PlayFirstPersonDamage, 0), &Parms, 0);
}

// The method name describes its role. SBase.u supplies the action and property names.
void ASBasePawn::PlayDamageAnimation(INT Action)
{
    USkeletalMeshInstance *Instance = static_cast<USkeletalMeshInstance *>(MeshInstance);
    if (MyWeapon && SPawnType == SPAWNDEFENSE)
        eventPlayFirstPersonDamage(Action);

    switch (Action) {
    case SA_DMG_SPECIAL_LEFT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsLt2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_RIGHT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsRt2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_FRONT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsFd2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_BACK:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsBk2, 1.f, 0.f);
        return;
    }

    if (!Velocity.IsZero()) {
        if (Action != SA_DMG_ELECTRIC) {
            Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
            PlayAnim(17, NAME_GoglStAlDn2, 1.f, 0.f);
            return;
        }
    } else if (Action != SA_DMG_ELECTRIC && Action != SA_DMG_ELECTRIC_NOANIMS) {
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_None, 0);
    }

    if (!bIsCrouched) {
        if (WeaponLoaded > 0) {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageStElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageStElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageStChestBack2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageStChestForward2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageStChestLeft2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageStChestRight2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageStArmLeft2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageStArmRight2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageStLegLeft2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageStLegRight2, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        } else {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageStElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageStElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageStChestBack0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageStChestForward0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageStChestLeft0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageStChestRight0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageStArmLeft0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageStArmRight0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageStLegLeft0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageStLegRight0, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        }
    } else {
        if (WeaponLoaded > 0) {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageCrElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageCrElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageCrChestBack2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageCrChestForward2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageCrChestLeft2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageCrChestRight2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageCrArmLeft2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageCrArmRight2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageCrLegLeft2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageCrLegRight2, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        } else {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageCrElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageCrElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageCrChestBack0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageCrChestForward0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageCrChestLeft0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageCrChestRight0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageCrArmLeft0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageCrArmRight0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageCrLegLeft0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageCrLegRight0, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        }
    }
}

// guess: every event here belongs to ASBasePawn. The falling physics of the pawn (0x1c6b40) sends
// them; the shared header's ASBasePawn does not declare them, so they sit on this placeholder type.
class UnkType_10ae77c0 : public UObject {
public:
    UBOOL IsListening(EName Event) const;   // name invented
    void eventMyFalling(FLOAT param_1);
    void eventFalling();
    UBOOL eventCanBeDropAttacked();
};

// guess: the four-byte parameter is a FLOAT, which the link passes on the stack.
struct UnkType_10ae77c0_eventMyFalling_Parms {
    FLOAT param_1;
};

struct UnkType_10ae77c0_eventCanBeDropAttacked_Parms {
    UBOOL ReturnValue;
};

typedef unsigned __int64 QWORD;

// The first of the names that have a bit in the probe mask.

// The state frame of an object, with its probe mask.
#pragma pack(push, 4)
struct FProbingStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
};
#pragma pack(pop)

// Whether the state the object is in, if any, listens for an event.
inline UBOOL UnkType_10ae77c0::IsListening(EName Event) const
{
    const FProbingStateFrame *Frame = (const FProbingStateFrame *)StateFrame;
    return !Frame || (Frame->ProbeMask & ((QWORD)1 << (Event - NAME_ProbeFirst)));
}

// MyFalling
void UnkType_10ae77c0::eventMyFalling(FLOAT param_1)
{
    UnkType_10ae77c0_eventMyFalling_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_MyFalling, 0), &Parms, 0);
}

// Falling: sent only while the state of the pawn listens for it.
void UnkType_10ae77c0::eventFalling()
{
    if (IsListening(NAME_Falling))
        ProcessEvent(FindFunctionChecked(NAME_Falling, 0), 0, 0);
}

// CanBeDropAttacked
UBOOL UnkType_10ae77c0::eventCanBeDropAttacked()
{
    UnkType_10ae77c0_eventCanBeDropAttacked_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CanBeDropAttacked, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Link scaffolding. These six named ExecuteAction arms supply the six constant directions.
// The retail caller has nine call sites, including paths shared by multiple actions.
void Driver_DeathAnimation(ASBasePawn *Pawn, INT Action) {
    switch (Action) {
    case SA_DIE_FORWARD:
        Pawn->PlayDeathAnimation(DeathForward);
        break;
    case SA_DIE_BACKWARD:
        Pawn->PlayDeathAnimation(DeathBack);
        break;
    case SA_DIE_LEFT:
        Pawn->PlayDeathAnimation(DeathLeft);
        break;
    case SA_DIE_RIGHT:
        Pawn->PlayDeathAnimation(DeathRight);
        break;
    case SA_DIE_INPLACE:
        Pawn->PlayDeathAnimation(DeathDown);
        break;
    case SA_DIE_DROPATTACK:
        Pawn->PlayDeathAnimation(DeathDropAttack);
        break;
    }
}

// Scaffolding for the link, not part of the unit: enough calls that the link keeps each event out of
// line, as retail does.
void Driver_PawnFallEvents(UnkType_10ae77c0 *Pawn, UnkType_10ae77c0 *Other, INT Action, FLOAT Value)
{
    switch (Action) {
    case 0:
        Pawn->eventMyFalling(Value);
        break;
    case 1:
        Other->eventMyFalling(Value);
        break;
    case 2:
        Pawn->eventFalling();
        break;
    case 3:
        Other->eventFalling();
        break;
    case 4:
        if (Pawn->eventCanBeDropAttacked())
            Other->eventFalling();
        break;
    case 5:
        if (Other->eventCanBeDropAttacked())
            Pawn->eventMyFalling(0.0f);
        break;
    }
}
