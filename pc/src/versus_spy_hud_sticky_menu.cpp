#include "versus_spy_hud.h"
#include "versus_globals.h"

struct RuntimeClass {
    BYTE Unknown00[0x10c];
    DWORD ClassPrime;
    DWORD ClassPrimeProduct;
};

class ASGadget {
public:
    BYTE Unknown00[0x24];
    RuntimeClass *Class;

    UBOOL IsA(RuntimeClass *Base) const
    {
        return (!Base || Class == Base) ? 1 : Class->ClassPrimeProduct % Base->ClassPrime == 0;
    }
};

class ASGadStickyCam : public ASGadget {
public:
    BYTE Unknown28[0x358 - sizeof(ASGadget)];
    FString TextMenu[3];
    INT iCurrentSelectedMenu;
    INT iNbSmokeChargeForCurrentSticky;
    INT iCanUse[2];
};

class ASBasePawn {
public:
    BYTE Unknown00[0x604];
    class AActor *UsedObject;
    BYTE Unknown608[0xa90 - 0x608];
    ASGadget *SelectedGadget;
};

class ASPlayerController {
public:
    BYTE Unknown00[0x774];
    ASBasePawn *SBPawn;
};

struct MgmTextKeyframe : public MgmRectKeyframe {
    DWORD Color;
};

static inline TCHAR *MenuText(FString &String)
{
    return String.Num() ? static_cast<TCHAR *>(String.Data) : const_cast<TCHAR *>(L"");
}

void SpyHud::UpdateStickyCameraMenu()
{
    ASGadget *Selected = Controller->SBPawn->SelectedGadget;
    if (Selected->IsA(&class_object_ASGadStickyCam)) {
        ASGadStickyCam *Gadget = static_cast<ASGadStickyCam *>(Selected);
        for (INT i = 0; i < 3; ++i) {
            static_cast<MgmTextContent *>(StickyCamText(i)->Content)->SetExternalText(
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
                Text->Color = i == Gadget->iCurrentSelectedMenu ? 0xffffffff : 0xffc8c8c8;
            else
                Text->Color = 0x80808080;
        }
    } else {
        StickyCam->SetVisible(0, 1);
    }
}
