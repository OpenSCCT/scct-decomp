// online_client_friends.cpp -- the requests of the online client about friends and ignored players
//
// All names are invented.
#include "online_client.h"

// COnlineClient::AskFriends: asks for the list of friends.
bool COnlineClient::AskFriends()
{
    if (!bFriendsOpen) {
        return false;
    }
    return SendFriendList();
}

// COnlineClient::AddFriend: asks another player to be a friend.
bool COnlineClient::AddFriend(const char *Name)
{
    if (!bFriendsOpen) {
        return false;
    }
    if (appStricmp(UserName, Name) == 0) {
        return false;
    }
    return SendAddFriend(Name, "Splinter Cell: Chaos Theory", 0);
}

// COnlineClient::IgnoreFriend: puts a player on the list of the ignored ones.
bool COnlineClient::IgnoreFriend(const char *Name)
{
    if (!bFriendsOpen) {
        return false;
    }
    if (appStricmp(UserName, Name) == 0) {
        return false;
    }
    return SendAddIgnoreFriend(Name) >= 0;
}

// COnlineClient::RemoveFriend: takes a player off the list of friends.
bool COnlineClient::RemoveFriend(const char *Name)
{
    if (!bFriendsOpen) {
        return false;
    }
    if (appStricmp(UserName, Name) == 0) {
        return false;
    }
    return SendDelFriend(Name);
}

// COnlineClient::StopIgnoringFriend: takes a player off the list of the ignored ones.
bool COnlineClient::StopIgnoringFriend(const char *Name)
{
    if (!bFriendsOpen) {
        return false;
    }
    if (appStricmp(UserName, Name) == 0) {
        return false;
    }
    return SendDelIgnoreFriend(Name) >= 0;
}

// COnlineClient::PageFriend: sends a message to a friend.
bool COnlineClient::PageFriend(const char *Name, const char *Text)
{
    if (!bFriendsOpen) {
        return false;
    }
    if (appStricmp(UserName, Name) == 0) {
        return false;
    }
    return SendPagePlayer(Name, Text);
}
