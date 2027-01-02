// notify_actions.cpp -- the sounds and the functions of the script that animations start
#include "notify_views.h"
#include "../object/field_iterator.h"
#include "../object/property.h"

template<> UProperty *FindField<UProperty>(UStruct *Owner, const TCHAR *Name);              // 0xe41b0

// UAnimNotify_Sound::Notify: slot 24. The editor plays the sound through a command of the sound system.
void UAnimNotify_Sound::Notify(USkeletalMeshInstance *Instance, AActor *Owner)
{
    if (GIsEditor) {
        if (Sound && Owner->XLevel->Engine->Audio) {
            TCHAR Command[512];
            Owner->XLevel->Engine->Audio->SetViewport(Owner->XLevel->Engine->Client->Viewports(0));
            appSprintf(Command, L"PLAY NAME=\"");
            appStrcat(Command, Sound->GetName());
            appStrcat(Command, L"\"");
            Owner->XLevel->Engine->Audio->Exec(Command, *GLog);
        }
    } else if (Sound && Owner) {
        UAudioSubsystem *Audio = Owner->XLevel->Engine->Audio;
        if (Audio && (!Owner->bIsNPCPawn || !Instance->NotifyChannel))
            Audio->PlayNotifySound(Owner, (USound *)Sound, unk_3c, unk_34, unk_38, unk_40_0, Instance->NotifyChannel,
                                   Instance->NotifyObject);
    }
}

// UAnimNotify_Script::Notify: slot 24. The editor plays the sound of a step in place of every function.
void UAnimNotify_Script::Notify(USkeletalMeshInstance *Instance, AActor *Owner)
{
    if (NotifyName != NAME_None) {
        if (GIsEditor && Owner->XLevel->Engine->Audio) {
            TCHAR Command[256];
            Owner->XLevel->Engine->Audio->SetViewport(Owner->XLevel->Engine->Client->Viewports(0));
            appSprintf(Command, L"PLAY NAME=\"Play_AnimNotify_Walk\"");
            Owner->XLevel->Engine->Audio->Exec(Command, *GLog);
            return;
        }
        if (bNotifyController) {
            UProperty *Property = FindField<UProperty>(Owner->GetClass(), L"Controller");
            if (Property) {
                AActor **Controller = (AActor **)((BYTE *)Owner + Property->Offset);
                if (*Controller)
                    Owner = *Controller;
            }
        } else if (appStrstr(*NotifyName, L"Play") && Instance->NotifyChannel)
            return;
        UFunction *Function = Owner->FindFunction(NotifyName);
        if (Function)
            Owner->ProcessEvent(Function, 0);
    }
}
