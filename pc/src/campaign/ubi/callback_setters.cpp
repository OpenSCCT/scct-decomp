// callback_setters.cpp -- the callback functions of the game, one by one
//
// The game gives the online library its functions through UbiClients, which hands each one to the
// client in charge; that client keeps it in its table of callbacks. The names of the classes with
// CB come from the type information of the image, all others are invented.

#include "clients.h"

// UbiClients::SetPlayerInfoCallback
bool UbiClients::SetPlayerInfoCallback( clLoginCB::PlayerInfoProc Callback )
{
    Accounts->SetPlayerInfoCallback( Callback );
    return true;
}

// UbiClients::SetJoinWaitModuleCallback
bool UbiClients::SetJoinWaitModuleCallback( clLoginCB::JoinWaitModuleProc Callback )
{
    Accounts->SetJoinWaitModuleCallback( Callback );
    return true;
}

// UbiClients::SetLoginCallback
bool UbiClients::SetLoginCallback( clLoginCB::LoginProc Callback )
{
    Accounts->SetLoginCallback( Callback );
    return true;
}

// UbiClients::SetLoginWaitModuleCallback
bool UbiClients::SetLoginWaitModuleCallback( clLoginCB::LoginWaitModuleProc Callback )
{
    Accounts->SetLoginWaitModuleCallback( Callback );
    return true;
}

// UbiClients::SetSystemPageCallback
bool UbiClients::SetSystemPageCallback( clLoginCB::SystemPageProc Callback )
{
    Accounts->SetSystemPageCallback( Callback );
    return true;
}

// UbiClients::SetRouterLostCallback
bool UbiClients::SetRouterLostCallback( clLoginCB::RouterLostProc Callback )
{
    Accounts->SetRouterLostCallback( Callback );
    return true;
}

// UbiClients::SetNewUserRequestCallback
bool UbiClients::SetNewUserRequestCallback( clLoginCB::NewUserRequestProc Callback )
{
    Accounts->SetNewUserRequestCallback( Callback );
    return true;
}

// UbiClients::SetModifyUserCallback
bool UbiClients::SetModifyUserCallback( clLoginCB::ModifyUserProc Callback )
{
    Accounts->SetModifyUserCallback( Callback );
    return true;
}

// UbiClients::SetMessageOfTheDayCallback
bool UbiClients::SetMessageOfTheDayCallback( clLoginCB::MessageOfTheDayProc Callback )
{
    Accounts->SetMessageOfTheDayCallback( Callback );
    return true;
}

// UbiClients::SetLoginFriendsCallback
bool UbiClients::SetLoginFriendsCallback( clFriendsCB::LoginFriendsProc Callback )
{
    return Friends->SetLoginFriendsCallback( Callback );
}

// UbiClients::SetAddFriendCallback
bool UbiClients::SetAddFriendCallback( clFriendsCB::AddFriendProc Callback )
{
    return Friends->SetAddFriendCallback( Callback );
}

// UbiClients::SetDelFriendCallback
bool UbiClients::SetDelFriendCallback( clFriendsCB::DelFriendProc Callback )
{
    return Friends->SetDelFriendCallback( Callback );
}

// UbiClients::SetAddIgnoreFriendCallback
void UbiClients::SetAddIgnoreFriendCallback( clFriendsCB::AddIgnoreFriendProc Callback )
{
    Friends->SetAddIgnoreFriendCallback( Callback );
}

// UbiClients::SetDelIgnoreFriendCallback
void UbiClients::SetDelIgnoreFriendCallback( clFriendsCB::DelIgnoreFriendProc Callback )
{
    Friends->SetDelIgnoreFriendCallback( Callback );
}

// UbiClients::SetIgnoreListCallback
void UbiClients::SetIgnoreListCallback( clFriendsCB::IgnoreListProc Callback )
{
    Friends->SetIgnoreListCallback( Callback );
}

// UbiClients::SetIgnoreFriendCallback
void UbiClients::SetIgnoreFriendCallback( clFriendsCB::IgnoreFriendProc Callback )
{
    Friends->SetIgnoreFriendCallback( Callback );
}

// UbiClients::SetPagerCallback
bool UbiClients::SetPagerCallback( clFriendsCB::PagerProc Callback )
{
    return Friends->SetPagerCallback( Callback );
}

// UbiClients::SetPagePlayerCallback
bool UbiClients::SetPagePlayerCallback( clFriendsCB::PagePlayerProc Callback )
{
    return Friends->SetPagePlayerCallback( Callback );
}

// UbiClients::SetPeerMsgCallback
bool UbiClients::SetPeerMsgCallback( clFriendsCB::PeerMsgProc Callback )
{
    return Friends->SetPeerMsgCallback( Callback );
}

// UbiClients::SetPeerPlayerCallback
bool UbiClients::SetPeerPlayerCallback( clFriendsCB::PeerPlayerProc Callback )
{
    return Friends->SetPeerPlayerCallback( Callback );
}

// UbiClients::SetStatusChangeCallback
bool UbiClients::SetStatusChangeCallback( clFriendsCB::StatusChangeProc Callback )
{
    return Friends->SetStatusChangeCallback( Callback );
}

// UbiClients::SetChangeFriendCallback
bool UbiClients::SetChangeFriendCallback( clFriendsCB::ChangeFriendProc Callback )
{
    return Friends->SetChangeFriendCallback( Callback );
}

// UbiClients::SetUpdateFriendCallback
bool UbiClients::SetUpdateFriendCallback( clFriendsCB::UpdateFriendProc Callback )
{
    return Friends->SetUpdateFriendCallback( Callback );
}

// UbiClients::SetSearchPlayerCallback
bool UbiClients::SetSearchPlayerCallback( clFriendsCB::SearchPlayerProc Callback )
{
    return Friends->SetSearchPlayerCallback( Callback );
}

// UbiClients::SetMessage98Callback
bool UbiClients::SetMessage98Callback( clFriendsCB::Message98Proc Callback )
{
    return Friends->SetMessage98Callback( Callback );
}

// UbiClients::SetLobbyLoginCallback
bool UbiClients::SetLobbyLoginCallback( clLobbyCB::LobbyLoginProc Callback )
{
    return Lobby->SetLobbyLoginCallback( Callback );
}

// UbiClients::SetServerLeftCallback
bool UbiClients::SetServerLeftCallback( clLobbyCB::ServerLeftProc Callback )
{
    return Lobby->SetServerLeftCallback( Callback );
}

// UbiClients::SetDisconnectedCallback
bool UbiClients::SetDisconnectedCallback( clLobbyCB::DisconnectedProc Callback )
{
    return Lobby->SetDisconnectedCallback( Callback );
}

// UbiClients::SetLobbyAddedCallback
bool UbiClients::SetLobbyAddedCallback( clLobbyCB::LobbyAddedProc Callback )
{
    return Lobby->SetLobbyAddedCallback( Callback );
}

// UbiClients::SetRoomAddedCallback
bool UbiClients::SetRoomAddedCallback( clLobbyCB::RoomAddedProc Callback )
{
    return Lobby->SetRoomAddedCallback( Callback );
}

// UbiClients::SetLobbyInfoCallback
bool UbiClients::SetLobbyInfoCallback( clLobbyCB::LobbyInfoProc Callback )
{
    return Lobby->SetLobbyInfoCallback( Callback );
}

// UbiClients::SetRoomInfoCallback
bool UbiClients::SetRoomInfoCallback( clLobbyCB::RoomInfoProc Callback )
{
    return Lobby->SetRoomInfoCallback( Callback );
}

// UbiClients::SetGetGroupInfoCallback
bool UbiClients::SetGetGroupInfoCallback( clLobbyCB::GetGroupInfoProc Callback )
{
    return Lobby->SetGetGroupInfoCallback( Callback );
}

// UbiClients::SetCreateRoomCallback
bool UbiClients::SetCreateRoomCallback( clLobbyCB::CreateRoomProc Callback )
{
    return Lobby->SetCreateRoomCallback( Callback );
}

// UbiClients::SetJoinLobbyCallback
bool UbiClients::SetJoinLobbyCallback( clLobbyCB::JoinLobbyProc Callback )
{
    return Lobby->SetJoinLobbyCallback( Callback );
}

// UbiClients::SetJoinRoomCallback
bool UbiClients::SetJoinRoomCallback( clLobbyCB::JoinRoomProc Callback )
{
    return Lobby->SetJoinRoomCallback( Callback );
}

// UbiClients::SetPlayerJoinedCallback
bool UbiClients::SetPlayerJoinedCallback( clLobbyCB::PlayerJoinedProc Callback )
{
    return Lobby->SetPlayerJoinedCallback( Callback );
}

// UbiClients::SetPlayerLeftCallback
bool UbiClients::SetPlayerLeftCallback( clLobbyCB::PlayerLeftProc Callback )
{
    return Lobby->SetPlayerLeftCallback( Callback );
}

// UbiClients::SetGroupRemovedCallback
bool UbiClients::SetGroupRemovedCallback( clLobbyCB::GroupRemovedProc Callback )
{
    return Lobby->SetGroupRemovedCallback( Callback );
}

// UbiClients::SetStartMatchCallback
bool UbiClients::SetStartMatchCallback( clLobbyCB::StartMatchProc Callback )
{
    return Lobby->SetStartMatchCallback( Callback );
}

// UbiClients::SetNewMasterCallback
bool UbiClients::SetNewMasterCallback( clLobbyCB::NewMasterProc Callback )
{
    return Lobby->SetNewMasterCallback( Callback );
}

// UbiClients::SetMasterChangedCallback
bool UbiClients::SetMasterChangedCallback( clLobbyCB::MasterChangedProc Callback )
{
    return Lobby->SetMasterChangedCallback( Callback );
}

// UbiClients::SetFinishMatchCallback
bool UbiClients::SetFinishMatchCallback( clLobbyCB::FinishMatchProc Callback )
{
    return Lobby->SetFinishMatchCallback( Callback );
}

// UbiClients::SetKickPlayerCallback
bool UbiClients::SetKickPlayerCallback( clLobbyCB::KickPlayerProc Callback )
{
    return Lobby->SetKickPlayerCallback( Callback );
}

// UbiClients::SetKickedCallback
bool UbiClients::SetKickedCallback( clLobbyCB::KickedProc Callback )
{
    return Lobby->SetKickedCallback( Callback );
}

// UbiClients::SetGetParentGroupIdCallback
bool UbiClients::SetGetParentGroupIdCallback( clLobbyCB::GetParentGroupIdProc Callback )
{
    return Lobby->SetGetParentGroupIdCallback( Callback );
}

// UbiClients::SetMessage2eCallback
bool UbiClients::SetMessage2eCallback( clLobbyCB::Message2eProc Callback )
{
    return Lobby->SetMessage2eCallback( Callback );
}

// UbiClients::SetLeaveGroupCallback
bool UbiClients::SetLeaveGroupCallback( clLobbyCB::LeaveGroupProc Callback )
{
    return Lobby->SetLeaveGroupCallback( Callback );
}

// UbiClients::SetGroupConfigUpdateCallback
bool UbiClients::SetGroupConfigUpdateCallback( clLobbyCB::GroupConfigUpdateProc Callback )
{
    return Lobby->SetGroupConfigUpdateCallback( Callback );
}

// UbiClients::SetMatchStartedCallback
bool UbiClients::SetMatchStartedCallback( clLobbyCB::MatchStartedProc Callback )
{
    return Lobby->SetMatchStartedCallback( Callback );
}

// UbiClients::SetUpdateGroupSettingsCallback
bool UbiClients::SetUpdateGroupSettingsCallback( clLobbyCB::UpdateGroupSettingsProc Callback )
{
    return Lobby->SetUpdateGroupSettingsCallback( Callback );
}

// UbiClients::SetSubmitMatchResultsCallback
bool UbiClients::SetSubmitMatchResultsCallback( clLobbyCB::SubmitMatchResultsProc Callback )
{
    return Lobby->SetSubmitMatchResultsCallback( Callback );
}

// UbiClients::SetUpdatePingCallback
bool UbiClients::SetUpdatePingCallback( clLobbyCB::UpdatePingProc Callback )
{
    return Lobby->SetUpdatePingCallback( Callback );
}

// UbiClients::SetStartGameCallback
bool UbiClients::SetStartGameCallback( clLobbyCB::StartGameProc Callback )
{
    return Lobby->SetStartGameCallback( Callback );
}

// UbiClients::SetGameReadyCallback
bool UbiClients::SetGameReadyCallback( clLobbyCB::GameReadyProc Callback )
{
    return Lobby->SetGameReadyCallback( Callback );
}

// UbiClients::SetGameStartedCallback
bool UbiClients::SetGameStartedCallback( clLobbyCB::GameStartedProc Callback )
{
    return Lobby->SetGameStartedCallback( Callback );
}

// UbiClients::SetMemberListCallback
bool UbiClients::SetMemberListCallback( clLobbyCB::MemberListProc Callback )
{
    return Lobby->SetMemberListCallback( Callback );
}

// UbiClients::SetUpdateGameInfoCallback
bool UbiClients::SetUpdateGameInfoCallback( clLobbyCB::UpdateGameInfoProc Callback )
{
    return Lobby->SetUpdateGameInfoCallback( Callback );
}

// UbiClients::SetBanPlayerCallback
bool UbiClients::SetBanPlayerCallback( clLobbyCB::BanPlayerProc Callback )
{
    return Lobby->SetBanPlayerCallback( Callback );
}

// UbiClients::SetUnbanPlayerCallback
bool UbiClients::SetUnbanPlayerCallback( clLobbyCB::UnbanPlayerProc Callback )
{
    return Lobby->SetUnbanPlayerCallback( Callback );
}

// UbiClients::SetBannedPlayerListCallback
bool UbiClients::SetBannedPlayerListCallback( clLobbyCB::BannedPlayerListProc Callback )
{
    return Lobby->SetBannedPlayerListCallback( Callback );
}

// UbiClients::SetRoomClosedCallback
bool UbiClients::SetRoomClosedCallback( clLobbyCB::RoomClosedProc Callback )
{
    return Lobby->SetRoomClosedCallback( Callback );
}

// UbiClients::SetMatchReadyCallback
bool UbiClients::SetMatchReadyCallback( clLobbyCB::MatchReadyProc Callback )
{
    return Lobby->SetMatchReadyCallback( Callback );
}

// UbiClients::SetWakeUpCallback
bool UbiClients::SetWakeUpCallback( clLobbyCB::WakeUpProc Callback )
{
    return Lobby->SetWakeUpCallback( Callback );
}

// UbiClients::SetChangePlayerInfoCallback
bool UbiClients::SetChangePlayerInfoCallback( clLobbyCB::ChangePlayerInfoProc Callback )
{
    return Lobby->SetChangePlayerInfoCallback( Callback );
}

// UbiClients::SetPlayerInfoChangedCallback
bool UbiClients::SetPlayerInfoChangedCallback( clLobbyCB::PlayerInfoChangedProc Callback )
{
    return Lobby->SetPlayerInfoChangedCallback( Callback );
}

// UbiClients::SetGetPlayerGroupCallback
bool UbiClients::SetGetPlayerGroupCallback( clLobbyCB::GetPlayerGroupProc Callback )
{
    return Lobby->SetGetPlayerGroupCallback( Callback );
}

// UbiClients::SetPlayerStatusChangedCallback
bool UbiClients::SetPlayerStatusChangedCallback( clLobbyCB::PlayerStatusChangedProc Callback )
{
    return Lobby->SetPlayerStatusChangedCallback( Callback );
}

// UbiClients::SetMatchResultsCallback
bool UbiClients::SetMatchResultsCallback( clLobbyCB::MatchResultsProc Callback )
{
    return Lobby->SetMatchResultsCallback( Callback );
}

// UbiClients::SetPersistentReadyCallback
bool UbiClients::SetPersistentReadyCallback( clPersistentCB::ReadyProc Callback )
{
    Services->SetPersistentReadyCallback( Callback );
    return true;
}

// UbiClients::SetPersistentLostCallback
bool UbiClients::SetPersistentLostCallback( clPersistentCB::LostProc Callback )
{
    Services->SetPersistentLostCallback( Callback );
    return true;
}

// UbiClients::SetPersistentStoredCallback
bool UbiClients::SetPersistentStoredCallback( clPersistentCB::StoredProc Callback )
{
    Services->SetPersistentStoredCallback( Callback );
    return true;
}

// UbiClients::SetPersistentReadCallback
bool UbiClients::SetPersistentReadCallback( clPersistentCB::ReadProc Callback )
{
    Services->SetPersistentReadCallback( Callback );
    return true;
}

// UbiClients::SetLadderAnswerCallback
bool UbiClients::SetLadderAnswerCallback( clLadderQueryCB::AnswerProc Callback )
{
    return Services->SetLadderAnswerCallback( Callback );
}

// LobbyClient::SetLobbyLoginCallback
bool LobbyClient::SetLobbyLoginCallback( clLobbyCB::LobbyLoginProc Callback )
{
    Callbacks->SetLobbyLoginCallback( Callback );
    return true;
}

// LobbyClient::SetServerLeftCallback
bool LobbyClient::SetServerLeftCallback( clLobbyCB::ServerLeftProc Callback )
{
    Callbacks->SetServerLeftCallback( Callback );
    return true;
}

// LobbyClient::SetDisconnectedCallback
bool LobbyClient::SetDisconnectedCallback( clLobbyCB::DisconnectedProc Callback )
{
    Callbacks->SetDisconnectedCallback( Callback );
    return true;
}

// LobbyClient::SetLobbyAddedCallback
bool LobbyClient::SetLobbyAddedCallback( clLobbyCB::LobbyAddedProc Callback )
{
    Callbacks->SetLobbyAddedCallback( Callback );
    return true;
}

// LobbyClient::SetRoomAddedCallback
bool LobbyClient::SetRoomAddedCallback( clLobbyCB::RoomAddedProc Callback )
{
    Callbacks->SetRoomAddedCallback( Callback );
    return true;
}

// LobbyClient::SetLobbyInfoCallback
bool LobbyClient::SetLobbyInfoCallback( clLobbyCB::LobbyInfoProc Callback )
{
    Callbacks->SetLobbyInfoCallback( Callback );
    return true;
}

// LobbyClient::SetRoomInfoCallback
bool LobbyClient::SetRoomInfoCallback( clLobbyCB::RoomInfoProc Callback )
{
    Callbacks->SetRoomInfoCallback( Callback );
    return true;
}

// LobbyClient::SetGetGroupInfoCallback
bool LobbyClient::SetGetGroupInfoCallback( clLobbyCB::GetGroupInfoProc Callback )
{
    Callbacks->SetGetGroupInfoCallback( Callback );
    return true;
}

// LobbyClient::SetCreateRoomCallback
bool LobbyClient::SetCreateRoomCallback( clLobbyCB::CreateRoomProc Callback )
{
    Callbacks->SetCreateRoomCallback( Callback );
    return true;
}

// LobbyClient::SetJoinRoomCallback
bool LobbyClient::SetJoinRoomCallback( clLobbyCB::JoinRoomProc Callback )
{
    Callbacks->SetJoinRoomCallback( Callback );
    return true;
}

// LobbyClient::SetJoinLobbyCallback
bool LobbyClient::SetJoinLobbyCallback( clLobbyCB::JoinLobbyProc Callback )
{
    Callbacks->SetJoinLobbyCallback( Callback );
    return true;
}

// LobbyClient::SetPlayerJoinedCallback
bool LobbyClient::SetPlayerJoinedCallback( clLobbyCB::PlayerJoinedProc Callback )
{
    Callbacks->SetPlayerJoinedCallback( Callback );
    return true;
}

// LobbyClient::SetPlayerLeftCallback
bool LobbyClient::SetPlayerLeftCallback( clLobbyCB::PlayerLeftProc Callback )
{
    Callbacks->SetPlayerLeftCallback( Callback );
    return true;
}

// LobbyClient::SetStartMatchCallback
bool LobbyClient::SetStartMatchCallback( clLobbyCB::StartMatchProc Callback )
{
    Callbacks->SetStartMatchCallback( Callback );
    return true;
}

// LobbyClient::SetGroupRemovedCallback
bool LobbyClient::SetGroupRemovedCallback( clLobbyCB::GroupRemovedProc Callback )
{
    Callbacks->SetGroupRemovedCallback( Callback );
    return true;
}

// LobbyClient::SetNewMasterCallback
bool LobbyClient::SetNewMasterCallback( clLobbyCB::NewMasterProc Callback )
{
    Callbacks->SetNewMasterCallback( Callback );
    return true;
}

// LobbyClient::SetMasterChangedCallback
bool LobbyClient::SetMasterChangedCallback( clLobbyCB::MasterChangedProc Callback )
{
    Callbacks->SetMasterChangedCallback( Callback );
    return true;
}

// LobbyClient::SetFinishMatchCallback
bool LobbyClient::SetFinishMatchCallback( clLobbyCB::FinishMatchProc Callback )
{
    Callbacks->SetFinishMatchCallback( Callback );
    return true;
}

// LobbyClient::SetKickPlayerCallback
bool LobbyClient::SetKickPlayerCallback( clLobbyCB::KickPlayerProc Callback )
{
    Callbacks->SetKickPlayerCallback( Callback );
    return true;
}

// LobbyClient::SetKickedCallback
bool LobbyClient::SetKickedCallback( clLobbyCB::KickedProc Callback )
{
    Callbacks->SetKickedCallback( Callback );
    return true;
}

// LobbyClient::SetGetParentGroupIdCallback
bool LobbyClient::SetGetParentGroupIdCallback( clLobbyCB::GetParentGroupIdProc Callback )
{
    Callbacks->SetGetParentGroupIdCallback( Callback );
    return true;
}

// LobbyClient::SetMessage2eCallback
bool LobbyClient::SetMessage2eCallback( clLobbyCB::Message2eProc Callback )
{
    Callbacks->SetMessage2eCallback( Callback );
    return true;
}

// LobbyClient::SetLeaveGroupCallback
bool LobbyClient::SetLeaveGroupCallback( clLobbyCB::LeaveGroupProc Callback )
{
    Callbacks->SetLeaveGroupCallback( Callback );
    return true;
}

// LobbyClient::SetGroupConfigUpdateCallback
bool LobbyClient::SetGroupConfigUpdateCallback( clLobbyCB::GroupConfigUpdateProc Callback )
{
    Callbacks->SetGroupConfigUpdateCallback( Callback );
    return true;
}

// LobbyClient::SetMatchStartedCallback
bool LobbyClient::SetMatchStartedCallback( clLobbyCB::MatchStartedProc Callback )
{
    Callbacks->SetMatchStartedCallback( Callback );
    return true;
}

// LobbyClient::SetUpdateGroupSettingsCallback
bool LobbyClient::SetUpdateGroupSettingsCallback( clLobbyCB::UpdateGroupSettingsProc Callback )
{
    Callbacks->SetUpdateGroupSettingsCallback( Callback );
    return true;
}

// LobbyClient::SetSubmitMatchResultsCallback
bool LobbyClient::SetSubmitMatchResultsCallback( clLobbyCB::SubmitMatchResultsProc Callback )
{
    Callbacks->SetSubmitMatchResultsCallback( Callback );
    return true;
}

// LobbyClient::SetUpdatePingCallback
bool LobbyClient::SetUpdatePingCallback( clLobbyCB::UpdatePingProc Callback )
{
    Callbacks->SetUpdatePingCallback( Callback );
    return true;
}

// LobbyClient::SetStartGameCallback
bool LobbyClient::SetStartGameCallback( clLobbyCB::StartGameProc Callback )
{
    Callbacks->SetStartGameCallback( Callback );
    return true;
}

// LobbyClient::SetGameReadyCallback
bool LobbyClient::SetGameReadyCallback( clLobbyCB::GameReadyProc Callback )
{
    Callbacks->SetGameReadyCallback( Callback );
    return true;
}

// LobbyClient::SetGameStartedCallback
bool LobbyClient::SetGameStartedCallback( clLobbyCB::GameStartedProc Callback )
{
    Callbacks->SetGameStartedCallback( Callback );
    return true;
}

// LobbyClient::SetMemberListCallback
bool LobbyClient::SetMemberListCallback( clLobbyCB::MemberListProc Callback )
{
    Callbacks->SetMemberListCallback( Callback );
    return true;
}

// LobbyClient::SetUpdateGameInfoCallback
bool LobbyClient::SetUpdateGameInfoCallback( clLobbyCB::UpdateGameInfoProc Callback )
{
    Callbacks->SetUpdateGameInfoCallback( Callback );
    return true;
}

// LobbyClient::SetBanPlayerCallback
bool LobbyClient::SetBanPlayerCallback( clLobbyCB::BanPlayerProc Callback )
{
    Callbacks->SetBanPlayerCallback( Callback );
    return true;
}

// LobbyClient::SetUnbanPlayerCallback
bool LobbyClient::SetUnbanPlayerCallback( clLobbyCB::UnbanPlayerProc Callback )
{
    Callbacks->SetUnbanPlayerCallback( Callback );
    return true;
}

// LobbyClient::SetBannedPlayerListCallback
bool LobbyClient::SetBannedPlayerListCallback( clLobbyCB::BannedPlayerListProc Callback )
{
    Callbacks->SetBannedPlayerListCallback( Callback );
    return true;
}

// LobbyClient::SetRoomClosedCallback
bool LobbyClient::SetRoomClosedCallback( clLobbyCB::RoomClosedProc Callback )
{
    Callbacks->SetRoomClosedCallback( Callback );
    return true;
}

// LobbyClient::SetMatchReadyCallback
bool LobbyClient::SetMatchReadyCallback( clLobbyCB::MatchReadyProc Callback )
{
    Callbacks->SetMatchReadyCallback( Callback );
    return true;
}

// LobbyClient::SetWakeUpCallback
bool LobbyClient::SetWakeUpCallback( clLobbyCB::WakeUpProc Callback )
{
    Callbacks->SetWakeUpCallback( Callback );
    return true;
}

// LobbyClient::SetChangePlayerInfoCallback
bool LobbyClient::SetChangePlayerInfoCallback( clLobbyCB::ChangePlayerInfoProc Callback )
{
    Callbacks->SetChangePlayerInfoCallback( Callback );
    return true;
}

// LobbyClient::SetPlayerInfoChangedCallback
bool LobbyClient::SetPlayerInfoChangedCallback( clLobbyCB::PlayerInfoChangedProc Callback )
{
    Callbacks->SetPlayerInfoChangedCallback( Callback );
    return true;
}

// LobbyClient::SetGetPlayerGroupCallback
bool LobbyClient::SetGetPlayerGroupCallback( clLobbyCB::GetPlayerGroupProc Callback )
{
    Callbacks->SetGetPlayerGroupCallback( Callback );
    return true;
}

// LobbyClient::SetPlayerStatusChangedCallback
bool LobbyClient::SetPlayerStatusChangedCallback( clLobbyCB::PlayerStatusChangedProc Callback )
{
    Callbacks->SetPlayerStatusChangedCallback( Callback );
    return true;
}

// LobbyClient::SetMatchResultsCallback
bool LobbyClient::SetMatchResultsCallback( clLobbyCB::MatchResultsProc Callback )
{
    Callbacks->SetMatchResultsCallback( Callback );
    return true;
}

// clFriendsCB::SetLoginFriendsCallback
void clFriendsCB::SetLoginFriendsCallback( LoginFriendsProc Callback )
{
    LoginFriendsCallback = Callback;
}

// clFriendsCB::SetAddFriendCallback
void clFriendsCB::SetAddFriendCallback( AddFriendProc Callback )
{
    AddFriendCallback = Callback;
}

// clFriendsCB::SetDelFriendCallback
void clFriendsCB::SetDelFriendCallback( DelFriendProc Callback )
{
    DelFriendCallback = Callback;
}

// clFriendsCB::SetAddIgnoreFriendCallback
void clFriendsCB::SetAddIgnoreFriendCallback( AddIgnoreFriendProc Callback )
{
    AddIgnoreFriendCallback = Callback;
}

// clFriendsCB::SetDelIgnoreFriendCallback
void clFriendsCB::SetDelIgnoreFriendCallback( DelIgnoreFriendProc Callback )
{
    DelIgnoreFriendCallback = Callback;
}

// clFriendsCB::SetIgnoreListCallback
void clFriendsCB::SetIgnoreListCallback( IgnoreListProc Callback )
{
    IgnoreListCallback = Callback;
}

// clFriendsCB::SetIgnoreFriendCallback
void clFriendsCB::SetIgnoreFriendCallback( IgnoreFriendProc Callback )
{
    IgnoreFriendCallback = Callback;
}

// clFriendsCB::SetPagerCallback
void clFriendsCB::SetPagerCallback( PagerProc Callback )
{
    PagerCallback = Callback;
}

// clFriendsCB::SetPagePlayerCallback
void clFriendsCB::SetPagePlayerCallback( PagePlayerProc Callback )
{
    PagePlayerCallback = Callback;
}

// clFriendsCB::SetPeerMsgCallback
void clFriendsCB::SetPeerMsgCallback( PeerMsgProc Callback )
{
    PeerMsgCallback = Callback;
}

// clFriendsCB::SetPeerPlayerCallback
void clFriendsCB::SetPeerPlayerCallback( PeerPlayerProc Callback )
{
    PeerPlayerCallback = Callback;
}

// clFriendsCB::SetChangeFriendCallback
void clFriendsCB::SetChangeFriendCallback( ChangeFriendProc Callback )
{
    ChangeFriendCallback = Callback;
}

// clFriendsCB::SetStatusChangeCallback
void clFriendsCB::SetStatusChangeCallback( StatusChangeProc Callback )
{
    StatusChangeCallback = Callback;
}

// clFriendsCB::SetUpdateFriendCallback
void clFriendsCB::SetUpdateFriendCallback( UpdateFriendProc Callback )
{
    UpdateFriendCallback = Callback;
}

// clFriendsCB::SetSearchPlayerCallback
void clFriendsCB::SetSearchPlayerCallback( SearchPlayerProc Callback )
{
    SearchPlayerCallback = Callback;
}

// clFriendsCB::SetMessage98Callback
void clFriendsCB::SetMessage98Callback( Message98Proc Callback )
{
    Message98Callback = Callback;
}

// clLoginCB::SetPlayerInfoCallback
void clLoginCB::SetPlayerInfoCallback( PlayerInfoProc Callback )
{
    PlayerInfoCallback = Callback;
}

// clLoginCB::SetJoinWaitModuleCallback
void clLoginCB::SetJoinWaitModuleCallback( JoinWaitModuleProc Callback )
{
    JoinWaitModuleCallback = Callback;
}

// clLoginCB::SetLoginCallback
void clLoginCB::SetLoginCallback( LoginProc Callback )
{
    LoginCallback = Callback;
}

// clLoginCB::SetLoginWaitModuleCallback
void clLoginCB::SetLoginWaitModuleCallback( LoginWaitModuleProc Callback )
{
    LoginWaitModuleCallback = Callback;
}

// clLoginCB::SetSystemPageCallback
void clLoginCB::SetSystemPageCallback( SystemPageProc Callback )
{
    SystemPageCallback = Callback;
}

// clLoginCB::SetRouterLostCallback
void clLoginCB::SetRouterLostCallback( RouterLostProc Callback )
{
    RouterLostCallback = Callback;
}

// clLoginCB::SetNewUserRequestCallback
void clLoginCB::SetNewUserRequestCallback( NewUserRequestProc Callback )
{
    NewUserRequestCallback = Callback;
}

// clLoginCB::SetModifyUserCallback
void clLoginCB::SetModifyUserCallback( ModifyUserProc Callback )
{
    ModifyUserCallback = Callback;
}

// clLoginCB::SetMessageOfTheDayCallback
void clLoginCB::SetMessageOfTheDayCallback( MessageOfTheDayProc Callback )
{
    MessageOfTheDayCallback = Callback;
}

// FriendsClient::SetLoginFriendsCallback
bool FriendsClient::SetLoginFriendsCallback( clFriendsCB::LoginFriendsProc Callback )
{
    Callbacks->SetLoginFriendsCallback( Callback );
    return true;
}

// FriendsClient::SetAddFriendCallback
bool FriendsClient::SetAddFriendCallback( clFriendsCB::AddFriendProc Callback )
{
    Callbacks->SetAddFriendCallback( Callback );
    return true;
}

// FriendsClient::SetDelFriendCallback
bool FriendsClient::SetDelFriendCallback( clFriendsCB::DelFriendProc Callback )
{
    Callbacks->SetDelFriendCallback( Callback );
    return true;
}

// FriendsClient::SetPagerCallback
bool FriendsClient::SetPagerCallback( clFriendsCB::PagerProc Callback )
{
    Callbacks->SetPagerCallback( Callback );
    return true;
}

// FriendsClient::SetPagePlayerCallback
bool FriendsClient::SetPagePlayerCallback( clFriendsCB::PagePlayerProc Callback )
{
    Callbacks->SetPagePlayerCallback( Callback );
    return true;
}

// FriendsClient::SetPeerMsgCallback
bool FriendsClient::SetPeerMsgCallback( clFriendsCB::PeerMsgProc Callback )
{
    Callbacks->SetPeerMsgCallback( Callback );
    return true;
}

// FriendsClient::SetPeerPlayerCallback
bool FriendsClient::SetPeerPlayerCallback( clFriendsCB::PeerPlayerProc Callback )
{
    Callbacks->SetPeerPlayerCallback( Callback );
    return true;
}

// FriendsClient::SetChangeFriendCallback
bool FriendsClient::SetChangeFriendCallback( clFriendsCB::ChangeFriendProc Callback )
{
    Callbacks->SetChangeFriendCallback( Callback );
    return true;
}

// FriendsClient::SetStatusChangeCallback
bool FriendsClient::SetStatusChangeCallback( clFriendsCB::StatusChangeProc Callback )
{
    Callbacks->SetStatusChangeCallback( Callback );
    return true;
}

// FriendsClient::SetUpdateFriendCallback
bool FriendsClient::SetUpdateFriendCallback( clFriendsCB::UpdateFriendProc Callback )
{
    Callbacks->SetUpdateFriendCallback( Callback );
    return true;
}

// FriendsClient::SetSearchPlayerCallback
bool FriendsClient::SetSearchPlayerCallback( clFriendsCB::SearchPlayerProc Callback )
{
    Callbacks->SetSearchPlayerCallback( Callback );
    return true;
}

// FriendsClient::SetMessage98Callback
bool FriendsClient::SetMessage98Callback( clFriendsCB::Message98Proc Callback )
{
    Callbacks->SetMessage98Callback( Callback );
    return true;
}

// FriendsClient::SetAddIgnoreFriendCallback
void FriendsClient::SetAddIgnoreFriendCallback( clFriendsCB::AddIgnoreFriendProc Callback )
{
    Callbacks->SetAddIgnoreFriendCallback( Callback );
}

// FriendsClient::SetDelIgnoreFriendCallback
void FriendsClient::SetDelIgnoreFriendCallback( clFriendsCB::DelIgnoreFriendProc Callback )
{
    Callbacks->SetDelIgnoreFriendCallback( Callback );
}

// FriendsClient::SetIgnoreListCallback
void FriendsClient::SetIgnoreListCallback( clFriendsCB::IgnoreListProc Callback )
{
    Callbacks->SetIgnoreListCallback( Callback );
}

// FriendsClient::SetIgnoreFriendCallback
void FriendsClient::SetIgnoreFriendCallback( clFriendsCB::IgnoreFriendProc Callback )
{
    Callbacks->SetIgnoreFriendCallback( Callback );
}

// AccountClient::SetPlayerInfoCallback
bool AccountClient::SetPlayerInfoCallback( clLoginCB::PlayerInfoProc Callback )
{
    Callbacks->SetPlayerInfoCallback( Callback );
    return true;
}

// AccountClient::SetJoinWaitModuleCallback
bool AccountClient::SetJoinWaitModuleCallback( clLoginCB::JoinWaitModuleProc Callback )
{
    Callbacks->SetJoinWaitModuleCallback( Callback );
    return true;
}

// AccountClient::SetLoginCallback
bool AccountClient::SetLoginCallback( clLoginCB::LoginProc Callback )
{
    Callbacks->SetLoginCallback( Callback );
    return true;
}

// AccountClient::SetLoginWaitModuleCallback
bool AccountClient::SetLoginWaitModuleCallback( clLoginCB::LoginWaitModuleProc Callback )
{
    Callbacks->SetLoginWaitModuleCallback( Callback );
    return true;
}

// AccountClient::SetNewUserRequestCallback
bool AccountClient::SetNewUserRequestCallback( clLoginCB::NewUserRequestProc Callback )
{
    Callbacks->SetNewUserRequestCallback( Callback );
    return true;
}

// AccountClient::SetModifyUserCallback
bool AccountClient::SetModifyUserCallback( clLoginCB::ModifyUserProc Callback )
{
    Callbacks->SetModifyUserCallback( Callback );
    return true;
}

// AccountClient::SetMessageOfTheDayCallback
bool AccountClient::SetMessageOfTheDayCallback( clLoginCB::MessageOfTheDayProc Callback )
{
    Callbacks->SetMessageOfTheDayCallback( Callback );
    return true;
}

// AccountClient::SetSystemPageCallback
bool AccountClient::SetSystemPageCallback( clLoginCB::SystemPageProc Callback )
{
    Callbacks->SetSystemPageCallback( Callback );
    return true;
}

// AccountClient::SetRouterLostCallback
bool AccountClient::SetRouterLostCallback( clLoginCB::RouterLostProc Callback )
{
    Callbacks->SetRouterLostCallback( Callback );
    return true;
}

// ServiceClient::SetPersistentReadyCallback
bool ServiceClient::SetPersistentReadyCallback( clPersistentCB::ReadyProc Callback )
{
    PersistentCallbacks->SetReadyCallback( Callback );
    return true;
}

// ServiceClient::SetPersistentLostCallback
bool ServiceClient::SetPersistentLostCallback( clPersistentCB::LostProc Callback )
{
    PersistentCallbacks->SetLostCallback( Callback );
    return true;
}

// ServiceClient::SetPersistentStoredCallback
bool ServiceClient::SetPersistentStoredCallback( clPersistentCB::StoredProc Callback )
{
    PersistentCallbacks->SetStoredCallback( Callback );
    return true;
}

// ServiceClient::SetPersistentReadCallback
bool ServiceClient::SetPersistentReadCallback( clPersistentCB::ReadProc Callback )
{
    PersistentCallbacks->SetReadCallback( Callback );
    return true;
}

// ServiceClient::SetLadderAnswerCallback
bool ServiceClient::SetLadderAnswerCallback( clLadderQueryCB::AnswerProc Callback )
{
    LadderCallbacks->SetAnswerCallback( Callback );
    return true;
}

// clLadderQueryCB::SetAnswerCallback
void clLadderQueryCB::SetAnswerCallback( AnswerProc Callback )
{
    AnswerCallback = Callback;
}

// clPersistentCB::SetReadyCallback
void clPersistentCB::SetReadyCallback( ReadyProc Callback )
{
    ReadyCallback = Callback;
}

// clPersistentCB::SetLostCallback
void clPersistentCB::SetLostCallback( LostProc Callback )
{
    LostCallback = Callback;
}

// clPersistentCB::SetStoredCallback
void clPersistentCB::SetStoredCallback( StoredProc Callback )
{
    StoredCallback = Callback;
}

// clPersistentCB::SetReadCallback
void clPersistentCB::SetReadCallback( ReadProc Callback )
{
    ReadCallback = Callback;
}

// clLobbyCB::SetLobbyLoginCallback
void clLobbyCB::SetLobbyLoginCallback( LobbyLoginProc Callback )
{
    LobbyLoginCallback = Callback;
}

// clLobbyCB::SetServerLeftCallback
void clLobbyCB::SetServerLeftCallback( ServerLeftProc Callback )
{
    ServerLeftCallback = Callback;
}

// clLobbyCB::SetDisconnectedCallback
void clLobbyCB::SetDisconnectedCallback( DisconnectedProc Callback )
{
    DisconnectedCallback = Callback;
}

// clLobbyCB::SetLobbyAddedCallback
void clLobbyCB::SetLobbyAddedCallback( LobbyAddedProc Callback )
{
    LobbyAddedCallback = Callback;
}

// clLobbyCB::SetRoomAddedCallback
void clLobbyCB::SetRoomAddedCallback( RoomAddedProc Callback )
{
    RoomAddedCallback = Callback;
}

// clLobbyCB::SetLobbyInfoCallback
void clLobbyCB::SetLobbyInfoCallback( LobbyInfoProc Callback )
{
    LobbyInfoCallback = Callback;
}

// clLobbyCB::SetRoomInfoCallback
void clLobbyCB::SetRoomInfoCallback( RoomInfoProc Callback )
{
    RoomInfoCallback = Callback;
}

// clLobbyCB::SetGetGroupInfoCallback
void clLobbyCB::SetGetGroupInfoCallback( GetGroupInfoProc Callback )
{
    GetGroupInfoCallback = Callback;
}

// clLobbyCB::SetGroupRemovedCallback
void clLobbyCB::SetGroupRemovedCallback( GroupRemovedProc Callback )
{
    GroupRemovedCallback = Callback;
}

// clLobbyCB::SetCreateRoomCallback
void clLobbyCB::SetCreateRoomCallback( CreateRoomProc Callback )
{
    CreateRoomCallback = Callback;
}

// clLobbyCB::SetJoinRoomCallback
void clLobbyCB::SetJoinRoomCallback( JoinRoomProc Callback )
{
    JoinRoomCallback = Callback;
}

// clLobbyCB::SetJoinLobbyCallback
void clLobbyCB::SetJoinLobbyCallback( JoinLobbyProc Callback )
{
    JoinLobbyCallback = Callback;
}

// clLobbyCB::SetPlayerJoinedCallback
void clLobbyCB::SetPlayerJoinedCallback( PlayerJoinedProc Callback )
{
    PlayerJoinedCallback = Callback;
}

// clLobbyCB::SetPlayerLeftCallback
void clLobbyCB::SetPlayerLeftCallback( PlayerLeftProc Callback )
{
    PlayerLeftCallback = Callback;
}

// clLobbyCB::SetStartMatchCallback
void clLobbyCB::SetStartMatchCallback( StartMatchProc Callback )
{
    StartMatchCallback = Callback;
}

// clLobbyCB::SetMasterChangedCallback
void clLobbyCB::SetMasterChangedCallback( MasterChangedProc Callback )
{
    MasterChangedCallback = Callback;
}

// clLobbyCB::SetNewMasterCallback
void clLobbyCB::SetNewMasterCallback( NewMasterProc Callback )
{
    NewMasterCallback = Callback;
}

// clLobbyCB::SetFinishMatchCallback
void clLobbyCB::SetFinishMatchCallback( FinishMatchProc Callback )
{
    FinishMatchCallback = Callback;
}

// clLobbyCB::SetKickPlayerCallback
void clLobbyCB::SetKickPlayerCallback( KickPlayerProc Callback )
{
    KickPlayerCallback = Callback;
}

// clLobbyCB::SetKickedCallback
void clLobbyCB::SetKickedCallback( KickedProc Callback )
{
    KickedCallback = Callback;
}

// clLobbyCB::SetGetParentGroupIdCallback
void clLobbyCB::SetGetParentGroupIdCallback( GetParentGroupIdProc Callback )
{
    GetParentGroupIdCallback = Callback;
}

// clLobbyCB::SetMessage2eCallback
void clLobbyCB::SetMessage2eCallback( Message2eProc Callback )
{
    Message2eCallback = Callback;
}

// clLobbyCB::SetLeaveGroupCallback
void clLobbyCB::SetLeaveGroupCallback( LeaveGroupProc Callback )
{
    LeaveGroupCallback = Callback;
}

// clLobbyCB::SetGroupConfigUpdateCallback
void clLobbyCB::SetGroupConfigUpdateCallback( GroupConfigUpdateProc Callback )
{
    GroupConfigUpdateCallback = Callback;
}

// clLobbyCB::SetMatchStartedCallback
void clLobbyCB::SetMatchStartedCallback( MatchStartedProc Callback )
{
    MatchStartedCallback = Callback;
}

// clLobbyCB::SetUpdateGroupSettingsCallback
void clLobbyCB::SetUpdateGroupSettingsCallback( UpdateGroupSettingsProc Callback )
{
    UpdateGroupSettingsCallback = Callback;
}

// clLobbyCB::SetSubmitMatchResultsCallback
void clLobbyCB::SetSubmitMatchResultsCallback( SubmitMatchResultsProc Callback )
{
    SubmitMatchResultsCallback = Callback;
}

// clLobbyCB::SetUpdatePingCallback
void clLobbyCB::SetUpdatePingCallback( UpdatePingProc Callback )
{
    UpdatePingCallback = Callback;
}

// clLobbyCB::SetStartGameCallback
void clLobbyCB::SetStartGameCallback( StartGameProc Callback )
{
    StartGameCallback = Callback;
}

// clLobbyCB::SetGameReadyCallback
void clLobbyCB::SetGameReadyCallback( GameReadyProc Callback )
{
    GameReadyCallback = Callback;
}

// clLobbyCB::SetGameStartedCallback
void clLobbyCB::SetGameStartedCallback( GameStartedProc Callback )
{
    GameStartedCallback = Callback;
}

// clLobbyCB::SetMemberListCallback
void clLobbyCB::SetMemberListCallback( MemberListProc Callback )
{
    MemberListCallback = Callback;
}

// clLobbyCB::SetUpdateGameInfoCallback
void clLobbyCB::SetUpdateGameInfoCallback( UpdateGameInfoProc Callback )
{
    UpdateGameInfoCallback = Callback;
}

// clLobbyCB::SetBanPlayerCallback
void clLobbyCB::SetBanPlayerCallback( BanPlayerProc Callback )
{
    BanPlayerCallback = Callback;
}

// clLobbyCB::SetUnbanPlayerCallback
void clLobbyCB::SetUnbanPlayerCallback( UnbanPlayerProc Callback )
{
    UnbanPlayerCallback = Callback;
}

// clLobbyCB::SetBannedPlayerListCallback
void clLobbyCB::SetBannedPlayerListCallback( BannedPlayerListProc Callback )
{
    BannedPlayerListCallback = Callback;
}

// clLobbyCB::SetRoomClosedCallback
void clLobbyCB::SetRoomClosedCallback( RoomClosedProc Callback )
{
    RoomClosedCallback = Callback;
}

// clLobbyCB::SetMatchReadyCallback
void clLobbyCB::SetMatchReadyCallback( MatchReadyProc Callback )
{
    MatchReadyCallback = Callback;
}

// clLobbyCB::SetWakeUpCallback
void clLobbyCB::SetWakeUpCallback( WakeUpProc Callback )
{
    WakeUpCallback = Callback;
}

// clLobbyCB::SetChangePlayerInfoCallback
void clLobbyCB::SetChangePlayerInfoCallback( ChangePlayerInfoProc Callback )
{
    ChangePlayerInfoCallback = Callback;
}

// clLobbyCB::SetPlayerInfoChangedCallback
void clLobbyCB::SetPlayerInfoChangedCallback( PlayerInfoChangedProc Callback )
{
    PlayerInfoChangedCallback = Callback;
}

// clLobbyCB::SetGetPlayerGroupCallback
void clLobbyCB::SetGetPlayerGroupCallback( GetPlayerGroupProc Callback )
{
    GetPlayerGroupCallback = Callback;
}

// clLobbyCB::SetPlayerStatusChangedCallback
void clLobbyCB::SetPlayerStatusChangedCallback( PlayerStatusChangedProc Callback )
{
    PlayerStatusChangedCallback = Callback;
}

// clLobbyCB::SetMatchResultsCallback
void clLobbyCB::SetMatchResultsCallback( MatchResultsProc Callback )
{
    MatchResultsCallback = Callback;
}
