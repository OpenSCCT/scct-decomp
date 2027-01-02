// ai_controller_idle_animations.cpp -- AEAIController: the idle animations of a stressed character
#include "../../core/app_strings.h"
#include "../../math/app_math.h"
#include "../pawn/echelon_pawn.h"
#include "ai_controller.h"
#include "pattern.h"

// AEAIController::ReplaceIdleAnim (0x29a8f0) -- while the pattern is stressed and neither searches
// nor attacks, a normal idle animation gives way to one with the gun down. The name is invented.
// Where bUpperBodyOnly is set, the callers play the animation from the spine upward only.
void AEAIController::ReplaceIdleAnim(FName &Anim, UBOOL &bUpperBodyOnly)
{
    static FName s_LeanStNmAA1(L"LeanStNmAA1", FNAME_Intrinsic);
    static FName s_LeanStNmRL2(L"LeanStNmRL2", FNAME_Intrinsic);
    static FName s_LookStNmBB1(L"LookStNmBB1", FNAME_Intrinsic);
    static FName s_LookStNmBB1_Left(L"LookStNmBB1_Left", FNAME_Intrinsic);
    static FName s_LookStNmBB2(L"LookStNmBB2", FNAME_Intrinsic);
    static FName s_LookStNmBB2_Left(L"LookStNmBB2_Left", FNAME_Intrinsic);
    static FName s_LookStNmBk1(L"LookStNmBk1", FNAME_Intrinsic);
    static FName s_LookStNmBk2(L"LookStNmBk2", FNAME_Intrinsic);
    static FName s_LookStNmDn1(L"LookStNmDn1", FNAME_Intrinsic);
    static FName s_LookStNmDn2(L"LookStNmDn2", FNAME_Intrinsic);
    static FName s_LookStNmFB1(L"LookStNmFB1", FNAME_Intrinsic);
    static FName s_LookStNmFB2(L"LookStNmFB2", FNAME_Intrinsic);
    static FName s_LookStNmFd0(L"LookStNmFd0", FNAME_Intrinsic);
    static FName s_LookStNmFd1(L"LookStNmFd1", FNAME_Intrinsic);
    static FName s_LookStNmFd2(L"LookStNmFd2", FNAME_Intrinsic);
    static FName s_LookStNmLt0(L"LookStNmLt0", FNAME_Intrinsic);
    static FName s_LookStNmLt1(L"LookStNmLt1", FNAME_Intrinsic);
    static FName s_LookStNmLt2(L"LookStNmLt2", FNAME_Intrinsic);
    static FName s_LookStNmRt0(L"LookStNmRt0", FNAME_Intrinsic);
    static FName s_LookStNmRt1(L"LookStNmRt1", FNAME_Intrinsic);
    static FName s_LookStNmRt2(L"LookStNmRt2", FNAME_Intrinsic);
    static FName s_LookStNmUp1(L"LookStNmUp1", FNAME_Intrinsic);
    static FName s_LookStNmUp2(L"LookStNmUp2", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_cough(L"WaitStNmFd1_cough", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_odeur(L"WaitStNmFd1_odeur", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_rub_eyes(L"WaitStNmFd1_rub_eyes", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_scratch(L"WaitStNmFd1_scratch", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_wipe_forehead(L"WaitStNmFd1_wipe_forehead", FNAME_Intrinsic);
    static FName s_WaitStNmLt1_Pose(L"WaitStNmLt1_Pose", FNAME_Intrinsic);
    static FName s_WaitStNmLt1_Transition(L"WaitStNmLt1_Transition", FNAME_Intrinsic);
    static FName s_WaitStNmLt2_Pose(L"WaitStNmLt2_Pose", FNAME_Intrinsic);
    static FName s_WaitStNmLt2_Transition(L"WaitStNmLt2_Transition", FNAME_Intrinsic);
    static FName s_WaitStNrFd1_sleep(L"WaitStNrFd1_sleep", FNAME_Intrinsic);
    static FName s_WaitStNrFd1_sleep02(L"WaitStNrFd1_sleep02", FNAME_Intrinsic);
    static FName s_WaitStNrFd1_sneeze(L"WaitStNrFd1_sneeze", FNAME_Intrinsic);
    static FName s_WaitStNrFd2_sleep(L"WaitStNrFd2_sleep", FNAME_Intrinsic);
    static FName s_WaitStNrFd2_sleep02(L"WaitStNrFd2_sleep02", FNAME_Intrinsic);
    static FName s_LeanStNmAA2(L"LeanStNmAA2", FNAME_Intrinsic);
    static FName s_LeanStNmBB2(L"LeanStNmBB2", FNAME_Intrinsic);
    static FName s_LeanStNmBg2(L"LeanStNmBg2", FNAME_Intrinsic);
    static FName s_LeanStNmCC2(L"LeanStNmCC2", FNAME_Intrinsic);
    static FName s_LeanStNmDD2(L"LeanStNmDD2", FNAME_Intrinsic);
    static FName s_LeanStNmEE2(L"LeanStNmEE2", FNAME_Intrinsic);
    static FName s_LeanStNmFF2(L"LeanStNmFF2", FNAME_Intrinsic);
    static FName s_MappStNrNt0(L"MappStNrNt0", FNAME_Intrinsic);
    static FName s_MusiStNmNt1(L"MusiStNmNt1", FNAME_Intrinsic);
    static FName s_MusiStNmNt2(L"MusiStNmNt2", FNAME_Intrinsic);
    static FName s_WhatStNmNt0(L"WhatStNmNt0", FNAME_Intrinsic);
    static FName s_WhatStNmNt1(L"WhatStNmNt1", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_Lkdn(L"WaitStNmFd1_Lkdn", FNAME_Intrinsic);
    static FName s_WaitStNmFd1_Yawn(L"WaitStNmFd1_Yawn", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_LkDn(L"WaitStNmFd2_LkDn", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_Yawn(L"WaitStNmFd2_Yawn", FNAME_Intrinsic);
    static FName s_WetOStNmRn1(L"WetOStNmRn1", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_cough(L"WaitStNmFd2_cough", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_scratch(L"WaitStNmFd2_scratch", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_wipe_forehead(L"WaitStNmFd2_wipe_forehead", FNAME_Intrinsic);
    static FName s_WaitStNrFd2_sneeze(L"WaitStNrFd2_sneeze", FNAME_Intrinsic);
    static FName s_PrsoStNmAA2(L"PrsoStNmAA2", FNAME_Intrinsic);
    static FName s_PrsoStNmBB2(L"PrsoStNmBB2", FNAME_Intrinsic);
    static FName s_PrsoStNmCC2(L"PrsoStNmCC2", FNAME_Intrinsic);
    static FName s_PrsoStNmDD2(L"PrsoStNmDD2", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_odeur(L"WaitStNmFd2_odeur", FNAME_Intrinsic);
    static FName s_WaitStNmFd2_rub_eyes(L"WaitStNmFd2_rub_eyes", FNAME_Intrinsic);
    static FName s_NormalIdleAnims[] = {
        s_LeanStNmAA1, s_LeanStNmRL2, s_LookStNmBB1, s_LookStNmBB1_Left, s_LookStNmBB2,
        s_LookStNmBB2_Left, s_LookStNmBk1, s_LookStNmBk2, s_LookStNmDn1, s_LookStNmDn2,
        s_LookStNmFB1, s_LookStNmFB2, s_LookStNmFd0, s_LookStNmFd1, s_LookStNmFd2, s_LookStNmLt0,
        s_LookStNmLt1, s_LookStNmLt2, s_LookStNmRt0, s_LookStNmRt1, s_LookStNmRt2, s_LookStNmUp1,
        s_LookStNmUp2, s_WaitStNmFd1_cough, s_WaitStNmFd1_odeur, s_WaitStNmFd1_rub_eyes,
        s_WaitStNmFd1_scratch, s_WaitStNmFd1_wipe_forehead, s_WaitStNmLt1_Pose,
        s_WaitStNmLt1_Transition, s_WaitStNmLt2_Pose, s_WaitStNmLt2_Transition, s_WaitStNrFd1_sleep,
        s_WaitStNrFd1_sleep02, s_WaitStNrFd1_sneeze, s_WaitStNrFd2_sleep, s_WaitStNrFd2_sleep02,
        s_LeanStNmAA2, s_LeanStNmBB2, s_LeanStNmBg2, s_LeanStNmCC2, s_LeanStNmDD2, s_LeanStNmEE2,
        s_LeanStNmFF2, s_MappStNrNt0, s_MusiStNmNt1, s_MusiStNmNt2, s_WhatStNmNt0, s_WhatStNmNt1,
        s_WaitStNmFd1_Lkdn, s_WaitStNmFd1_Yawn, s_WaitStNmFd2_LkDn, s_WaitStNmFd2_Yawn,
        s_WetOStNmRn1, s_WaitStNmFd2_cough, s_WaitStNmFd2_scratch, s_WaitStNmFd2_wipe_forehead,
        s_WaitStNrFd2_sneeze, s_PrsoStNmAA2, s_PrsoStNmBB2, s_PrsoStNmCC2, s_PrsoStNmDD2,
        s_WaitStNmFd2_odeur, s_WaitStNmFd2_rub_eyes,
    };
    static FName s_LookStGDFB2(L"LookStGDFB2", FNAME_Intrinsic);
    static FName s_WaitStGDFd1_LookAround(L"WaitStGDFd1_LookAround", FNAME_Intrinsic);
    static FName s_WaitStGDFd2_LookAround(L"WaitStGDFd2_LookAround", FNAME_Intrinsic);

    if (!Pattern || !Pattern->IsStressed() || Pattern->bInSearch || Pattern->bInAttack)
        return;

    INT i;
    for (i = 0; i < (INT)ARRAY_COUNT(s_NormalIdleAnims); i++) {
        if (s_NormalIdleAnims[i] == Anim)
            break;
    }
    if (i >= (INT)ARRAY_COUNT(s_NormalIdleAnims))
        return;

    if (Anim == s_LookStNmFB1) {
        bUpperBodyOnly = 0;
    } else if (Anim == s_LeanStNmAA2) {
        Anim = EPawn->AWaitGD;
        bUpperBodyOnly = 0;
    } else if (Anim == s_WaitStNmFd2_cough || Anim == s_WaitStNmFd2_scratch
        || Anim == s_WaitStNmFd2_wipe_forehead || Anim == s_WaitStNrFd2_sneeze
        || Anim == s_WaitStNmFd1_cough || Anim == s_WaitStNmFd1_scratch
        || Anim == s_WaitStNmFd1_wipe_forehead || Anim == s_WaitStNrFd1_sneeze
        || Anim == s_WaitStNmFd1_odeur || Anim == s_WaitStNmFd1_rub_eyes
        || Anim == s_WaitStNmFd2_odeur || Anim == s_WaitStNmFd2_rub_eyes) {
        bUpperBodyOnly = 1;
    } else {
        INT Choice = appRand();
        if (EPawn->WeaponHandedness < 2) {
            if (Choice % 2) {
                Anim = s_WaitStGDFd1_LookAround;
                bUpperBodyOnly = 0;
            } else {
                Anim = s_LookStNmFB1;
                bUpperBodyOnly = 1;
            }
        } else {
            if (Choice % 2) {
                Anim = s_WaitStGDFd2_LookAround;
            } else {
                Anim = s_LookStGDFB2;
            }
            bUpperBodyOnly = 0;
        }
    }
}
