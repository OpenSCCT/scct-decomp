// splayer_controller_events.cpp -- how C++ calls the script events of ASPlayerController
//
// Each function copies its arguments into the parameter block of a script function, looks the
// function up by its name and runs it.
#include "splayer_controller.h"

// ASPlayerController::eventbIsDamageVolumeSensitive
UBOOL ASPlayerController::eventbIsDamageVolumeSensitive()
{
    struct FParms {
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_bIsDamageVolumeSensitive, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASPlayerController::eventClientShake
void ASPlayerController::eventClientShake(INT strenght, INT speed, INT FadeOut, UBOOL bTilt,
    UBOOL bShake, UBOOL bRumble)
{
    struct FParms {
        INT strenght;
        INT speed;
        INT FadeOut;
        UBOOL bTilt;
        UBOOL bShake;
        UBOOL bRumble;
    } Parms;
    Parms.strenght = strenght;
    Parms.speed = speed;
    Parms.FadeOut = FadeOut;
    Parms.bTilt = bTilt;
    Parms.bShake = bShake;
    Parms.bRumble = bRumble;
    ProcessEvent(FindFunctionChecked(NAME_ClientShake, 0), &Parms, 0);
}

// ASPlayerController::eventAddMessageOnHud
void ASPlayerController::eventAddMessageOnHud(INT Message)
{
    struct FParms {
        INT Message;
    } Parms;
    Parms.Message = Message;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// ASPlayerController::eventGoInSmoke
void ASPlayerController::eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp,
    FLOAT _fTimeMoveHud, FLOAT _brouillagevue)
{
    struct FParms {
        FLOAT _fTimeCough;
        FLOAT _fTimeStandUp;
        FLOAT _fTimeMoveHud;
        FLOAT _brouillagevue;
    } Parms;
    Parms._fTimeCough = _fTimeCough;
    Parms._fTimeStandUp = _fTimeStandUp;
    Parms._fTimeMoveHud = _fTimeMoveHud;
    Parms._brouillagevue = _brouillagevue;
    ProcessEvent(FindFunctionChecked(NAME_GoInSmoke, 0), &Parms, 0);
}

// ASPlayerController::eventPlayerAreReady
void ASPlayerController::eventPlayerAreReady(ASPlayerController *Other)
{
    struct FParms {
        ASPlayerController *Other;
    } Parms;
    Parms.Other = Other;
    ProcessEvent(FindFunctionChecked(NAME_PlayerAreReady, 0), &Parms, 0);
}

// ASPlayerController::eventtravelFinished
void ASPlayerController::eventtravelFinished(INT key1, INT key2)
{
    struct FParms {
        INT key1;
        INT key2;
    } Parms;
    Parms.key1 = key1;
    Parms.key2 = key2;
    ProcessEvent(FindFunctionChecked(NAME_travelFinished, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyServerMoveWithPCRot
void ASPlayerController::eventScriptMyServerMoveWithPCRot(FLOAT TimeStamp, FVector ClientLoc,
    INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMoveWithPCRot, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyServerMove
void ASPlayerController::eventScriptMyServerMove(FLOAT TimeStamp, FVector InAccel,
    FVector ClientLoc, INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta,
    INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector InAccel;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.InAccel = InAccel;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyShortServerMove
void ASPlayerController::eventScriptMyShortServerMove(FLOAT TimeStamp, FVector ClientLoc,
    INT View, BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel)
{
    struct FParms {
        FLOAT TimeStamp;
        FVector ClientLoc;
        INT View;
        BYTE DiversInfos;
        UBOOL bSendOldMove;
        BYTE OldTimeDelta;
        INT OldAccel;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptUnreliableReplicateBigServerMove
void ASPlayerController::eventScriptUnreliableReplicateBigServerMove(
    FBigServerMoveStruct BSMToResend)
{
    struct FParms {
        FBigServerMoveStruct BSMToResend;
    } Parms;
    Parms.BSMToResend = BSMToResend;
    ProcessEvent(FindFunctionChecked(NAME_ScriptUnreliableReplicateBigServerMove, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyClientAdjustPosition
void ASPlayerController::eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
    FLOAT ClientLocY, FLOAT ClientLocZ, FLOAT ClientVelX, FLOAT ClientVelY, FLOAT ClientVelZ,
    AActor *ClientBase)
{
    struct FParms {
        FLOAT TimeStamp;
        FLOAT ClientLocX;
        FLOAT ClientLocY;
        FLOAT ClientLocZ;
        FLOAT ClientVelX;
        FLOAT ClientVelY;
        FLOAT ClientVelZ;
        AActor *ClientBase;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientVelX = ClientVelX;
    Parms.ClientVelY = ClientVelY;
    Parms.ClientVelZ = ClientVelZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyClientAdjustPosition, 0), &Parms, 0);
}

// ASPlayerController::eventScriptMyShortClientAdjustPosition
void ASPlayerController::eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
    FLOAT ClientLocY, FLOAT ClientLocZ, AActor *ClientBase)
{
    struct FParms {
        FLOAT TimeStamp;
        FLOAT ClientLocX;
        FLOAT ClientLocY;
        FLOAT ClientLocZ;
        AActor *ClientBase;
    } Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortClientAdjustPosition, 0), &Parms, 0);
}

// ASPlayerController::eventReinitPawnBecauseOfDivergences
void ASPlayerController::eventReinitPawnBecauseOfDivergences()
{
    ProcessEvent(FindFunctionChecked(NAME_ReinitPawnBecauseOfDivergences, 0), 0, 0);
}

// ASPlayerController::eventHandOverHand
void ASPlayerController::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

// ASPlayerController::eventFeetLedge
void ASPlayerController::eventFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_FeetLedge, 0), 0, 0);
}

// ASPlayerController::eventTopLadder
void ASPlayerController::eventTopLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_TopLadder, 0), 0, 0);
}

// ASPlayerController::eventTopPipe
void ASPlayerController::eventTopPipe(UBOOL bLeft)
{
    struct FParms {
        UBOOL bLeft;
    } Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

// ASPlayerController::eventNarrowLadder
void ASPlayerController::eventNarrowLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_NarrowLadder, 0), 0, 0);
}

// ASPlayerController::eventPipe
void ASPlayerController::eventPipe(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

// ASPlayerController::eventZipLine
void ASPlayerController::eventZipLine(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}

// ASPlayerController::eventFenceTop
void ASPlayerController::eventFenceTop(FVector locationEnd, FRotator orientationEnd)
{
    struct FParms {
        FVector locationEnd;
        FRotator orientationEnd;
    } Parms;
    Parms.locationEnd = locationEnd;
    Parms.orientationEnd = orientationEnd;
    ProcessEvent(FindFunctionChecked(NAME_FenceTop, 0), &Parms, 0);
}

// ASPlayerController::eventLedge
void ASPlayerController::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

// ASPlayerController::eventWaistLedge
void ASPlayerController::eventWaistLedge(UBOOL bCanGoNoCrouch)
{
    struct FParms {
        UBOOL bCanGoNoCrouch;
    } Parms;
    Parms.bCanGoNoCrouch = bCanGoNoCrouch;
    ProcessEvent(FindFunctionChecked(NAME_WaistLedge, 0), &Parms, 0);
}

// ASPlayerController::eventAutoFeetLedge
void ASPlayerController::eventAutoFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_AutoFeetLedge, 0), 0, 0);
}

// ASPlayerController::eventSendPawnActions
void ASPlayerController::eventSendPawnActions(ASBasePawn *WhichPawn, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnActions, 0), &Parms, 0);
}

// ASPlayerController::eventSendPawnPosition
void ASPlayerController::eventSendPawnPosition(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPosition, 0), &Parms, 0);
}

// ASPlayerController::eventSendPawnPositionAndActions
void ASPlayerController::eventSendPawnPositionAndActions(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPositionAndActions, 0), &Parms, 0);
}

// ASPlayerController::eventReliableSendPawnPositionAndActions
void ASPlayerController::eventReliableSendPawnPositionAndActions(ASBasePawn *WhichPawn,
    FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    struct FParms {
        ASBasePawn *WhichPawn;
        FCompressedPosition CompPosition;
        INT Val0;
        INT Val1;
        FLOAT fRepTimeOfLastActionChange;
        BYTE ZoneConfigForClient;
        AActor *Target;
        AActor *AttackedBy;
        INT iSpecialYaw;
    } Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_ReliableSendPawnPositionAndActions, 0), &Parms, 0);
}

// ASPlayerController::eventChangeLedge
void ASPlayerController::eventChangeLedge(INT iType, FVector P1, FVector P2)
{
    struct FParms {
        INT iType;
        FVector P1;
        FVector P2;
    } Parms;
    Parms.iType = iType;
    Parms.P1 = P1;
    Parms.P2 = P2;
    ProcessEvent(FindFunctionChecked(NAME_ChangeLedge, 0), &Parms, 0);
}

// ASPlayerController::eventMyNotifyLanded
UBOOL ASPlayerController::eventMyNotifyLanded(FVector HitNormal, FLOAT fTimeLeft, AActor *LandedOn)
{
    struct FParms {
        FVector HitNormal;
        FLOAT fTimeLeft;
        AActor *LandedOn;
        UBOOL ReturnValue;
    } Parms;
    Parms.HitNormal = HitNormal;
    Parms.fTimeLeft = fTimeLeft;
    Parms.LandedOn = LandedOn;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the units: this caller stands for those of the program,
// so that the link gives each event its register convention.
INT CallPlayerEvents(UObject *Object, INT Event, INT Int1, INT Int2, INT Int3, UBOOL bFlag1,
    UBOOL bFlag2, UBOOL bFlag3, FLOAT Float1, FLOAT Float2, FLOAT Float3, FLOAT Float4,
    FLOAT Float5, FLOAT Float6, FLOAT Float7, ASPlayerController *SPlayerController1,
    FVector Vector1, FVector Vector2, BYTE Byte1, BYTE Byte2, FBigServerMoveStruct Moves1,
    AActor *Actor1, AActor *Actor2, FRotator Rotator1, ASBasePawn *SBasePawn1,
    FCompressedPosition Position1)
{
    switch (Event) {
    case 0:
        return static_cast<ASPlayerController *>(Object)->eventbIsDamageVolumeSensitive();
    case 1:
        static_cast<ASPlayerController *>(Object)->eventClientShake(Int1, Int2, Int3, bFlag1,
            bFlag2, bFlag3);
        break;
    case 2:
        static_cast<ASPlayerController *>(Object)->eventAddMessageOnHud(Int1);
        break;
    case 3:
        static_cast<ASPlayerController *>(Object)->eventGoInSmoke(Float1, Float2, Float3, Float4);
        break;
    case 4:
        static_cast<ASPlayerController *>(Object)->eventPlayerAreReady(SPlayerController1);
        break;
    case 5:
        static_cast<ASPlayerController *>(Object)->eventtravelFinished(Int1, Int2);
        break;
    case 6:
        static_cast<ASPlayerController *>(Object)->eventScriptMyServerMoveWithPCRot(Float1,
            Vector1, Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 7:
        static_cast<ASPlayerController *>(Object)->eventScriptMyServerMove(Float1, Vector1,
            Vector2, Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 8:
        static_cast<ASPlayerController *>(Object)->eventScriptMyShortServerMove(Float1, Vector1,
            Int1, Byte1, bFlag1, Byte2, Int2);
        break;
    case 9:
        static_cast<ASPlayerController *>(
            Object)->eventScriptUnreliableReplicateBigServerMove(Moves1);
        break;
    case 10:
        static_cast<ASPlayerController *>(Object)->eventScriptMyClientAdjustPosition(Float1,
            Float2, Float3, Float4, Float5, Float6, Float7, Actor1);
        break;
    case 11:
        static_cast<ASPlayerController *>(Object)->eventScriptMyShortClientAdjustPosition(Float1,
            Float2, Float3, Float4, Actor1);
        break;
    case 12:
        static_cast<ASPlayerController *>(Object)->eventReinitPawnBecauseOfDivergences();
        break;
    case 13:
        static_cast<ASPlayerController *>(Object)->eventHandOverHand();
        break;
    case 14:
        static_cast<ASPlayerController *>(Object)->eventFeetLedge();
        break;
    case 15:
        static_cast<ASPlayerController *>(Object)->eventTopLadder();
        break;
    case 16:
        static_cast<ASPlayerController *>(Object)->eventTopPipe(bFlag1);
        break;
    case 17:
        static_cast<ASPlayerController *>(Object)->eventNarrowLadder();
        break;
    case 18:
        static_cast<ASPlayerController *>(Object)->eventPipe(Vector1, Rotator1);
        break;
    case 19:
        static_cast<ASPlayerController *>(Object)->eventZipLine(Vector1, Rotator1);
        break;
    case 20:
        static_cast<ASPlayerController *>(Object)->eventFenceTop(Vector1, Rotator1);
        break;
    case 21:
        static_cast<ASPlayerController *>(Object)->eventLedge();
        break;
    case 22:
        static_cast<ASPlayerController *>(Object)->eventWaistLedge(bFlag1);
        break;
    case 23:
        static_cast<ASPlayerController *>(Object)->eventAutoFeetLedge();
        break;
    case 24:
        static_cast<ASPlayerController *>(Object)->eventSendPawnActions(SBasePawn1, Int1, Int2,
            Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 25:
        static_cast<ASPlayerController *>(Object)->eventSendPawnPosition(SBasePawn1, Position1);
        break;
    case 26:
        static_cast<ASPlayerController *>(Object)->eventSendPawnPositionAndActions(SBasePawn1,
            Position1, Int1, Int2, Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 27:
        static_cast<ASPlayerController *>(
            Object)->eventReliableSendPawnPositionAndActions(SBasePawn1, Position1, Int1, Int2,
            Float1, Byte1, Actor1, Actor2, Int3);
        break;
    case 28:
        static_cast<ASPlayerController *>(Object)->eventChangeLedge(Int1, Vector1, Vector2);
        break;
    case 29:
        return static_cast<ASPlayerController *>(Object)->eventMyNotifyLanded(Vector1, Float1,
            Actor1);
    }
    return 0;
}
