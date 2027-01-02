// session_players.cpp -- goes through the players of the co-op session
#define QUAZAL_OBJDUP_FOLDER L"..\\..\\Quazal\\include\\ObjDup/"
#include "../lib/quazal/selection_iterators.h"
#include "binding_array_definition.h"
#include "chat_message_queue_definition.h"
#include "netz_globals.h"
#include "player_information_definition.h"

namespace Quazal {

// SelectionIteratorOf::SelectionIteratorOf -- goes to the first object of the class. The name is
// invented, a text in it names SelectionIteratorTemplate.h.
template SelectionIteratorOf<PlayerInformation, PlayerInformationClass>::SelectionIteratorOf();
template SelectionIteratorOf<ChatMessageQueueData, ChatMessageQueueClass>::SelectionIteratorOf();
template SelectionIteratorOf<BindingArrayData, BindingArrayClass>::SelectionIteratorOf();

} // namespace Quazal

typedef Quazal::SelectionIteratorOf<Quazal::PlayerInformation, Quazal::PlayerInformationClass>
    PlayerIterator;

unsigned char Unk_10d810c0();       // the state of this station in the session, or 0
void Unk_1095de00(void *Player, int Out);

// Whether the state of this station is 1. The name is invented.
static __forceinline int IsInFirstState()
{
    if (GUnk_111f559c)
        return Unk_10d810c0() == 1;
    return 0;
}

// Whether this station is in a session, in state 2 or 1. The name is invented.
static __forceinline bool IsInSession()
{
    return (GUnk_111f559c && Unk_10d810c0() == 2) || IsInFirstState();
}

// Unk_10963180: the number that Unk_1095dda0 stored for the other player, or 0.
int Unk_10963180()
{
    if (IsInSession()) {
        PlayerIterator Player;
        for (Player.Start(); !Player.IsAtEnd(); Player.Advance(false)) {
            Quazal::PlayerInformation *Information = Player.GetObject();
            if (GUnk_111f55a8 != Information)
                return Information->m_repData.m_i78;
        }
    }
    return 0;
}

// Unk_10963290: copies what is known about the other player. It gives 0 without a session.
int Unk_10963290(int Out)
{
    if (!IsInSession())
        return 0;
    PlayerIterator Player;
    for (Player.Start(); !Player.IsAtEnd(); Player.Advance(false)) {
        Quazal::PlayerInformation *Information = Player.GetObject();
        if (GUnk_111f55a8 != Information) {
            Unk_1095de00(Information, Out);
            break;
        }
    }
    return 1;
}
