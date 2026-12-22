// versus_motion_tracking_render.cpp -- UCanvas: the motion tracking overlay of the HUD
#include "versus_motion_tracking_render.h"

// Names invented: the colors of the sweep bar, the text and the frame of a target that is not
// marked ItsMyFriend.
extern FColor GMotionLockColor;
extern FColor GMotionTextColor;
extern FColor GMotionFrameColor;

// The values of SBase.SMotionTrackingVision's script constants remanencetime and remanenceecho.
// Declared extern so that the link gives EchoTime a name of its own.
extern const FLOAT EchoTime = 0.05f;
const INT EchoCount = 4;

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// UCanvas::RenderMotionTracking: draws a frame of four corner tiles round every object the motion
// tracker has locked. The frame shrinks from the whole canvas to the object during FocusTime and
// grows back during OutTime, each time followed by four fading echoes. A locked object also gets a
// sweeping bar, its speed and its distance; one marked ItsMyFriend gets the blinking TextHold.
void UCanvas::RenderMotionTracking(AHUD *HUD, AMotionTrackingVision *Vision, FLOAT Time)
{
    FColor Friend(HUD->iColorFriend_R, HUD->iColorFriend_G, HUD->iColorFriend_B, 128);
    bool bFlash = false;
    FLOAT Flash = 1.f;
    FVector Center;
    Center.X = ClipX;
    Center.Y = ClipY;
    Center.Z = 0.f;

    Style = 5;
    if (!Vision || !Vision->PlayerOwner->Pawn)
        return;

    if (HUD->Level->TimeSeconds < HUD->PlayerOwner->unk_5d0 + 0.4) {
        bFlash = true;
        Flash = (HUD->Level->TimeSeconds - HUD->PlayerOwner->unk_5d0) * 5.f - 1.f;
        if (Flash < 0.0)
            Flash = 0.f;
    }

    for (INT i = 0; i < Vision->LockedObjects.Num(); i++) {
        FLockedObject &Object = Vision->LockedObjects(i);
        // guess: the original spelling is unknown; the operand order of the sums below needs a
        // reference to OutTime.
        const FLOAT &FocusTime = Vision->FocusTime;
        const FLOAT &OutTime = Vision->OutTime;
        FLOAT Phase = 0.f;
        FLOAT Width = Object.ScreenPosition2.X - Object.ScreenPosition1.X;
        FLOAT Height = Object.ScreenPosition2.Y - Object.ScreenPosition1.Y;
        FVector Start = Object.ScreenPosition1;
        FVector End = Object.ScreenPosition2;
        FLOAT Scale;

        if (Time < FocusTime + Object.StartTime) {
            Object.ScreenPosition1 = Object.ScreenPosition1 * (Time - Object.StartTime)
                / FocusTime;
            Object.ScreenPosition2 = Object.ScreenPosition2 + (Center - Object.ScreenPosition2)
                * (FocusTime + Object.StartTime - Time) / FocusTime;
            Scale = 4.f - (Time - Object.StartTime) / FocusTime * 3.f;
        } else if (Object.bRemove && Time > Object.EndTime) {
            Object.ScreenPosition1 = Object.ScreenPosition1
                * (OutTime + Object.EndTime - Time) / OutTime;
            Object.ScreenPosition2 = Object.ScreenPosition2 + (Center - Object.ScreenPosition2)
                * (Time - Object.EndTime) / OutTime;
            Scale = 4.f - (OutTime + Object.EndTime - Time) / OutTime * 3.f;
        } else {
            Scale = 1.f;
            FLOAT Cycle = Time - (FocusTime + Object.StartTime);
            Phase = Cycle - (INT)Cycle;
        }

        if (Object.ScreenPosition1.Z < 1.f) {
            bool bBlink = (INT)(Time * 2.f) % 2 != 0;
            if (Object.ItsMyFriend && bBlink) {
                Font = MedFont;
                CurX = 0.f;
                CurY = 0.f;
                INT XL, YL;
                // WrappedPrint cuts lines in place, so it takes writable text.
                WrappedPrint(0, XL, YL, Font, 1.f, 1.f, 0, (TCHAR *)*Vision->TextHold);
                DrawColor = Friend;
                DrawColor.A = 255;
                CurX = (Object.ScreenPosition1.X + Object.ScreenPosition2.X) * 0.5f - XL / 2;
                if (CurX < 0.f)
                    CurX = 0.f;
                CurY = (Object.ScreenPosition1.Y + Object.ScreenPosition2.Y) * 0.5f - YL / 2;
                if (CurY < 0.f)
                    CurY = 0.f;
                ClippedPrint(Font, 1.f, 1.f, 0, *Vision->TextHold);
                DrawTile(Vision->TexLaserSentry, Object.ScreenPosition2.X, Object.ScreenPosition1.Y,
                    -32.f * Scale, 32.f * Scale, 0.f, 0.f, 32.f, 32.f, 1.f, Friend);
                DrawTile(Vision->TexLaserSentry, Object.ScreenPosition1.X, Object.ScreenPosition2.Y,
                    32.f * Scale, -32.f * Scale, 0.f, 0.f, 32.f, 32.f, 1.f, Friend);
            }

            if (Object.Actor && FocusTime + Object.StartTime < Time
                && (!Object.bRemove || Time < Object.EndTime)) {
                if (Object.ItsMyFriend)
                    DrawColor = Friend;
                else
                    DrawColor = GMotionLockColor;
                DrawColor.A = (BYTE)(INT)(51.f - Phase * 50.f);
                FLOAT SweepWidth = Width - 8.f;
                FLOAT HalfHeight = Height * 0.5f;
                FLOAT Sweep = (HalfHeight - 8.f) * Phase;
                DrawTile(Vision->balayage, Object.ScreenPosition1.X + 4.f,
                    Object.ScreenPosition1.Y + HalfHeight - Sweep, SweepWidth, 16.f,
                    0.f, 0.f, 15.f, 15.f, 1.f, DrawColor);
                DrawTile(Vision->balayage, Object.ScreenPosition1.X + 4.f,
                    Object.ScreenPosition1.Y + HalfHeight - Sweep, SweepWidth, -16.f,
                    0.f, 0.f, 15.f, 15.f, 1.f, DrawColor);

                Font = TinyFont;
                if (Object.ItsMyFriend)
                    DrawColor = Friend;
                else
                    DrawColor = GMotionTextColor;
                CurX = Object.ScreenPosition1.X;
                CurY = Object.ScreenPosition2.Y;
                ClippedPrint(Font, 1.f, 1.f, 0,
                    *FString::Printf(L"%.2f %s/s",
                        Object.Actor->Velocity.Size() * HUD->fDistanceUnit,
                        *HUD->StrDistanceUnit));
                CurX = Object.ScreenPosition1.X;
                CurY = Object.ScreenPosition2.Y + 10.f;
                ClippedPrint(Font, 1.f, 1.f, 0,
                    *FString::Printf(L"%.2f %s",
                        (Vision->PlayerOwner->Pawn->Location - Object.Actor->Location).Size()
                            * HUD->fDistanceUnit,
                        *HUD->StrDistanceUnit));
            }

            if (Object.ItsMyFriend) {
                DrawColor = Friend;
            } else if (bFlash) {
                DrawColor = GMotionFrameColor;
                DrawColor.R = (BYTE)(INT)((1.0 - Flash) * 128.0 + DrawColor.R * Flash);
                DrawColor.G = (BYTE)(INT)((1.0 - Flash) * 128.0 + DrawColor.G * Flash);
                DrawColor.B = (BYTE)(INT)((1.0 - Flash) * 128.0 + DrawColor.B * Flash);
            } else {
                DrawColor = GMotionFrameColor;
            }

            if (FocusTime + Object.StartTime > Time)
                DrawColor.A = 64;
            else if (Object.bRemove && Time > Object.EndTime)
                DrawColor.A = (BYTE)(INT)(Max(0.f, (OutTime + Object.EndTime - Time)
                    / OutTime * 63.f) + 1.f);
            else
                DrawColor.A = 128;

            DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition1.Y,
                32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
            DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition1.Y,
                -32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
            DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition2.Y,
                32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
            DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition2.Y,
                -32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);

            if (EchoTime * EchoCount + FocusTime + Object.StartTime > Time) {
                for (INT j = 1; j < EchoCount + 1; j++) {
                    Object.ScreenPosition1 = Start * (Time - j * EchoTime - Object.StartTime)
                        / FocusTime;
                    Object.ScreenPosition2 = End + (Center - End)
                        * (FocusTime + Object.StartTime - Time + j * EchoTime)
                        / FocusTime;
                    Scale = 4.f - (Time - j * EchoTime - Object.StartTime) / FocusTime * 3.f;
                    if (Object.ItsMyFriend)
                        DrawColor = Friend;
                    else
                        DrawColor = GMotionFrameColor;
                    DrawColor.A = (BYTE)(INT)(128.f / j + 1.f);
                    if (Start.X > Object.ScreenPosition1.X) {
                        DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition1.Y,
                            32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition1.Y,
                            -32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition2.Y,
                            32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition2.Y,
                            -32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                    }
                }
            } else if (Object.bRemove && Time > Object.EndTime) {
                for (INT j = 1; j < EchoCount + 1; j++) {
                    FLOAT Past = Time - j * EchoTime;
                    Object.ScreenPosition1 = Start * (OutTime + Object.EndTime - Past)
                        / OutTime;
                    Object.ScreenPosition2 = End + (Center - End) * (Past - Object.EndTime)
                        / OutTime;
                    Scale = 4.f - (OutTime + Object.EndTime - Time) / OutTime * 3.f;
                    if (Object.ItsMyFriend)
                        DrawColor = Friend;
                    else
                        DrawColor = GMotionFrameColor;
                    DrawColor.A = (BYTE)(INT)(Max(0.f, (OutTime + Object.EndTime - Time)
                        / OutTime * (128.f / j)) + 1.f);
                    if (Start.X > Object.ScreenPosition1.X) {
                        DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition1.Y,
                            32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition1.Y,
                            -32.f * Scale, 32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition1.X, Object.ScreenPosition2.Y,
                            32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                        DrawTile(Vision->cadre, Object.ScreenPosition2.X, Object.ScreenPosition2.Y,
                            -32.f * Scale, -32.f * Scale, 0.f, 0.f, 31.f, 31.f, 1.f, DrawColor);
                    }
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_MotionTracking(UCanvas *Canvas, AHUD *HUD, AMotionTrackingVision *Vision)
{
    Canvas->RenderMotionTracking(HUD, Vision, HUD->Level->TimeSeconds);
    Canvas[1].RenderMotionTracking(HUD + 1, Vision + 1, 2.f);
}
