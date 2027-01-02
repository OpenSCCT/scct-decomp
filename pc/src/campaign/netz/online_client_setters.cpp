// online_client_setters.cpp -- the functions of the game that the online client reports to
//
// All names are invented after the members that the functions fill.
#include "online_client.h"

// COnlineClient::SetNewsProc: what runs when the news of the day arrive.
void COnlineClient::SetNewsProc(void *Context, FOnlineNewsProc Proc)
{
    NewsContext = Context;
    NewsProc = Proc;
}

// COnlineClient::SetRemovedProc: what runs when a room or a lobby is gone.
void COnlineClient::SetRemovedProc(void *Context, FOnlineRemovedProc Proc)
{
    RemovedContext = Context;
    RemovedProc = Proc;
}

// COnlineClient::SetJoinedProc: what runs when a player enters the room or the lobby.
void COnlineClient::SetJoinedProc(void *Context, FOnlineMemberProc Proc)
{
    JoinedContext = Context;
    JoinedProc = Proc;
}

// COnlineClient::SetLeftProc: what runs when a player leaves the room or the lobby.
void COnlineClient::SetLeftProc(void *Context, FOnlineLeaverProc Proc)
{
    LeftContext = Context;
    LeftProc = Proc;
}

// COnlineClient::SetChatProc: what runs when a player says something.
void COnlineClient::SetChatProc(void *Context, FOnlinePageProc Proc)
{
    ChatContext = Context;
    ChatProc = Proc;
}

// COnlineClient::SetPageProc: what runs when a friend sends a message.
void COnlineClient::SetPageProc(void *Context, FOnlinePageProc Proc)
{
    PageProc = Proc;
    PageContext = Context;
}

// COnlineClient::SetFriendProc: what runs when a friend comes, leaves or changes.
void COnlineClient::SetFriendProc(void *Context, FOnlineFriendProc Proc)
{
    FriendProc = Proc;
    FriendContext = Context;
}

// COnlineClient::SetIgnoredProc: what runs for each player on the list of the ignored ones.
void COnlineClient::SetIgnoredProc(void *Context, FOnlineNameProc Proc)
{
    IgnoredProc = Proc;
    IgnoredContext = Context;
}

// COnlineClient::SetFirstPageProc: what runs for the first kind of service page.
void COnlineClient::SetFirstPageProc(void *Context, FOnlineTextProc Proc)
{
    FirstPageProc = Proc;
    FirstPageContext = Context;
}

// COnlineClient::SetSecondPageProc: what runs for the second kind of service page.
void COnlineClient::SetSecondPageProc(void *Context, FOnlineTextProc Proc)
{
    SecondPageProc = Proc;
    SecondPageContext = Context;
}

// COnlineClient::SetThirdPageProc: what runs for the third kind of service page.
void COnlineClient::SetThirdPageProc(void *Context, FOnlineTextProc Proc)
{
    ThirdPageProc = Proc;
    ThirdPageContext = Context;
}

// COnlineClient::SetFourthPageProc: what runs for the fourth kind of service page.
void COnlineClient::SetFourthPageProc(void *Context, FOnlineTextProc Proc)
{
    FourthPageProc = Proc;
    FourthPageContext = Context;
}

// COnlineClient::SetInvitationProc: what runs when a friend asks the player into a room.
void COnlineClient::SetInvitationProc(void *Context, FOnlineInvitationProc Proc)
{
    InvitationProc = Proc;
    InvitationContext = Context;
}

// COnlineClient::SetCdKeyProc: what runs when the CD key server has answered.
void COnlineClient::SetCdKeyProc(void *Context, FOnlineCdKeyProc Proc)
{
    CdKeyProc = Proc;
    CdKeyContext = Context;
}
