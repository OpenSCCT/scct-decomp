// versus_sbase_hud_malfunction_marks.cpp -- the marks over the game play objects that are out of order
//
// The function as in versus_sbase_hud_malfunctions.cpp. This file gives its exception clean-up too.
#include "versus_sbase_hud_marks_scene.h"

#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

// Engine.TeamInfo and Engine.PlayerReplicationInfo, as far as the members read here
class ATeamInfo : public AActor {
public:
    FString TeamName;
    INT     Size;
    FLOAT   Score;
    INT     TeamIndex;
};

class APlayerReplicationInfo : public AActor {
public:
    FString    StringSpectating;
    FString    StringUnknown;
    FString    PlayerName;
    FString    CharacterName;
    FString    OldCharacterName;
    FString    OldName;
    FString    PreviousName;
    FString    sSpectatorMode;
    FString    sRespawnTime;
    FString    sFollowPlayer;
    FString    sScore;
    FString    sDeath;
    FString    sObjectives;
    FString    sSpawnLeft;
    FString    sNoRespawnLeft;
    FString    sRemainingTime;
    FString    sPressStart;
    UClass    *VoiceType;
    ATeamInfo *Team;
};

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
FLOAT __cdecl Select3_4f040(FLOAT X, FLOAT Min, FLOAT Max);     // name invented (0x4f040)
extern FColor GMalfunctionColor;    // name invented (RVA 0x373bf4)
extern INT unk_10c913ac;

// Name invented; FMatrix::TransformFVector does the same.
inline FVector ToScreen(const FMatrix &Matrix, const FVector &V)
{
    return Matrix.TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
}

// ASHud::UnkFunc_10afb090: marks every malfunctioning object with a sign that blinks and grows as the
// player comes near, and writes the distance to it above the sign
void ASHud::UnkFunc_10afb090(UCanvas *Canvas)
{
    if (MalfunctionGamePlayObjects.Num() <= 0)
        return;

    Canvas->Font = Canvas->TinyFont;
    Canvas->Style = 5;
    // FAKEMATCH: the original is a plain copy of a color that the compiler reads as one word (0x1fb0cb)
    *(DWORD *)&Canvas->DrawColor = *(DWORD *)&GMalfunctionColor;

    UViewport *Viewport = (UViewport *)PlayerOwner->Player;
    APlayerController *Viewer = Viewport->Actor;
    AActor *ViewActor = 0;
    Viewer->PlayerCalcView(ViewActor, Viewer->Location, Viewer->Rotation, 1);
    FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Viewer, ViewActor,
                              Viewer->FovAngle);
    FCanvasUtil CanvasUtil(&Viewport->RenderTarget, Viewport->RenderInterface);

    for (INT n = 0; n < MalfunctionGamePlayObjects.Num(); n++) {
        FVector Spot = ToScreen(CanvasUtil.CanvasToScreen,
                                SceneNode.Project(MalfunctionGamePlayObjects(n)));
        if (Spot.X < Canvas->ClipX - 20.0f && Spot.X > 20.0f && Spot.Y < Canvas->ClipY - 20.0f
            && Spot.Y > 20.0f && Spot.Z < 1.0f) {
            FLOAT Distance = appSqrt((MalfunctionGamePlayObjects(n) - P->Location).SizeSquared());
            FLOAT Scale = Select3_4f040((3000.0f - Distance) * 0.0006f, 0.6f, 1.5f);
            if (unk_10c913ac) {
                Canvas->DrawColor.A =
                    (BYTE)(Select3_4f040((2500.0f - Distance) * 0.068f, 0.0f, 135.0f) + 90.0f);
            } else {
                Canvas->DrawColor.A =
                    (BYTE)(Select3_4f040((2500.0f - Distance) * 0.068f, 0.0f, 135.0f) + 120.0f);
                TCHAR Text[50];
                appSprintf(Text, L"%.0f %s", Distance * fDistanceUnit, *StrDistanceUnit);
                UFont *Font = Canvas->Font;
                INT XL, YL;
                Canvas->CurX = 0.0f;
                Canvas->CurY = 0.0f;
                Canvas->WrappedPrint(0, XL, YL, Font, 1.0f, 1.0f, 0, Text);
                Canvas->CurX = Spot.X - XL * 0.5f;
                Canvas->CurY = Spot.Y - Scale * 16.0f - 15.0f;
                Canvas->ClippedPrint(Canvas->Font, 1.0f, 1.0f, 0, Text);
            }
            if (PlayerOwner->PlayerReplicationInfo->Team->TeamIndex == 1)
                Canvas->DrawColor.A = 255;
            Canvas->DrawColor.A = (BYTE)((1.0f - Level->TimeSeconds + (INT)Level->TimeSeconds)
                                         * Canvas->DrawColor.A);
            Canvas->DrawTile(Tex_ER, Spot.X - Scale * 16.0f, Spot.Y - Scale * 16.0f, Scale * 32.0f,
                             Scale * 32.0f, 160.0f, 96.0f, 32.0f, 32.0f, 1.0f, Canvas->DrawColor);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudMalfunctions(ASHud *Hud, UCanvas *Canvas)
{
    Hud->UnkFunc_10afb090(Canvas);
    Hud[1].UnkFunc_10afb090(Canvas + 1);
}
