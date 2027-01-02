// in_game_chat.cpp -- the messages of both players on the screen of a running game
#define MAGMA_WITH_EXCEPTIONS
#include "string_cleanup.h"
#include "in_game_chat.h"
#include "../core/fstring_inline.h"

// CInGameChat::Close -- lets go of the text on the page. All names of the class are invented.
bool CInGameChat::Close()
{
    if (bOpened) {
        Text = 0;
        bOpened = false;
    }
    return true;
}

// CInGameChat::CInGameChat -- knows no text and no message yet. The name is invented.
CInGameChat::CInGameChat(CMenuManager *InManager) : Manager(InManager), Text(0), bOpened(false)
{
}

// CInGameChat::~CInGameChat -- forgets the messages. The name is invented.
CInGameChat::~CInGameChat()
{
    Close();
    while (!Lines.empty()) {
        delete Lines.front();
        Lines.pop_front();
    }
}

// CInGameChat::AddMessage -- puts a message below the others for ten seconds. The name is invented.
void CInGameChat::AddMessage(const FString &Message)
{
    FChatLine *Line = new(L"IngameChat") FChatLine;
    Line->Text = Message;
    Line->Seconds = 10.0f;
    Lines.push_back(Line);
}

// CInGameChat::Tick -- takes new messages in, drops old ones and shows the rest. The name is invented.
bool CInGameChat::Tick(FLOAT Seconds)
{
    FString Message(L"");
    while (HasChatMessage() && !Manager->GetController()->bRemote) {
        ReceiveChatMessage(Message);
        FChatLine *Line = new(L"IngameChat") FChatLine;
        Line->Text = Message;
        Line->Seconds = 10.0f;
        Lines.push_back(Line);
    }
    FString Shown(L"");
    while (Lines.size() > MAX_Lines) {
        delete Lines.front();
        Lines.pop_front();
    }
    for (std::list<FChatLine *>::iterator It = Lines.begin(); It != Lines.end();) {
        FChatLine *Line = *It;
        Line->Seconds -= Seconds;
        if (0.0f > Line->Seconds) {
            delete Line;
            It = Lines.erase(It);
        } else {
            Shown += *Line->Text;
            ++It;
        }
    }
    Text->SetText(*Shown);
    return true;
}

// Retail keeps every function of the list of lines beside the code that puts it in line.
template class std::list<FChatLine *>;
