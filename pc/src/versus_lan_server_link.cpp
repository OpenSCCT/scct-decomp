// versus_lan_server_link.cpp -- the script class SBase.SLANServerLink: how a server answers the
// clients that look for one on the local network
#include "versus_lan_links.h"

struct SLANServerLink_StringReturn_Parms {      // of the events that return a string
    FString ReturnValue;
};

// ASLANServerLink::execReceivedBinary: a client asks for the servers.
void ASLANServerLink::execReceivedBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, Addr);
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B, 255);
    P_FINISH;

    DOUBLE StartTime = appSeconds() - currentFrameTime * 0.5f;
    FLanPing *Ping = (FLanPing *)B;
    if (Ping->NonceSize == NONCE_BYTES
            && appStrncmp(Ping->Tag, L"SCLIPING", appStrlen(L"SCLIPING")) == 0) {
        FLanServerInfo Info;
        Addr.Addr = BroadcastAddr;
        appStrcpy(Info.Tag, L"SSRVINFO");
        appMemcpy(Info.Nonce, Ping->Nonce, NONCE_BYTES);
        Info.PingSendTime = Ping->SendTime;
        Info.NonceSize = NONCE_BYTES;
        eventrefreshInfos();
        appStrcpy(Info.LevelName, *eventgetLevelName());
        appStrcpy(Info.LevelPublicName, *eventgetLevelPublicName());
        Info.bMatchHasBegun = eventgetMatchHasBegun();
        Info.bGamesInARowPlaying = bGamesInARowPlaying;
        Info.MaxPlayers = eventgetMaxPlayers();
        Info.NbPlayers = eventgetNbPlayers();
        Info.PBEnabled = eventgetPBServerSetting();
        Info.TimeLimit = eventgetTimeLimit();
        Info.Platform = GetPlatform();
        appStrcpy(Info.PlayerName, *eventgetPlayerName());
        Info.EngineVersion = LAN_ENGINE_VERSION;
        Info.ProcessTime = appSeconds() - StartTime;
        Info.GamePort = eventGetServerPort();
        sendData(&Info, sizeof(Info), Addr.Addr, Addr.Port);
    }
}

// ASLANServerLink::execStopServer: tells the clients that the server is gone.
void ASLANServerLink::execStopServer(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(unregisterSecureKey);
    P_FINISH;

    FLanServerInfo Info;
    Info.NonceSize = NONCE_BYTES;
    appStrcpy(Info.Tag, L"SSRVSTOP");
    memset(Info.Nonce, 0, NONCE_BYTES);
    sendData(&Info, sizeof(Info), BroadcastAddr, LAN_PORT);
}

// ASLANServerLink::eventgetPlayerName
FString ASLANServerLink::eventgetPlayerName()
{
    SLANServerLink_StringReturn_Parms Parms;
    ProcessEvent(FindFunctionChecked(NAME_getPlayerName), &Parms, 0);
    return Parms.ReturnValue;
}

// ASLANServerLink::eventgetLevelPublicName
FString ASLANServerLink::eventgetLevelPublicName()
{
    SLANServerLink_StringReturn_Parms Parms;
    ProcessEvent(FindFunctionChecked(NAME_getLevelPublicName), &Parms, 0);
    return Parms.ReturnValue;
}

// ASLANServerLink::eventgetLevelName
FString ASLANServerLink::eventgetLevelName()
{
    SLANServerLink_StringReturn_Parms Parms;
    ProcessEvent(FindFunctionChecked(NAME_getLevelName), &Parms, 0);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LanServer(Native *Natives)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASLANServerLink::execReceivedBinary;
    Natives[1] = (Native)&ASLANServerLink::execStopServer;
}
