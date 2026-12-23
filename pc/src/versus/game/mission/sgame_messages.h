// sgame_messages.h -- SGameMessages as the Versus executable builds it
#ifndef VERSUS_GAME_MISSION_SGAME_MESSAGES_H
#define VERSUS_GAME_MISSION_SGAME_MESSAGES_H

#include "../../build.h"
#include "../../engine/engine_classes.h"

// SGameMessages: 0x548 bytes. Its destructor destroys 47 strings, the first at
// 0x314 and the last at 0x53c; what each one holds is not recovered.
class ASGameMessages : public ALocalMessage {
public:
    virtual ~ASGameMessages();

    FString CounterGrabLose;
    FString CounterGrabWin;
    FString ObjectiveTaken;
    FString ObjectiveInterrupted;
    FString AlarmActive;
    FString MatchRestart;
    FString Win;
    FString Lose;
    FString FlagTaken;
    FString FlagRetaken;
    FString FlagDropped;
    FString FlagCaptured;
    FString BombUnderAttack;
    FString BombSecured;
    FString BombNeutralized;
    FString NeutralizeUnderAttack;
    FString NeutralizeTaken;
    FString EnemyLocked;
    FString SpyOff;
    FString SpyLockedByDef;
    FString SpyUnLockedByDef;
    FString Objectives;
    FString Score;
    FString Spies;
    FString Sentries;
    FString DropAttack1;
    FString DropAttack2;
    FString ElbowShock1;
    FString ElbowShock2;
    FString Grabbed1;
    FString Grabbed2;
    FString GrabbedTimeElapsed;
    FString Intruder;
    FString IntruderArea;
    FString HackingSwitch;
    FString GrabbedAssom;
    FString GPOChaffed;
    FString UnlockingAccess;
    FString AccessUnlocked;
    FString DoorTriggered;
    FString SpyTrapActivated;
    FString PresDetectorActivated;
    FString ExtractionAtt;
    FString ExtractionDef;
    FString SabotageNoModem;
    FString TeammateNoLivesLeft;
    FString NoStickyCamAvailable;
};

#endif
