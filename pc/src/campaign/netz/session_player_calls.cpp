// session_player_calls.cpp -- goes through the stations and the players of the co-op session
#define QUAZAL_OBJDUP_FOLDER L"..\\..\\Quazal\\include\\ObjDup/"
#include "../core/compiled_out_check.h"
#include "../lib/quazal/join_session_operation.h"
#include "../lib/quazal/selection_iterators.h"
#include "binding_array_definition.h"
#include "chat_message_queue_definition.h"
#include "player_information_definition.h"
#include "session_views.h"

typedef Quazal::SelectionIteratorOf<Quazal::PlayerInformation, Quazal::PlayerInformationClass>
    PlayerIterator;
typedef Quazal::SelectionIteratorOf<Quazal::ChatMessageQueueData, Quazal::ChatMessageQueueClass>
    ChatIterator;
typedef Quazal::SelectionIteratorOf<Quazal::BindingArrayData, Quazal::BindingArrayClass>
    BindingIterator;

extern Quazal::ChatMessageQueueData *GChatMessages; // 0x111f55d4
extern Quazal::BindingArrayData *GBindings;         // 0x111f55d8
INT SendOwnInformation();                           // 0x5b950: invented name

// VIEW: the numbers of a station and of the master of an object, to be joined with Station and
// DuplicatedObject. The names are invented.
class CoopStationView {
public:
    unsigned int GetNumber();                       // 0x47d9c0
    unsigned int GetMasterNumber();                 // 0x484580
    const Quazal::StationIdentification &GetIdentification() const;      // 0x47db10
};
CoopStationView *GetSession();                      // 0x481080: invented name

// VIEW: part of PlayerInformation, to be joined with player_information_definition.h. The name is
// invented.
class CoopPlayerView {
public:
    void GetKey(FPlayerKey *Key);                   // 0x1a0c60
};

// VIEW: a station that wants to join, to be joined with lib/quazal/join_session_operation.h. The
// name is invented.
class CoopJoinView {
public:
    CoopStationView *GetStation();                  // 0x49beb0
};

// OnJoinRequest (0x62ae0): lets a station join when there is room and its password is right. The
// name is invented.
void OnJoinRequest(Quazal::JoinSessionOperation *Operation)
{
    INT Count = 0;
    Quazal::StationIterator Station;
    Station.Start();
    while (!Station.IsAtEnd()) {
        if (Station.GetObject()->GetProcessType() != 4)
            Count++;
        Station.Advance(false);
    }
    FMatchSettings Settings;
    GetMatchSettings(&Settings);
    if (Count < Settings.MaxPlayers) {
        if (appStrlen(Settings.Password)) {
            check(Operation);
            CoopStationView *Joining = ((CoopJoinView *)Operation)->GetStation();
            FString Given(Joining->GetIdentification().m_token.GetText());
            FString Wanted(Settings.Password);
            if (appStrcmp(*Given, *Wanted) == 0) {
                if (Settings.NumPlayers < 0)
                    Settings.NumPlayers = 0;
                SetMatchSettings(&Settings);
                Operation->Approve();
            } else {
                Operation->Deny();
            }
            return;
        }
        Operation->Approve();
        return;
    }
    Operation->Deny();
}

// KickPlayer (0x62cc0): sends the player with this number away. Only the host can. The name is
// invented.
void KickPlayer(BYTE Number)
{
    if (IsInAnyState() && IsInFirstState()) {
        PlayerIterator Player;
        for (Player.Start(); !Player.IsAtEnd(); Player.Advance(false)) {
            Quazal::PlayerInformation *Information = Player.GetObject();
            if (Information->m_repData.m_uc71 == Number) {
                Quazal::RMCContext Call(Information->GetMaster(), true);
                Call.SetFlag(4);
                Information->CallKick(&Call);
                break;
            }
        }
    }
}

// KickPlayer (0x62e20): sends the player with this key away. The name is invented.
UBOOL KickPlayer(const FPlayerKey *Key)
{
    if (IsInAnyState() && !IsInFirstState()) {
        PlayerIterator Player;
        Player.Start();
        while (!Player.IsAtEnd()) {
            Player.GetObject()->Refresh();
            BYTE Given[20];
            ((CoopPlayerView *)Player.GetObject())->GetKey((FPlayerKey *)Given);
            if (appMemcmp(Key, Given, 20) == 0) {
                Quazal::RMCContext Call(Player.GetObject()->GetMaster(), true);
                Call.SetFlag(4);
                Player.GetObject()->CallKick(&Call);
                return 1;
            }
            Player.Advance(false);
        }
    }
    return 0;
}

// UpdateLossRate (0x63030): stores how many packets to the host are lost. The name is invented.
UBOOL UpdateLossRate(UBOOL bSend)
{
    if (!GUnk_111f55a8)
        return 0;
    INT Rate = -1;
    if (IsInFirstState()) {
        Rate = 0;
    } else {
        Quazal::StationIterator Station;
        Station.Start();
        while (!Station.IsAtEnd() && Rate == -1) {
            CoopStationView *View = (CoopStationView *)Station.GetObject();
            if (View->GetNumber() == GetSession()->GetMasterNumber())
                Rate = Station.GetObject()->GetLossRate();
        }
    }
    if (GUnk_111f55a8)
        ((Quazal::PlayerInformation *)GUnk_111f55a8)->m_repData.m_i74 = Rate;
    if (bSend)
        return SendOwnInformation();
    return 1;
}

// GetPlayerCount (0x634c0): how many players the session has, or how many it takes. The name is
// invented.
INT GetPlayerCount(UBOOL bMaximum)
{
    if (IsInAnyState()) {
        if (bMaximum) {
            FMatchSettings Settings;
            GetMatchSettings(&Settings);
            return Settings.NumPlayers;
        }
        PlayerIterator Player;
        return Player.Count();
    }
    return 1;
}

// HasChatMessage (0x635c0): whether the other station has sent a message. The name is invented.
bool HasChatMessage()
{
    if (IsInAnyState()) {
        ChatIterator Chat;
        for (Chat.Start(); !Chat.IsAtEnd(); Chat.Advance(false)) {
            Quazal::ChatMessageQueueData *Messages = Chat.GetObject();
            if (GChatMessages != Messages)
                return ((INT *)Messages)[0x1a] != 0;
        }
    }
    return false;
}

// GetOtherBindings (0x636d0): copies the keys of the other player. The name is invented.
bool GetOtherBindings(FString *Names)
{
    BindingIterator Bindings;
    Bindings.Start();
    while (!Bindings.IsAtEnd()) {
        Quazal::BindingArrayData *Other = Bindings.GetObject();
        if (GBindings != Other) {
            for (INT i = 0; i < 0xff; i++) {
                check(Names);
                check(Names);
                Names[i] = FString(Other->m_repData.m_names[i].GetText());
            }
            return true;
        }
        Bindings.Advance(false);
    }
    return false;
}

// GetOtherBinding (0x637d0): copies one key of the other player. The name is invented.
bool GetOtherBinding(INT Key, FString &Name)
{
    BindingIterator Bindings;
    for (Bindings.Start(); !Bindings.IsAtEnd(); Bindings.Advance(false)) {
        Quazal::BindingArrayData *Other = Bindings.GetObject();
        if (GBindings != Other) {
            Name = FString(Other->m_repData.m_names[Key].GetText());
            return true;
        }
    }
    return false;
}

// SendObject -- tells the other station what the object holds, or asks for it. The name is
// invented.
static __forceinline INT SendObject(Quazal::DuplicatedObject *Object)
{
    if (!Object)
        return 0;
    if (Object->IsADuplicationMaster())
        return Object->Update();
    return Object->Refresh();
}

// RefreshOtherBindings (0x638f0): asks for the keys of the other player. The name is invented.
INT RefreshOtherBindings()
{
    BindingIterator Bindings;
    for (Bindings.Start(); !Bindings.IsAtEnd(); Bindings.Advance(false)) {
        Quazal::BindingArrayData *Other = Bindings.GetObject();
        if (GBindings != Other)
            return SendObject(Other);
    }
    return 0;
}

// IsPlayerReady (0x639e0): whether this player or the other one can go on. The name is invented.
UBOOL IsPlayerReady(UBOOL bOther)
{
    if (IsInAnyState()) {
        PlayerIterator Player;
        Player.Start();
        while (!Player.IsAtEnd()) {
            Player.GetObject()->Refresh();
            Quazal::PlayerInformation *Information = Player.GetObject();
            if (bOther) {
                if (Information != GUnk_111f55a8) {
                    if (Information->m_repData.m_b4b)
                        return 1;
                    return 0;
                }
            } else if (Information == GUnk_111f55a8) {
                if (Information->m_repData.m_b4b)
                    return 1;
                return 0;
            }
            Player.Advance(false);
        }
    }
    return 0;
}
