// friend_messages_page.h -- the page with the private messages of the online friends
//
// The names are invented. Those of the page, its widgets, its texts and the tags of the allocations are the program's.
#ifndef CAMPAIGN_MENUS_FRIEND_MESSAGES_PAGE_H
#define CAMPAIGN_MENUS_FRIEND_MESSAGES_PAGE_H

#include "account_page_views.h"
#include "../magma/text.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id PrivateMessagePage;      // P_PrivateMessage
extern const magma::Id MessageEntryBox;         // L_MsgEntry
extern const magma::Id MessageTextLabel;        // L_Msg
extern const magma::Id ReturnButton;            // B_Return
extern const magma::Id AddFriendButton;         // B_AddFriend
extern const magma::Id IgnoreButton;            // B_Ignore
extern const magma::Id ReplyButton;             // B_Reply
extern const magma::Id MessageTitle;            // L_Title

// What the menus ask of the online service. The names are in the encoding of the service.
// VIEW: part of the online service, to be joined with session_calls.h
bool AddFriend(const ANSICHAR *Name);                             // 0x1a4680
bool IgnorePlayer(const ANSICHAR *Name);                          // 0x1a46a0
bool RemoveOnlineFriend(const ANSICHAR *Name);                          // 0x1a46c0
bool SendOnlineMessage(const ANSICHAR *Name, const ANSICHAR *Text);     // 0x1a4720

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerTyping : public CMenuManager {
public:
    bool IsTyping();                                            // 0x1d46a0
};

// VIEW: part of magma::Page, to be joined with magma/areas.h. The menus call the function, whose body only the
// library's own files see.
class CFocusPage : public magma::Page {
public:
    void SetFocused(magma::Widget *Widget);                     // 0x431350
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerSounds : public CMenuManager {
public:
    magma::WidgetHandler *GetSoundHandler() const { return SoundHandler.object; }       // 0x22a1b0
};

// A friend and what the service last told about him.
struct FFriendData {
    FString Name;
    INT Status;                                     // 0x0c
    FString Text;                                   // 0x10
};

// Something that happened to the friends of the player, kept until he has read it.
struct FMessageEntry {
    FString Name;
    INT Kind;                                       // 0x0c, one of CFriendMessages::EKind
    FString Text;                                   // 0x10
};

// Hears about every friend.
typedef void (*FriendTextFunction)(void *Context, const ANSICHAR *Name, INT Status, const ANSICHAR *Text);

// 0x74 bytes. Vtables at VA 0x110e13d0 and 0x110e13b8. connected_page.h shows the part that the other pages use.
class CFriendMessages : public CMenuListener {
public:
    // What the page shows.
    enum EKind {
        KIND_Received,
        KIND_Reply,
        KIND_Sent,
        KIND_Write,
        KIND_AddedFriend,
        KIND_Ignored,
        KIND_NoLongerIgnored,
        KIND_None
    };

    CFriendMessages(CMenuManager *InManager);
    virtual ~CFriendMessages();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);

    bool Open();
    bool Close();
    void Clear();
    void Show(bool bShow);
    void WriteTo(const TCHAR *Name);
    void SetFriendFunction(void *InContext, FriendTextFunction InFunction);
    bool RemoveFriend(const TCHAR *Name);
    INT FindFriend(const TCHAR *Name);

private:
    static void OnFriendChanged(CFriendMessages *Page, const ANSICHAR *Name, INT Status, const ANSICHAR *Text);
    static void OnMessageReceived(CFriendMessages *Page, const ANSICHAR *Name, const ANSICHAR *Text);
    static void OnFriendAdded(CFriendMessages *Page, const ANSICHAR *Name);
    static void OnPlayerIgnored(CFriendMessages *Page, const ANSICHAR *Name);
    static void OnPlayerAccepted(CFriendMessages *Page, const ANSICHAR *Name);

    void SortFriends();
    void Update();
    bool SendText();

    CMenuManager *Manager;                          // 0x10
    magma::Package *Package;
    magma::Page *Page;                              // 0x18
    CEditText *Entry;
    magma::Text *Message;                           // 0x20
    magma::Widget *EntryWidget;
    magma::Widget *MessageWidget;                   // 0x28
    magma::Widget *Return;
    magma::Widget *AddFriend;                       // 0x30
    magma::Widget *Ignore;
    magma::Widget *Reply;                           // 0x38
    magma::Text *Title;
    FString Sender;                                 // 0x40
    INT Kind;                                       // 0x4c
    FriendTextFunction Function;                        // 0x50
    void *Context;
    TArray<FFriendData *> Friends;                  // 0x58
    TArray<FMessageEntry *> Messages;               // 0x64
    bool bOpened;                                   // 0x70
    bool bWasTyping;
};

#endif // CAMPAIGN_MENUS_FRIEND_MESSAGES_PAGE_H
