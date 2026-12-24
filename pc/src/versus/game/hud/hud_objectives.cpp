// hud_objectives.cpp -- the objectives a player sees through the
// binoculars: marked where they are, described when aimed at, pointed to when out of view

#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "hud_kind_of.h"
#include "../../object/stock_class_objects.h"
#include "hud_layout.h"

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(atan2, sqrt)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

template<class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

enum { STY_Alpha = 5 };
enum { GM_Multi = 5 };

// Units of FRotator in a radian.
#define ROTATOR_PER_RADIAN (65535.0f / (2.0f * 3.1415926535897932f))

// The class object of SBase.SObjective: the shared layout declares none in ASObjective.

// The objective the player aims at in this frame. Name invented.
AActor *AimedObjective;

// The object of an entry of the HUD's list, and the same as one of the two classes it can be of.
// Names invented.
#define LISTED(i) ObjectivesAndTriggersList(i).objactor
#define TRIGGER(i) ((ASObjectiveTrigger *)LISTED(i))
#define OBJECT(i) ((ASBasicGamePlayObject *)LISTED(i))

// ASHud::execDrawObjectivesBinocularsAtt: marks each objective that is in view, prints what the
// player aims at and points an arrow to what is out of view
void ASHud::execDrawObjectivesBinocularsAtt(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_GET_FLOAT(TargetX);
    P_GET_FLOAT(TargetY);
    P_FINISH;

    if (!Canvas || !P)
        return;
    Canvas->Style = STY_Alpha;
    Canvas->Font = Canvas->TinyFont;

    UViewport *Viewport = (UViewport *)PlayerOwner->Player;
    APlayerController *Actor = Viewport->Actor;
    AActor *ViewActor = 0;
    Actor->PlayerCalcView(ViewActor, Actor->Location, Actor->Rotation, 1);
    FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Actor, ViewActor,
                              Actor->FovAngle);
    FLOAT BorderX = Tex_BinocularA_Arrow->USize * 0.5f + 52.0f;
    FCanvasUtil *CanvasUtil = (FCanvasUtil *)Canvas->pCanvasUtil;
    FLOAT BorderY = Tex_BinocularA_Arrow->VSize * 0.5f + 51.0f;
    AimedObjective = 0;
    INT Arrow = 0;

    for (INT i = 0; i < ObjectivesAndTriggersList.Num(); i++) {
        if (LISTED(i)->IsKindOfClass(&ASObjective_PrivateStaticClass))
            continue;
        INT Progress = -1;
        FColor Color(128, 128, 128);
        if (LISTED(i)->IsKindOfClass(ASObjectiveTrigger::StaticClass())) {
            if (!TRIGGER(i)->bActive && !TRIGGER(i)->bLocked
                && (!TRIGGER(i)->IsKindOfClass(ASFlagDropZone::StaticClass())
                    || PlayerOwner->GameReplicationInfo->GameMode != GM_Multi))
                continue;
            Progress = Clamp((FLOAT)TRIGGER(i)->GetProgress(), 0.0f, 99.0f);
            if (TRIGGER(i)->bTriggering) {
                Color.R = 96;
                Color.G = 0;
                Color.B = 0;
            } else if (TRIGGER(i)->bLocked) {
                Color.R = 96;
                Color.G = 96;
                Color.B = 0;
            } else {
                Color.R = 100;
                Color.G = 123;
                Color.B = 92;
            }
        }

        FVector Delta = LISTED(i)->Location - P->Location;
        FLOAT Dist = appSqrt(Delta.SizeSquared());
        FVector Screen = CanvasUtil->CanvasToScreen.TransformFVector(
            SceneNode.Project(LISTED(i)->Location));
        if (Screen.X < BorderX || Canvas->ClipX - BorderX < Screen.X || Screen.Y < BorderY
            || Canvas->ClipY - BorderY < Screen.Y || Screen.Z >= 1.0f) {
            if (Screen.Z >= 1.0f) {
                if (Canvas->ClipX * 0.5f > Screen.X)
                    Screen.X = Canvas->ClipX - BorderX;
                else
                    Screen.X = BorderX;
                if (Canvas->ClipY * 0.5f > Screen.Y)
                    Screen.Y = Canvas->ClipY - BorderY;
                else
                    Screen.Y = BorderY;
            } else {
                if (Screen.X < BorderX)
                    Screen.X = BorderX;
                else if (Screen.X > Canvas->ClipX - BorderX - 16.0f)
                    Screen.X = Canvas->ClipX - BorderX;
                if (Screen.Y < BorderY)
                    Screen.Y = BorderY;
                else if (Screen.Y > Canvas->ClipY - BorderY - 16.0f)
                    Screen.Y = Canvas->ClipY - BorderY;
            }
            TexRotObj(Arrow)->Rotation.Yaw
                = 16384
                - (INT)(appAtan2(Screen.Y - Canvas->ClipY * 0.5f, Screen.X - Canvas->ClipX * 0.5f)
                        * ROTATOR_PER_RADIAN);
            FLOAT Height = Tex_BinocularA_Arrow->VSize;
            FLOAT Width = Tex_BinocularA_Arrow->USize;
            Canvas->DrawTile(TexRotObj(Arrow), Screen.X - Width * 0.5f, Screen.Y - Height * 0.5f,
                             Width, Height, 0, 0, Width, Height, 1.0f, Canvas->DrawColor);
            Arrow++;
        } else {
            FVector Corner;
            Corner.X = Screen.X - 40.0f;
            Corner.Y = Screen.Y - 40.0f;
            Canvas->CurX = 0;
            Canvas->CurY = 0;
            if (!AimedObjective
                && LISTED(i)->IsKindOfClass(ASObjectiveTrigger::StaticClass())
                && Corner.X < TargetX && Screen.X > TargetX
                && Corner.Y < TargetY && Screen.Y > TargetY) {
                AimedObjective = LISTED(i);
                Screen.Y = Corner.Y + 8.0f;
                Corner.X = Screen.X - 70.0f;
                Canvas->DrawTile(Tex_BinocularA_All, Corner.X - 3.0f, Corner.Y - 3.0f, 300, 60,
                                 0, 64, 128, 64, 1.0f, Canvas->DrawColor);
                Canvas->CurX = Corner.X;
                Canvas->CurY = Corner.Y;
                Canvas->ClippedPrint(Canvas->Font, 1, 1, 0,
                                     LISTED(i)->IsKindOfClass(ASFlagDropZone::StaticClass())
                                         ? *DropZone : *TRIGGER(i)->TriggerName);
                Screen.Y += 12.0f;
                FLOAT LineX = Corner.X + 1.0f;
                Canvas->CurX = LineX;
                Canvas->CurY = Screen.Y;
                if (Progress < 0
                    || LISTED(i)->IsKindOfClass(ASFlagDropZone::StaticClass())
                    || LISTED(i)->IsKindOfClass(ASFlag::StaticClass()))
                    Canvas->ClippedPrint(Canvas->Font, 1, 1, 0,
                                         *FString::Printf(L"%.0f %s", Dist * fDistanceUnit,
                                                          *StrDistanceUnit));
                else
                    Canvas->ClippedPrint(Canvas->Font, 1, 1, 0,
                                         *FString::Printf(L"%.0f %s / %i %%",
                                                          Dist * fDistanceUnit, *StrDistanceUnit,
                                                          Progress));
                Screen.Y += 15.0f;
                Canvas->CurX = LineX;
                Canvas->CurY = Screen.Y;
                Canvas->DrawTextJustified(10, Canvas->CurX, Canvas->CurY, Canvas->CurX + 300.0f,
                                          Canvas->CurY + 20.0f,
                                          AimedObjective == LockedObjective
                                              ? *BinocularAttLocked : *BinocularsAttLock);
                continue;
            }
            if (!LISTED(i)->IsKindOfClass(ASObjectiveTrigger::StaticClass())
                && !OBJECT(i)->bSecondaryObjective)
                continue;
            Canvas->DrawColor.R = Color.R;
            Canvas->DrawColor.G = Color.G;
            Canvas->DrawColor.B = Color.B;
            Canvas->DrawTile(Tex_ER, Screen.X - 15.0f, Screen.Y - 15.0f, 30, 30,
                             ObjectivesAndTriggersList(i).iconx + 1,
                             ObjectivesAndTriggersList(i).icony + 1, 30, 30, 1.0f,
                             Canvas->DrawColor);
            Canvas->DrawColor.R = 128;
            Canvas->DrawColor.G = 128;
            Canvas->DrawColor.B = 128;
            DOUBLE Seconds = GetLevel()->TimeSeconds;
            if (Seconds - (INT)Seconds > 0.5) {
                Canvas->DrawTile(Tex_ER, Screen.X + 6.0f, Screen.Y - 13.0f, 7, 7, 121, 96, 7, 7,
                                 1.0f, Canvas->DrawColor);
                Canvas->DrawTile(Tex_ER, Screen.X - 13.0f, Screen.Y + 6.0f, 7, 7, 96, 121, 7, 7,
                                 1.0f, Canvas->DrawColor);
            } else {
                Canvas->DrawTile(Tex_ER, Screen.X + 13.0f, Screen.Y - 20.0f, 7, 7, 121, 96, 7, 7,
                                 1.0f, Canvas->DrawColor);
                Canvas->DrawTile(Tex_ER, Screen.X - 20.0f, Screen.Y + 13.0f, 7, 7, 96, 121, 7, 7,
                                 1.0f, Canvas->DrawColor);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudBinocularObjectives(Native *Natives)
{
    Natives[0] = (Native)&ASHud::execDrawObjectivesBinocularsAtt;
}

// The link reads the functions below as context. Other sources record them.

INT GetVarArgs(TCHAR *Dest, INT Count, const TCHAR *Format, void *Arguments);
void DrawJustifiedText(UCanvas *Canvas, BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
                       const TCHAR *Text);

// UCanvas::DrawTextJustified
// FAKEMATCH: the original is UCanvas::DrawTextJustified, 0x102e40; this keeps only its use of the
// arguments
__declspec(noinline) void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1,
                                                             FLOAT X2, FLOAT Y2,
                                                             const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    GetVarArgs(Text, 4096, Format, &Format + 1);
    CurX = 0;
    CurY = 0;
    DrawJustifiedText(this, Justification, X1, Y1, X2, Y2, Text);
}

// Scaffolding for the link, not part of the unit.
void Driver_HudJustifiedText(UCanvas *Canvas, const TCHAR *Text)
{
    Canvas[0].DrawTextJustified(0, 1.0f, 2.0f, 3.0f, 4.0f, Text);
    Canvas[1].DrawTextJustified(1, 2.0f, 3.0f, 4.0f, 5.0f, Text + 1);
}
