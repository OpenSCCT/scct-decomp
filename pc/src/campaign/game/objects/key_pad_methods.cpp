// key_pad_methods.cpp -- AEKeyPad: letters, light and access
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "key_pad.h"

// AEKeyPad::execClearLetterMesh: script native. Hides the letters that were typed.
void AEKeyPad::execClearLetterMesh(FFrame &Stack, void *const Result)
{
    P_FINISH;
    for (INT i = 0; i < MeshCode.Num(); i++)
        MeshCode(i)->bHidden = 1;
}

// AEKeyPad::execSwitchLight: script native. Switches the light behind the keys.
void AEKeyPad::execSwitchLight(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(Active);
    P_FINISH;
    SwitchLight(Active);
}

// AEKeyPad::execAccessGranted: script native. Opens the door for the one who typed the right code.
void AEKeyPad::execAccessGranted(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AController, Hacker);
    P_FINISH;
    AccessGranted(Hacker);
}
