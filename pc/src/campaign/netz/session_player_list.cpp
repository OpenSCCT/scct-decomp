// session_player_list.cpp -- what is known of the players of the co-op session
#define QUAZAL_OBJDUP_FOLDER L"..\\..\\Quazal\\include\\ObjDup/"
#include "../lib/quazal/selection_iterators.h"
#include "player_information_definition.h"
#include "session_views.h"

typedef Quazal::SelectionIteratorOf<Quazal::PlayerInformation, Quazal::PlayerInformationClass>
    PlayerIterator;

// FSessionPlayer::FSessionPlayer (0x5c930): a player of whom nothing is known. The name is
// invented.
FSessionPlayer::FSessionPlayer()
{
    unk_28 = 0;
    bHasVoice = 0;
    unk_2a = 0;
    unk_2c = -1;
    Number = 0;
    unk_31 = 0;
    unk_32 = 0;
    unk_33 = 0;
    unk_34 = 0;
    unk_7c = 0;
    unk_80 = 0;
    unk_84 = 0;
    unk_88 = 0;
    appMemzero(Name, sizeof(Name));
    appMemzero(Statistics, sizeof(Statistics));
    appMemzero(unk_89, sizeof(unk_89));
    appMemzero(unk_9d, sizeof(unk_9d));
}

// FSessionPlayer::operator= (0x5c9c0): copies what is known of a player. The name is invented.
FSessionPlayer &FSessionPlayer::operator=(const FSessionPlayer &Other)
{
    appStrcpy(Name, Other.Name);
    unk_28 = Other.unk_28;
    bHasVoice = Other.bHasVoice;
    unk_2a = Other.unk_2a;
    unk_2c = Other.unk_2c;
    Number = Other.Number;
    unk_31 = Other.unk_31;
    unk_32 = Other.unk_32;
    unk_33 = Other.unk_33;
    unk_34 = Other.unk_34;
    unk_7c = Other.unk_7c;
    unk_80 = Other.unk_80;
    unk_84 = Other.unk_84;
    unk_88 = Other.unk_88;
    for (INT i = 0; i < 0x11; i++)
        Statistics[i] = Other.Statistics[i];
    appMemcpy(unk_89, Other.unk_89, sizeof(unk_89));
    appMemcpy(unk_9d, Other.unk_9d, sizeof(unk_9d));
    return *this;
}

// TArrayStorage<FSessionPlayer>::AddZeroed (0x608b0): adds elements that are all 0.
template INT TArrayStorage<FSessionPlayer>::AddZeroed(INT Size, INT Count);

// TArray<FSessionPlayer>::AddItem (0x61820): adds a player. The element is all 0 before it gets the
// value.
template<> INT TArray<FSessionPlayer>::AddItem(const FSessionPlayer &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}

// GetSessionPlayers (0x63370): adds what is known of the players to an array. The name is invented.
UBOOL GetSessionPlayers(TArray<FSessionPlayer> &Players)
{
    if (IsInAnyState()) {
        PlayerIterator Player;
        Player.Start();
        while (!Player.IsAtEnd()) {
            FSessionPlayer Known;
            GetPlayer(Player.GetObject(), &Known);
            Players.AddItem(Known);
            Player.Advance(false);
        }
    }
    return 1;
}
