#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../core/global_context.h"
#include "../game/gadgets/gadgets.h"
#include "../game/pawn/spawns.h"
#include "../game/player/splayer_controller.h"

struct RuntimeClass {
    BYTE Unknown00[0x10c];
    DWORD ClassPrime;
    DWORD ClassPrimeProduct;
};

static inline TCHAR *MenuText(FString &String)
{
    return String.Num() ? static_cast<TCHAR *>(String.Data) : const_cast<TCHAR *>(L"");
}

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return ((RuntimeClass *)Class)->ClassPrimeProduct % ((RuntimeClass *)SomeBase)->ClassPrime == 0;
}

void SpyHud::UpdateStickyCameraMenu()
{
    ASGadget *Selected = Controller->SBPawn->SelectedGadget;
    if (Selected->IsA((UClass *)&class_object_ASGadStickyCam)) {
        ASGadStickyCam *Gadget = static_cast<ASGadStickyCam *>(Selected);
        for (INT i = 0; i < 3; ++i) {
            static_cast<MgmText *>(StickyCamText(i)->Content)->SetText(
                MenuText(Gadget->TextMenu[i]));
            if (i == 1 && !Controller->SBPawn->UsedObject)
                continue;
            MgmTextKeyframe *Text = static_cast<MgmTextKeyframe *>(StickyCamText(i)->Content->Keyframe);
            if (i == Gadget->iCurrentSelectedMenu) {
                MgmPoint TextPosition;
                MgmPoint ButtonPosition;
                Text->GetPosition(TextPosition);
                StickyCamButtonImage->GetPosition(ButtonPosition);
                TextPosition.X = ButtonPosition.X;
                StickyCamButtonImage->SetPosition(TextPosition);
            }
            if (Gadget->iCanUse[i] || i == 2)
                Text->TextColor = i == Gadget->iCurrentSelectedMenu ? 0xffffffff : 0xffc8c8c8;
            else
                Text->TextColor = 0x80808080;
        }
    } else {
        StickyCam->SetVisible(0, 1);
    }
}
