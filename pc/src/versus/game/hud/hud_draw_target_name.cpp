// hud_draw_target_name.cpp -- ASHud::DrawTargetName
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_layout.h"
#include "../../sound/sound_globals.h"

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x30 - 0x28];
    APlayerController *Actor;
};

class UViewport : public UPlayer {
};

// Engine.PlayerReplicationInfo, as far as the name
class APlayerReplicationInfo : public AActor {
public:
    FString StringSpectating;
    FString StringUnknown;
    FString PlayerName;
};

// The sound driver of ubi.com; the slots before GetViewport are not used here.
class UUNIAudioSubsystem : public UAudioSubsystem {
public:
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();
};

// ASHud::DrawTargetName: locks the pawn the laser points at and types its name above it
void ASHud::DrawTargetName(UCanvas *Canvas)
{
    FColor FriendColor(iColorFriend_R, iColorFriend_G, iColorFriend_B, 128);
    if (!MyTrackingVision)
        return;

    ASBasePawn *Target = 0;
    if (P && ((ASPAWNDEFENSE *)P)->TorcheLaser
        && (Target = ((ASPAWNDEFENSE *)P)->TorcheLaser->TargetPawn) != 0) {
        UBOOL bLocked = 0;
        for (INT n = 0; n < MyTrackingVision->LockedObjects.Num(); n++) {
            FLockedObject &Locked = MyTrackingVision->LockedObjects(n);
            if (Locked.Actor && Locked.Actor == Target) {
                Locked.EndTime = Level->TimeSeconds + TimeToStayLock;
                bLocked = 1;
                break;
            }
        }
        if (!bLocked) {
            if (Cast<ASPAWNDEFENSE>(Target)) {
                UAudioSubsystem *Audio = XLevel->Engine->Audio;
                if (Audio)
                    Audio->PlaySound(GVoiceEngine->GetViewport()->Actor->ViewTarget, 1,
                                     Snd_TeamateInSight, Location, 1.0f, 100.0f, 1.0f, 0x10, 0, 0,
                                     -1);
            }
            MyTrackingVision->LockedObjects.Insert(0, 1);
            FLockedObject &Locked = MyTrackingVision->LockedObjects(0);
            Locked.Actor = Target;
            Locked.StartTime = Level->TimeSeconds;
            Locked.EndTime = Level->TimeSeconds + TimeToStayLock;
            Locked.bRemove = 0;
            Locked.ItsMyFriend = 0;
            nbCarName = 0;
        }
        MyTargetName = Target->PlayerReplicationInfo->PlayerName;
    }

    Canvas->RenderMotionTracking(this, MyTrackingVision, Level->TimeSeconds);
    for (INT n = 0; n < MyTrackingVision->LockedObjects.Num(); n++) {
        if (Target) {
            FLockedObject &Locked = MyTrackingVision->LockedObjects(n);
            if (Locked.Actor == Target && Locked.StartTime + TimeToScanName < Level->TimeSeconds) {
                if (Target->SPawnType == P->SPawnType) {
                    Locked.ItsMyFriend = 1;
                    Canvas->DrawColor = FriendColor;
                } else {
                    Canvas->DrawColor.R = Hud_R;
                    Canvas->DrawColor.G = Hud_G;
                    Canvas->DrawColor.B = Hud_B;
                }
                Canvas->DrawColor.A = 255;
                Canvas->CurX = 0.0f;
                Canvas->CurY = 0.0f;
                INT XL, YL;
                Canvas->WrappedPrint(0, XL, YL, Canvas->MedFont, ResolutionRatioX, ResolutionRatioY,
                                     0, (TCHAR *)*MyTargetName);
                Canvas->CurX = (Locked.ScreenPosition2.X + Locked.ScreenPosition1.X) * 0.5f - XL * 0.5;
                Canvas->CurY = Locked.ScreenPosition1.Y - YL;
                if (nbCarName < MyTargetName.Len()) {
                    TCHAR Text[40];
                    nbCarName++;
                    for (INT c = 0; c < nbCarName; c++)
                        Text[c] = MyTargetName(c);
                    Text[nbCarName] = '_';
                    Text[nbCarName + 1] = 0;
                    Canvas->DrawGlyphLine(Canvas->MedFont, ResolutionRatioX, ResolutionRatioY,
                                          (INT)Canvas->CurX, (INT)Canvas->CurY, Text, 1);
                } else {
                    Canvas->DrawGlyphLine(Canvas->MedFont, ResolutionRatioX, ResolutionRatioY,
                                          (INT)Canvas->CurX, (INT)Canvas->CurY, *MyTargetName, 1);
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudDrawTargetName(ASHud *Hud, UCanvas *Canvas)
{
    Hud->DrawTargetName(Canvas);
    Hud[1].DrawTargetName(Canvas + 1);
}
