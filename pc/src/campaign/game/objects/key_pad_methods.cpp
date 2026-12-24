// key_pad_methods.cpp -- AEKeyPad: letters, light and access
#include "../../script/script_frame.h"
#include "../../object/class.h"
#include "../../actor/controllers.h"
#include "../../core/compiled_out_check.h"
#include "../../level/level.h"
#include "key_button.h"
#include "../interactions/key_pad_interaction.h"
#include "key_pad.h"
#include "swinging_door.h"

// AEKeyPad::AssignedTo: overrides the function of AEDoorOpener. Fixes the pad beside its door.
void AEKeyPad::AssignedTo(AEBaseDoor *door)
{
    LinkedDoor = Cast<AESwingingDoor>(door);
    if (LinkedDoor) {
        SetBase(door);
        bLinkedOnFront = door->FrontOpener == this;
        SetRelativeLocation(FVector(107.0f, bLinkedOnFront ? -15.0f : 15.0f,
            LinkedDoor->GetRelativeZ()));
        SetRelativeRotation(FRotator(0, bLinkedOnFront ? -16383 : 16383, 0));
        SecDockStation = LinkedDoor->SecDockStation;
    }
}

// AEKeyPad::KeyPushed: types the character of the selected key, clears what was typed or compares
// it with the code.
void AEKeyPad::KeyPushed()
{
    if (SelectedButton < 0 || SelectedButton >= KeyButtons.Num() || !dDenied->bHidden
            || !dGranted->bHidden)
        return;

    static FName s_Use(L"s_Use", FNAME_Intrinsic);
    GotoState(s_Use);
    eventPlayButtonSound();
    AEKeyButton *Button = KeyButtons(SelectedButton);
    Button->eventPush(((AEKeyPadInteraction *)Interaction)->InteractionController->bIsPlayer);

    UBOOL bPlayer = 0;
    AEKeyPadInteraction *Pad = (AEKeyPadInteraction *)Interaction;
    if (Pad && Pad->InteractionController && Pad->InteractionController->bIsPlayer) {
        bPlayer = 1;
    } else {
        Button->HeatIntensity = CodeIntensity[InputedCode.Len()];
        if (!InputedCode.Len() && !bNoTimer) {
            FadeElapsedTime = 0;
            bButtonFaded = 0;
            bRunTimer = 1;
        }
    }
    if (SelectedButton == 9) {
        Reset();
    } else {
        InputedCode += Button->value;
        if (!ProcessAccessCode() && bPlayer) {
            INT Length = InputedCode.Len();
            MeshCode(Length - 1)->SetStaticMesh(Button->TextMesh);
            MeshCode(Length - 1)->bHidden = 0;
        }
    }
}

// AEKeyPad::HighResFromLowRes: takes the state of the pad in the level that the player looks at
// from close by.
void AEKeyPad::HighResFromLowRes(AEKeyPad *lowRes, AEKeyPadInteraction *keypadInt)
{
    SetStaticMesh(HighResMesh);
    for (INT i = 0; i < KeyButtons.Num(); i++) {
        AEKeyButton *Button = KeyButtons(i);
        Button->SetStaticMesh(HighResButtonMeshes(i));
        if (lowRes && lowRes->KeyButtons.Num() > i)
            Button->HeatIntensity = lowRes->KeyButtons(i)->HeatIntensity;
    }
    SetCollision(0);
    AccessCode = lowRes->AccessCode;
    LinkedLowRes = lowRes;
    lowRes->LinkedHighRes = this;
    Interaction = lowRes->Interaction;
    if (!HighResDock)
        HighResDock = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    HighResDock->bRenderAtEndOfFrame = 1;
    HighResDock->bRemote = bRemote;
    HighResDock->SetCollision(0);
    HighResDock->SetStaticMesh(HighResDockMesh);
    HighResDock->SetBase(this);
    HighResDock->SetRelativeLocation(FVector(-110.0f, 0, 0));
    HighResDock->SetRelativeRotation(FRotator(0, 0, 0));
    HighResDock->bElectricObject = 0;
    keypadInt->ViewRelativeLocation =
        ((AEKeyPadInteraction *)keypadInt->GetClass()->Defaults.Data)->ViewRelativeLocation;
    HighResDock->SetDrawScale3D(FVector(1.0f, 1.0f, 1.0f));
    HighResDock->bFlipNormals = 0;
    if (!lowRes->LinkedDoor) {
        HighResDock->SetStaticMesh(0);
        keypadInt->ViewRelativeLocation.X = 182.0f;
    } else if (lowRes->bLinkedOnFront) {
        HighResDock->SetDrawScale3D(FVector(1.0f, -1.0f, 1.0f));
        HighResDock->bFlipNormals = 1;
    }
}

// AEKeyPad::GlowSelected: lights the key that is selected, and hands the light on to the pad in the
// level.
void AEKeyPad::GlowSelected()
{
    for (INT i = 0; i < KeyButtons.Num(); i++) {
        AEKeyButton *Button = KeyButtons(i);
        Button->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
        Button->bSpecialLit = bSpecialLit;
        Button->AmbientGlow = AmbientGlow;
        Button->Skins.Empty();
    }
    if (SelectedButton != -1) {
        AEKeyButton *Button = KeyButtons(SelectedButton);
        Button->AmbientGlow *= 2;
        Button->Skins.AddItem(selMaterial);
    }
    for (INT j = 0; j < MeshCode.Num(); j++)
        MeshCode(j)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    dDenied->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    dGranted->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    if (LinkedLowRes)
        LinkedLowRes->GlowSelected();
}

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

// AEKeyPad::CreateButton: puts a key at its place on the pad. It types the text of val.
void AEKeyPad::CreateButton(const FVector &offset, const FString &val)
{
    AEKeyButton *Button = Cast<AEKeyButton>(XLevel->SpawnActor(
        AEKeyButton::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    INT Index = KeyButtons.Num();
    Button->SetStaticMesh(LowResButtonMeshes(Index));
    Button->eventSetRelativeOffset(GDefaultVector);
    Button->value = val;
    Button->TextMesh = HighResTextMeshes(Index);
    memcpy(Button->PerPixelLightsList, PerPixelLightsList, sizeof(PerPixelLightsList));
    KeyButtons.AddItem(Button);
}

// AEKeyPad::PostBeginPlay: overrides the function of AEGameplayObject. Makes the keys, the letters
// and the two signs that say whether the code was right.
void AEKeyPad::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();

    CreateButton(FVector(), FString(L"1"));
    CreateButton(FVector(), FString(L"2"));
    CreateButton(FVector(), FString(L"3"));
    CreateButton(FVector(), FString(L"4"));
    CreateButton(FVector(), FString(L"5"));
    CreateButton(FVector(), FString(L"6"));
    CreateButton(FVector(), FString(L"7"));
    CreateButton(FVector(), FString(L"8"));
    CreateButton(FVector(), FString(L"9"));
    CreateButton(FVector(), FString(L"*"));
    CreateButton(FVector(), FString(L"0"));
    CreateButton(FVector(), FString(L"#"));
    CreateTextMesh();

    dDenied = Cast<AEGameplayObject>(XLevel->SpawnActor(
        AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    dDenied->SetCollision(0);
    dDenied->SetBase(this);
    dDenied->SetRelativeLocation(GDefaultVector);
    dDenied->SetRelativeRotation(FRotator(0, 0, 0));
    dDenied->SetStaticMesh(DeniedMesh);
    dDenied->bHidden = 1;

    dGranted = Cast<AEGameplayObject>(XLevel->SpawnActor(
        AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    dGranted->SetCollision(0);
    dGranted->SetBase(this);
    dGranted->SetRelativeLocation(GDefaultVector);
    dGranted->SetRelativeRotation(FRotator(0, 0, 0));
    dGranted->SetStaticMesh(GrantedMesh);
    dGranted->bHidden = 1;

    Reset();
}

// AEKeyPad::CreateTextMesh: makes the six letters of the display, hidden until a key is pressed.
void AEKeyPad::CreateTextMesh()
{
    for (INT i = 0; i < 6; i++) {
        check(XLevel);
        FVector Offset = GDefaultVector;
        Offset.Y -= i * 5.0f;
        AEGameplayObject *Mesh = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
        Mesh->SetCollision(0);
        Mesh->SetBase(this);
        Mesh->SetStaticMesh(0);
        Mesh->SetRelativeLocation(Offset);
        Mesh->bHidden = 1;
        Mesh->HeatIntensity = 1.0f;
        MeshCode.AddItem(Mesh);
    }
}
