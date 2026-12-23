// versus_spy_hud_heartbeat.cpp -- the spy HUD's heartbeat sensor display
#include "versus_core_math.h"
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_player_hud_classes.h"
#include "versus_hud_actor_types.h"

// SpyHud::UpdateHeartbeatSensor
void SpyHud::UpdateHeartbeatSensor()
{
    HeartDetected = 0;
    INT Frame = 0;
    ASBasePawn *Spy = static_cast<ASBasePawn *>(Pawn);
    if (!Spy)
        return;
    ASGadget *Gadget = Spy->SelectedGadget;
    if (!Gadget)
        return;
    if (Gadget->IsA(&ASGadHeartBeatSensor_PrivateStaticClass) &&
        static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team)->iNBGadgets) {
        ASGadHeartBeatSensor *Sensor = static_cast<ASGadHeartBeatSensor *>(Gadget);
        if (Spy->WeaponLoaded) {
            if (Sensor->StateOfDetect == 1) {
                HeartDetected = 1;
                if (Heart[0]->Visible)
                    Heart[0]->SetVisible(0, 1);
                if (!Heart[1]->Visible) {
                    Heart[1]->SetVisible(1, 1);
                    Heart[1]->SetFrame(Heart[0]->GetFrame(), 1);
                    Heart[1]->SetPlaying(1);
                }
                Frame = Heart[1]->GetFrame();
                if (LastHeartSound + 1.5 < Controller->XLevel->TimeSeconds) {
                    PlaySound(static_cast<ASGadHeartBeatSensor *>(
                        static_cast<ASBasePawn *>(Pawn)->SelectedGadget)->Snd_DetectedPawn);
                    LastHeartSound = Controller->XLevel->TimeSeconds;
                }
            } else if (Sensor->StateOfDetect == 2) {
                if (Heart[1]->Visible)
                    Heart[1]->SetVisible(0, 1);
                if (!Heart[0]->Visible || !Heart[0]->Playing) {
                    Heart[0]->SetVisible(1, 1);
                    Heart[0]->SetFrame(Heart[1]->GetFrame(), 1);
                    Heart[0]->SetPlaying(1);
                }
                Frame = Heart[0]->GetFrame();
            } else {
                if (Heart[1]->Visible)
                    Heart[1]->SetVisible(0, 1);
                if (!Heart[0]->Visible)
                    Heart[0]->SetVisible(1, 1);
                Heart[0]->SetFrame(0, 1);
                Heart[0]->SetPlaying(0);
                Heart[1]->SetFrame(0, 1);
                Heart[1]->SetPlaying(0);
            }
            if (Frame < LastHeartFrame) {
                ASGadHeartBeatSensor *Selected = static_cast<ASGadHeartBeatSensor *>(
                    static_cast<ASBasePawn *>(Pawn)->SelectedGadget);
                if (Selected->StateOfDetect)
                    PlaySound(Selected->Snd_Check);
            }
            LastHeartFrame = Frame;
        } else {
            if (Sensor->XLevel->Engine->Audio)
                Sensor->XLevel->Engine->Audio->StopSound(Controller, Sensor->Snd_DetectedPawn);
            if (Heart[1]->Visible)
                Heart[1]->SetVisible(0, 1);
            if (!Heart[0]->Visible || Heart[0]->Playing) {
                Heart[0]->SetVisible(1, 1);
                Heart[0]->SetFrame(0, 1);
                Heart[0]->SetPlaying(0);
            }
        }
    } else {
        if (Heart[0]->Visible) {
            Heart[0]->SetVisible(0, 1);
            Heart[0]->SetPlaying(0);
        }
        if (Heart[1]->Visible)
            Heart[1]->SetVisible(0, 1);
    }
}
