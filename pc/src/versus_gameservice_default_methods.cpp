// versus_gameservice_default_methods.cpp -- UGameServiceSubsystem's virtual functions that do
// nothing or only pass a request on to its client. Only what they use is declared; the whole
// class is in versus_gameservice.h. The slot numbers are those of the vtable at 0x10c00294.
#include "versus_build.h"
#include "unreal_types.h"

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

class FString : public FArray {
public:
    ~FString();
};

// The client of the ubi.com services
class FUbiClient {
public:
    BYTE LoadCDKey();
    BYTE AuthorizeCDKey(BYTE bServer);
    void JoinLobby(INT Lobby);
};

class UGameServiceSubsystem {
public:
    void MatchSetServerName(FString Value);
    void AnswerGameInvite(INT A, INT B, INT C, FString D);
    void VirtualSlot160(INT A, INT B, FString C);
    void VirtualSlot193(FString A, INT B, INT C, INT D);
    void VirtualSlot40(INT Lobby);
    BYTE LoadCdKeyInfo();
    void VirtualSlot196();

    BYTE        unk_0[0x30];
    FUbiClient *Client;         // 0x30
};

// UGameServiceSubsystem::MatchSetServerName. MatchSetServerPassword and DownloadContent, slots 87
// and 170, share this body.
void UGameServiceSubsystem::MatchSetServerName(FString Value)
{
}

// UGameServiceSubsystem::AnswerGameInvite, slot 143
void UGameServiceSubsystem::AnswerGameInvite(INT A, INT B, INT C, FString D)
{
}

// UGameServiceSubsystem, slot 160
void UGameServiceSubsystem::VirtualSlot160(INT A, INT B, FString C)
{
}

// UGameServiceSubsystem, slots 193 and 195
void UGameServiceSubsystem::VirtualSlot193(FString A, INT B, INT C, INT D)
{
}

// UGameServiceSubsystem, slot 40: enters a lobby
void UGameServiceSubsystem::VirtualSlot40(INT Lobby)
{
    Client->JoinLobby(Lobby);
}

// UGameServiceSubsystem::LoadCdKeyInfo, slot 180
BYTE UGameServiceSubsystem::LoadCdKeyInfo()
{
    return Client->LoadCDKey();
}

// UGameServiceSubsystem, slot 196: checks the player's CD key
void UGameServiceSubsystem::VirtualSlot196()
{
    Client->AuthorizeCDKey(0);
}

// Scaffolding for the link, not part of the unit. Retail reaches these methods through the vtable,
// so their addresses are taken here.
typedef void (UGameServiceSubsystem::*FLobbyMethod)(INT);
typedef BYTE (UGameServiceSubsystem::*FKeyMethod)();
typedef void (UGameServiceSubsystem::*FCheckMethod)();

void Driver_DefaultMethods(FLobbyMethod *Lobby, FKeyMethod *Key, FCheckMethod *Check)
{
    *Lobby = &UGameServiceSubsystem::VirtualSlot40;
    *Key = &UGameServiceSubsystem::LoadCdKeyInfo;
    *Check = &UGameServiceSubsystem::VirtualSlot196;
}
