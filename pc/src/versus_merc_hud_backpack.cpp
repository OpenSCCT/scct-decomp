#include "versus_sbase_classes.h"
#include "unreal_class.h"
#include "versus_merc_hud.h"
#include "versus_mgm_hud_context.h"
#include "versus_stock_class_objects.h"
#include "versus_mgm_inline_lookups.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);


enum { SelfPack, FriendPack, SecondFriendPack };
enum { UnavailableColor = 0x80808080, EmptyColor = 0xff0000ff, StockedColor = 0xffffffff };

#define BACKPACK_COUNT(Charges) FString::Printf(L"%i", (Charges) > 0 ? (Charges) : 0)

#define SET_CHARGE_COLOR(Panel, Slot, Charges) \
    if ((Charges) < 0) \
        Backpack[Panel].Text[Slot]->GetTextKeyframe()->Color = UnavailableColor; \
    else if ((Charges) == 0) \
        Backpack[Panel].Text[Slot]->GetTextKeyframe()->Color = EmptyColor; \
    else \
        Backpack[Panel].Text[Slot]->GetTextKeyframe()->Color = StockedColor;

#define SET_BACKPACK_LAYOUT(Panel, Label) \
    if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 4) { \
        Backpack[Panel].Page->GetChild(Label "4")->Visible = 0; \
        Backpack[Panel].Page->GetChild("Ico4")->Visible = 0; \
        if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 3) { \
            Backpack[Panel].Page->GetChild(Label "3")->Visible = 0; \
            Backpack[Panel].Page->GetChild("Ico3")->Visible = 0; \
            if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 2) { \
                Backpack[Panel].Page->GetChild(Label "2")->Visible = 0; \
                Backpack[Panel].Page->GetChild("Ico2")->Visible = 0; \
            } else { \
                Backpack[Panel].Page->GetChild(Label "1")->Visible = 1; \
                Backpack[Panel].Page->GetChild(Label "2")->Visible = 1; \
                Backpack[Panel].Page->GetChild("Ico1")->Visible = 1; \
                Backpack[Panel].Page->GetChild("Ico2")->Visible = 1; \
            } \
        } else { \
            Backpack[Panel].Page->GetChild(Label "1")->Visible = 1; \
            Backpack[Panel].Page->GetChild(Label "2")->Visible = 1; \
            Backpack[Panel].Page->GetChild(Label "3")->Visible = 1; \
            Backpack[Panel].Page->GetChild("Ico1")->Visible = 1; \
            Backpack[Panel].Page->GetChild("Ico2")->Visible = 1; \
            Backpack[Panel].Page->GetChild("Ico3")->Visible = 1; \
        } \
    } else { \
        Backpack[Panel].Page->GetChild(Label "1")->Visible = 1; \
        Backpack[Panel].Page->GetChild(Label "2")->Visible = 1; \
        Backpack[Panel].Page->GetChild(Label "3")->Visible = 1; \
        Backpack[Panel].Page->GetChild(Label "4")->Visible = 1; \
        Backpack[Panel].Page->GetChild("Ico1")->Visible = 1; \
        Backpack[Panel].Page->GetChild("Ico2")->Visible = 1; \
        Backpack[Panel].Page->GetChild("Ico3")->Visible = 1; \
        Backpack[Panel].Page->GetChild("Ico4")->Visible = 1; \
    }

void MercHud::UpdateBackpack()
{
    ASPlayerController *PC = Controller;
    if (!PC || !Pawn)
        return;

    ASInteractObject *Interaction;
    if (PC->IManager && (Interaction = PC->IManager->InteractionList[0]) != 0 &&
        Interaction->bHasFocus &&
        Interaction->IsA(&ASBackPackInteraction_PrivateStaticClass) &&
        Interaction->CanUse(PC) &&
        static_cast<ASBackPackInteraction *>(Controller->IManager->InteractionList[0])->Mate) {
        if (!Backpack[SelfPack].Page->Visible)
            Backpack[SelfPack].Page->SetVisible(1, 1);
        if (Backpack[FriendPack].Page->Visible)
            Backpack[FriendPack].Page->SetVisible(0, 1);
        if (Backpack[SecondFriendPack].Page->Visible)
            Backpack[SecondFriendPack].Page->SetVisible(0, 1);
        ASBasePawn *Mate = static_cast<ASBackPackInteraction *>(Controller->IManager->InteractionList[0])->Mate;
        if (Mate->aBackPackOwner_A == Pawn) {
            SET_CHARGE_COLOR(SelfPack, 0, Mate->aNbChargesGad_Mate_A0);
            Backpack[SelfPack].Labels[0] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A0);
            SET_CHARGE_COLOR(SelfPack, 1, Mate->aNbChargesGad_Mate_A1);
            Backpack[SelfPack].Labels[1] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A1);
            SET_CHARGE_COLOR(SelfPack, 2, Mate->aNbChargesGad_Mate_A2);
            Backpack[SelfPack].Labels[2] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A2);
            SET_CHARGE_COLOR(SelfPack, 3, Mate->aNbChargesGad_Mate_A3);
            Backpack[SelfPack].Labels[3] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A3);
        } else {
            SET_CHARGE_COLOR(SelfPack, 0, Mate->aNbChargesGad_Mate_B0);
            Backpack[SelfPack].Labels[0] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B0);
            SET_CHARGE_COLOR(SelfPack, 1, Mate->aNbChargesGad_Mate_B1);
            Backpack[SelfPack].Labels[1] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B1);
            SET_CHARGE_COLOR(SelfPack, 2, Mate->aNbChargesGad_Mate_B2);
            Backpack[SelfPack].Labels[2] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B2);
            SET_CHARGE_COLOR(SelfPack, 3, Mate->aNbChargesGad_Mate_B3);
            Backpack[SelfPack].Labels[3] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B3);
        }
        Backpack[SelfPack].Text[0]->SetExternalText(*Backpack[SelfPack].Labels[0]);
        Backpack[SelfPack].Text[1]->SetExternalText(*Backpack[SelfPack].Labels[1]);
        Backpack[SelfPack].Text[2]->SetExternalText(*Backpack[SelfPack].Labels[2]);
        Backpack[SelfPack].Text[3]->SetExternalText(*Backpack[SelfPack].Labels[3]);
        SET_BACKPACK_LAYOUT(SelfPack, "self");
    } else if (static_cast<ASBasePawn *>(Pawn)->SelectedGadget &&
               static_cast<ASBasePawn *>(Pawn)->SelectedGadget->IsA(&ASGadBackPack_PrivateStaticClass)) {
        if (!Backpack[SelfPack].Page->Visible) {
            Backpack[SelfPack].Page->SetVisible(1, 1);
            INT Count = static_cast<ASTeamInfo *>(Controller->GameReplicationInfo->Teams[1])->ClassInventory.Num();
            for (INT i = 0; i < Count; ++i) {
                ASGadget *Gadget = static_cast<ASGadget *>(static_cast<ASTeamInfo *>(GetMgmGameReplicationInfo()->Teams[1])->ClassInventory(i)->GetDefaultObject());
                for (INT j = 0; j < 4; ++j) {
                    if ((j == 0 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A0 == Gadget->GetUniqueIDByClass()) ||
                        (j == 1 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A1 == Gadget->GetUniqueIDByClass()) ||
                        (j == 2 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A2 == Gadget->GetUniqueIDByClass()) ||
                        (j == 3 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A3 == Gadget->GetUniqueIDByClass())) {
                        Backpack[FriendPack].Icons[j]->SetMaterial(Options->GetMaterial(appToAnsi(*Gadget->MagmaIconName, 0)));
                    }
                    if ((j == 0 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B0 == Gadget->GetUniqueIDByClass()) ||
                        (j == 1 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B1 == Gadget->GetUniqueIDByClass()) ||
                        (j == 2 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B2 == Gadget->GetUniqueIDByClass()) ||
                        (j == 3 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B3 == Gadget->GetUniqueIDByClass())) {
                        Backpack[SecondFriendPack].Icons[j]->SetMaterial(Options->GetMaterial(appToAnsi(*Gadget->MagmaIconName, 0)));
                    }
                }
            }
        }
        ASGadBackPack *Gadget = static_cast<ASGadBackPack *>(static_cast<ASBasePawn *>(Pawn)->SelectedGadget);
        if (static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A0 != -1)
            Backpack[FriendPack].Page->SetVisible(1, 1);
        if (static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B0 != -1)
            Backpack[SecondFriendPack].Page->SetVisible(1, 1);
        for (INT i = 0; i < 4; ++i) {
            Backpack[SelfPack].Labels[i] = BACKPACK_COUNT(Gadget->aNbChargesGad_Self[i]);
            SET_CHARGE_COLOR(SelfPack, i, Gadget->aNbChargesGad_Self[i]);
            Backpack[SelfPack].Text[i]->SetExternalText(*Backpack[SelfPack].Labels[i]);
        }
        SET_BACKPACK_LAYOUT(SelfPack, "self");
        if (Backpack[FriendPack].Page->Visible) {
            Backpack[FriendPack].Labels[0] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A0);
            SET_CHARGE_COLOR(FriendPack, 0, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A0);
            Backpack[FriendPack].Labels[1] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A1);
            SET_CHARGE_COLOR(FriendPack, 1, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A1);
            Backpack[FriendPack].Labels[2] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A2);
            SET_CHARGE_COLOR(FriendPack, 2, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A2);
            Backpack[FriendPack].Labels[3] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A3);
            SET_CHARGE_COLOR(FriendPack, 3, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A3);
            Backpack[FriendPack].Text[0]->SetExternalText(*Backpack[FriendPack].Labels[0]);
            Backpack[FriendPack].Text[1]->SetExternalText(*Backpack[FriendPack].Labels[1]);
            Backpack[FriendPack].Text[2]->SetExternalText(*Backpack[FriendPack].Labels[2]);
            Backpack[FriendPack].Text[3]->SetExternalText(*Backpack[FriendPack].Labels[3]);
            SET_BACKPACK_LAYOUT(FriendPack, "friend");
        }
        if (Backpack[SecondFriendPack].Page->Visible) {
            Backpack[SecondFriendPack].Labels[0] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B0);
            SET_CHARGE_COLOR(SecondFriendPack, 0, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B0);
            Backpack[SecondFriendPack].Labels[1] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B1);
            SET_CHARGE_COLOR(SecondFriendPack, 1, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B1);
            Backpack[SecondFriendPack].Labels[2] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B2);
            SET_CHARGE_COLOR(SecondFriendPack, 2, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B2);
            Backpack[SecondFriendPack].Labels[3] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B3);
            SET_CHARGE_COLOR(SecondFriendPack, 3, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B3);
            Backpack[SecondFriendPack].Text[0]->SetExternalText(*Backpack[SecondFriendPack].Labels[0]);
            Backpack[SecondFriendPack].Text[1]->SetExternalText(*Backpack[SecondFriendPack].Labels[1]);
            Backpack[SecondFriendPack].Text[2]->SetExternalText(*Backpack[SecondFriendPack].Labels[2]);
            Backpack[SecondFriendPack].Text[3]->SetExternalText(*Backpack[SecondFriendPack].Labels[3]);
            SET_BACKPACK_LAYOUT(SecondFriendPack, "friend");
        }
    } else {
        if (Backpack[SelfPack].Page->Visible)
            Backpack[SelfPack].Page->SetVisible(0, 1);
        if (Backpack[FriendPack].Page->Visible)
            Backpack[FriendPack].Page->SetVisible(0, 1);
        if (Backpack[SecondFriendPack].Page->Visible)
            Backpack[SecondFriendPack].Page->SetVisible(0, 1);
    }
}
