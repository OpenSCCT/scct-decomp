// online_client_friend_events.cpp -- what the ubi.com service reports about friends
//
// The names of these methods are those of the library's interface, which are invented as well.
#include "online_client.h"

// The code of an error that the service did not number itself.
enum { ERROR_FriendsDatabase = 0xd };

// COnlineClient::OnLoginFriends: the friends can be asked for now.
void COnlineClient::OnLoginFriends(unsigned char Result, int Error)
{
    if (Result == UBI_ANSWER_OK) {
        bFriendsOpen = true;
    } else {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnAddFriend: answers to a player who was asked to be a friend.
void COnlineClient::OnAddFriend(unsigned char Result, int Error, const char *Name)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnDelFriend: answers to the removal of a friend.
void COnlineClient::OnDelFriend(unsigned char Result, int Error, const char *Name)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnAddIgnoreFriend: another player is ignored from now on.
void COnlineClient::OnAddIgnoreFriend(int Status, const char *Name)
{
    if (Status >= 0) {
        IgnoredNames.push_back(Name);
        if (IgnoredProc) {
            IgnoredProc(IgnoredContext, Name);
        }
    } else {
        SetError(ERRORFROM_Friends, ERROR_FriendsDatabase, 1);
    }
}

// COnlineClient::OnDelIgnoreFriend: another player is no longer ignored.
void COnlineClient::OnDelIgnoreFriend(int Status, const char *Name)
{
    if (Status >= 0) {
        for (std::list<std::string>::iterator i = IgnoredNames.begin(); i != IgnoredNames.end();
             ++i) {
            if (appStricmp(i->c_str(), Name) == 0) {
                IgnoredNames.erase(i);
                return;
            }
        }
    } else {
        SetError(ERRORFROM_Friends, ERROR_FriendsDatabase, 1);
    }
}

// COnlineClient::OnIgnoreList: answers to the question for the ignored players.
void COnlineClient::OnIgnoreList(int Status)
{
    if (Status < 0) {
        SetError(ERRORFROM_Friends, ERROR_FriendsDatabase, 1);
    }
}

// COnlineClient::OnIgnoreFriend: names one of the ignored players.
void COnlineClient::OnIgnoreFriend(const char *Name)
{
    IgnoredNames.push_back(Name);
    if (IgnoredProc) {
        IgnoredProc(IgnoredContext, Name);
    }
}

// COnlineClient::OnPager: a friend sent a message.
void COnlineClient::OnPager(const char *First, const char *Second, const char *Third)
{
    if (PageProc) {
        PageProc(PageContext, First, Second);
    }
}

// COnlineClient::OnPagePlayer: answers to a message that was sent.
void COnlineClient::OnPagePlayer(unsigned char Result, int Error, const char *Name)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnPeerMsg: a friend asks this player into a room.
void COnlineClient::OnPeerMsg(const char *Name, void *Info, unsigned int InfoSize)
{
    if (InfoSize == sizeof(FOnlineInvitation) && InvitationProc) {
        InvitationProc(InvitationContext, (FOnlineInvitation *)Info);
    }
}

// COnlineClient::OnPeerPlayer: answers to an invitation that was sent.
void COnlineClient::OnPeerPlayer(unsigned char Result, int Error, const char *Name)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnChangeFriend: answers to a changed entry of the list.
void COnlineClient::OnChangeFriend(unsigned char Result, int Error)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnStatusChange: answers to the state that the player shows to friends.
void COnlineClient::OnStatusChange(unsigned char Result, int Error)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}

// COnlineClient::OnUpdateFriend: a friend came, left or began a game.
void COnlineClient::OnUpdateFriend(const char *Name, int Status, const char *SecondText,
                                   int Second, int Third, const char *Game)
{
    if (appStricmp(UserName, Name) != 0 && FriendProc) {
        INT State;
        switch (Status) {
        case 9:
        case 10:
        case 11:
            State = FRIEND_Playing;
            break;
        default:
            State = FRIEND_Online;
            break;
        case 1:
            State = FRIEND_Offline;
            break;
        }
        FriendProc(FriendContext, Name, State, Game);
    }
}

// COnlineClient::OnSearchPlayer: answers to the search for a player.
void COnlineClient::OnSearchPlayer(unsigned char Result, int Error, const char *Name, int Number,
                                   const char *SecondText)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Friends, Error, 1);
    }
}
