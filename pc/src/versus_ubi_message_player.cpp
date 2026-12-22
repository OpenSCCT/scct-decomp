// versus_ubi_message_player.cpp -- the receiver of a game's message

#include "versus_cl_message.h"

// UbiMessageHeader::SetPlayer: a game's message has the player's number in place of the addresses.
void __stdcall UbiMessageHeader::SetPlayer( UbiMessageHeader* Header, unsigned short Player )
{
    *(unsigned short*)&Header->Addresses = Player;
}
