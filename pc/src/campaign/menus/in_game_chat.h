// in_game_chat.h -- the messages of both players on the screen of a running game
//
// The names are invented. The tag of the lines is the program's.
#ifndef CAMPAIGN_MENUS_IN_GAME_CHAT_H
#define CAMPAIGN_MENUS_IN_GAME_CHAT_H

#include "menu_manager.h"
#include "../magma/text.h"
#include <list>

// The chat of the session.
// VIEW: part of the online service, to be joined with session_calls.h
bool HasChatMessage();                                          // 0x635c0
void ReceiveChatMessage(FString &Message);                      // 0x656b0

// A message and how long it stays on the screen.
struct FChatLine {
    FString Text;
    FLOAT Seconds;                                  // 0x0c
};

// 0x1c bytes. Vtable at VA 0x110e1590.
class CInGameChat {
public:
    CInGameChat(CMenuManager *InManager);
    virtual ~CInGameChat();

    bool Open(magma::Package *Package);             // 0x23cdb0
    bool Close();
    void AddMessage(const FString &Message);
    bool Tick(FLOAT Seconds);

private:
    enum { MAX_Lines = 6 };

    CMenuManager *Manager;                          // 0x04
    magma::Text *Text;                              // 0x08
    bool bOpened;                                   // 0x0c
    std::list<FChatLine *> Lines;                   // 0x10
};

#endif // CAMPAIGN_MENUS_IN_GAME_CHAT_H
