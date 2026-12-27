#include "../game/sbase_classes.h"
#include "../object/class.h"
#include "player_hud_classes.h"
#include "mgm_hud_context.h"
#include "../object/stock_class_objects.h"
#include "../magma/inline_lookups.h"
#include "../core/empty_text.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);


enum { UnavailableColor = 0x80808080, EmptyColor = 0xff0000ff, StockedColor = 0xffffffff };

#define BACKPACK_COUNT(Charges) FString::Printf(L"%i", (Charges) > 0 ? (Charges) : 0)

#define SET_CHARGE_COLOR(Panel, Slot, Charges) \
    if ((Charges) < 0) \
        Panel##Text[Slot]->GetKeyframe()->TextColor = UnavailableColor; \
    else if ((Charges) == 0) \
        Panel##Text[Slot]->GetKeyframe()->TextColor = EmptyColor; \
    else \
        Panel##Text[Slot]->GetKeyframe()->TextColor = StockedColor;

#define SET_BACKPACK_LAYOUT(Panel, Label) \
    if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 4) { \
        Panel##Page->GetChild(Label "4")->Visible = 0; \
        Panel##Page->GetChild("Ico4")->Visible = 0; \
        if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 3) { \
            Panel##Page->GetChild(Label "3")->Visible = 0; \
            Panel##Page->GetChild("Ico3")->Visible = 0; \
            if (static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets < 2) { \
                Panel##Page->GetChild(Label "2")->Visible = 0; \
                Panel##Page->GetChild("Ico2")->Visible = 0; \
            } else { \
                Panel##Page->GetChild(Label "1")->Visible = 1; \
                Panel##Page->GetChild(Label "2")->Visible = 1; \
                Panel##Page->GetChild("Ico1")->Visible = 1; \
                Panel##Page->GetChild("Ico2")->Visible = 1; \
            } \
        } else { \
            Panel##Page->GetChild(Label "1")->Visible = 1; \
            Panel##Page->GetChild(Label "2")->Visible = 1; \
            Panel##Page->GetChild(Label "3")->Visible = 1; \
            Panel##Page->GetChild("Ico1")->Visible = 1; \
            Panel##Page->GetChild("Ico2")->Visible = 1; \
            Panel##Page->GetChild("Ico3")->Visible = 1; \
        } \
    } else { \
        Panel##Page->GetChild(Label "1")->Visible = 1; \
        Panel##Page->GetChild(Label "2")->Visible = 1; \
        Panel##Page->GetChild(Label "3")->Visible = 1; \
        Panel##Page->GetChild(Label "4")->Visible = 1; \
        Panel##Page->GetChild("Ico1")->Visible = 1; \
        Panel##Page->GetChild("Ico2")->Visible = 1; \
        Panel##Page->GetChild("Ico3")->Visible = 1; \
        Panel##Page->GetChild("Ico4")->Visible = 1; \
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
        if (!SelfPackPage->Visible)
            SelfPackPage->SetVisible(1, 1);
        if (FriendPackPage->Visible)
            FriendPackPage->SetVisible(0, 1);
        if (SecondFriendPackPage->Visible)
            SecondFriendPackPage->SetVisible(0, 1);
        ASBasePawn *Mate = static_cast<ASBackPackInteraction *>(Controller->IManager->InteractionList[0])->Mate;
        if (Mate->aBackPackOwner_A == Pawn) {
            SET_CHARGE_COLOR(SelfPack, 0, Mate->aNbChargesGad_Mate_A0);
            SelfPackLabels[0] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A0);
            SET_CHARGE_COLOR(SelfPack, 1, Mate->aNbChargesGad_Mate_A1);
            SelfPackLabels[1] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A1);
            SET_CHARGE_COLOR(SelfPack, 2, Mate->aNbChargesGad_Mate_A2);
            SelfPackLabels[2] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A2);
            SET_CHARGE_COLOR(SelfPack, 3, Mate->aNbChargesGad_Mate_A3);
            SelfPackLabels[3] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_A3);
        } else {
            SET_CHARGE_COLOR(SelfPack, 0, Mate->aNbChargesGad_Mate_B0);
            SelfPackLabels[0] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B0);
            SET_CHARGE_COLOR(SelfPack, 1, Mate->aNbChargesGad_Mate_B1);
            SelfPackLabels[1] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B1);
            SET_CHARGE_COLOR(SelfPack, 2, Mate->aNbChargesGad_Mate_B2);
            SelfPackLabels[2] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B2);
            SET_CHARGE_COLOR(SelfPack, 3, Mate->aNbChargesGad_Mate_B3);
            SelfPackLabels[3] = BACKPACK_COUNT(Mate->aNbChargesGad_Mate_B3);
        }
        SelfPackText[0]->SetText(TextOf(SelfPackLabels[0]));
        SelfPackText[1]->SetText(TextOf(SelfPackLabels[1]));
        SelfPackText[2]->SetText(TextOf(SelfPackLabels[2]));
        SelfPackText[3]->SetText(TextOf(SelfPackLabels[3]));
        SET_BACKPACK_LAYOUT(SelfPack, "self");
    } else if (static_cast<ASBasePawn *>(Pawn)->SelectedGadget &&
               static_cast<ASBasePawn *>(Pawn)->SelectedGadget->IsA(&ASGadBackPack_PrivateStaticClass)) {
        if (!SelfPackPage->Visible) {
            SelfPackPage->SetVisible(1, 1);
            INT Count = static_cast<ASTeamInfo *>(Controller->GameReplicationInfo->Teams[1])->ClassInventory.Num();
            for (INT i = 0; i < Count; ++i) {
                ASGadget *Gadget = static_cast<ASGadget *>(static_cast<UObject *>(static_cast<ASTeamInfo *>(GetMgmGameReplicationInfo()->Teams[1])->ClassInventory(i)->Defaults.Data));
                for (INT j = 0; j < 4; ++j) {
                    if ((j == 0 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A0 == Gadget->GetUniqueIDByClass()) ||
                        (j == 1 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A1 == Gadget->GetUniqueIDByClass()) ||
                        (j == 2 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A2 == Gadget->GetUniqueIDByClass()) ||
                        (j == 3 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A3 == Gadget->GetUniqueIDByClass())) {
                        FriendPackIcons[j]->SetMaterial(Options->GetMaterial(appToAnsi(TextOf(Gadget->MagmaIconName), 0)));
                    }
                    if ((j == 0 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B0 == Gadget->GetUniqueIDByClass()) ||
                        (j == 1 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B1 == Gadget->GetUniqueIDByClass()) ||
                        (j == 2 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B2 == Gadget->GetUniqueIDByClass()) ||
                        (j == 3 && static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B3 == Gadget->GetUniqueIDByClass())) {
                        SecondFriendPackIcons[j]->SetMaterial(Options->GetMaterial(appToAnsi(TextOf(Gadget->MagmaIconName), 0)));
                    }
                }
            }
        }
        ASGadBackPack *Gadget = static_cast<ASGadBackPack *>(static_cast<ASBasePawn *>(Pawn)->SelectedGadget);
        if (static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_A0 != -1)
            FriendPackPage->SetVisible(1, 1);
        if (static_cast<ASBasePawn *>(Pawn)->aIDGad_Mate_B0 != -1)
            SecondFriendPackPage->SetVisible(1, 1);
        for (INT i = 0; i < 4; ++i) {
            SelfPackLabels[i] = BACKPACK_COUNT(Gadget->aNbChargesGad_Self[i]);
            SET_CHARGE_COLOR(SelfPack, i, Gadget->aNbChargesGad_Self[i]);
            SelfPackText[i]->SetText(TextOf(SelfPackLabels[i]));
        }
        SET_BACKPACK_LAYOUT(SelfPack, "self");
        if (FriendPackPage->Visible) {
            FriendPackLabels[0] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A0);
            SET_CHARGE_COLOR(FriendPack, 0, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A0);
            FriendPackLabels[1] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A1);
            SET_CHARGE_COLOR(FriendPack, 1, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A1);
            FriendPackLabels[2] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A2);
            SET_CHARGE_COLOR(FriendPack, 2, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A2);
            FriendPackLabels[3] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A3);
            SET_CHARGE_COLOR(FriendPack, 3, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_A3);
            FriendPackText[0]->SetText(TextOf(FriendPackLabels[0]));
            FriendPackText[1]->SetText(TextOf(FriendPackLabels[1]));
            FriendPackText[2]->SetText(TextOf(FriendPackLabels[2]));
            FriendPackText[3]->SetText(TextOf(FriendPackLabels[3]));
            SET_BACKPACK_LAYOUT(FriendPack, "friend");
        }
        if (SecondFriendPackPage->Visible) {
            SecondFriendPackLabels[0] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B0);
            SET_CHARGE_COLOR(SecondFriendPack, 0, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B0);
            SecondFriendPackLabels[1] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B1);
            SET_CHARGE_COLOR(SecondFriendPack, 1, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B1);
            SecondFriendPackLabels[2] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B2);
            SET_CHARGE_COLOR(SecondFriendPack, 2, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B2);
            SecondFriendPackLabels[3] = BACKPACK_COUNT(static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B3);
            SET_CHARGE_COLOR(SecondFriendPack, 3, static_cast<ASBasePawn *>(Pawn)->aNbChargesGad_Mate_B3);
            SecondFriendPackText[0]->SetText(TextOf(SecondFriendPackLabels[0]));
            SecondFriendPackText[1]->SetText(TextOf(SecondFriendPackLabels[1]));
            SecondFriendPackText[2]->SetText(TextOf(SecondFriendPackLabels[2]));
            SecondFriendPackText[3]->SetText(TextOf(SecondFriendPackLabels[3]));
            SET_BACKPACK_LAYOUT(SecondFriendPack, "friend");
        }
    } else {
        if (SelfPackPage->Visible)
            SelfPackPage->SetVisible(0, 1);
        if (FriendPackPage->Visible)
            FriendPackPage->SetVisible(0, 1);
        if (SecondFriendPackPage->Visible)
            SecondFriendPackPage->SetVisible(0, 1);
    }
}
