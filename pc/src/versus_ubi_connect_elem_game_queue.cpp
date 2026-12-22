// versus_ubi_connect_elem_game_queue.cpp -- how a ubi.com connection queues the messages of a game
//
// The class names come from the type information of the image. The other names are invented.

#include "versus_ubi_connect_elem.h"

// clConnectElem::QueueGameMessage: a message that may be lost goes as a datagram and takes the
// place of an older one of its kind; the others go over the stream. The message is enciphered
// with the keys of this connection and gets its own back.
bool clConnectElem::QueueGameMessage( clGameMessage* Message )
{
    UbiMessageKeys* MessageKeys = Message->Keys;
    bool bResult = false;
    UbiMessageKeys* ConnectionKeys = Keys;

    Message->Keys = ConnectionKeys;
    if ( Message->Priority & UBI_PRIORITY_REPLACE ) {
        if ( IsDatagramLinkReady() ) {
            clPointerList<clGameMessage*>::iterator Position = Unsent.begin();

            for ( ; Position != Unsent.end(); ++Position ) {
                clGameMessage* Older = *Position;
                bool bSame = Older->Type == Message->Type;

                bSame &= Older->Player == Message->Player;
                bSame &= Older->Bytes[0] == Message->Bytes[0];
                // guess: messages of types 2 and 3 carry two more bytes that tell them apart
                if ( bSame && ( Message->Type == 3 || Message->Type == 2 ) ) {
                    bSame &= Older->Bytes[1] == Message->Bytes[1]
                        && Older->Bytes[2] == Message->Bytes[2];
                }
                if ( bSame ) {
                    Unsent.Erase( Position );
                    break;
                }
            }

            clGameMessage* Copy = new clGameMessage( *Message );

            Unsent.push_back( Copy );
            bResult = true;
        }
    } else {
        Outgoing.Insert( Message->Player, Message );
        bResult = true;
    }
    Message->Keys = MessageKeys;
    return bResult;
}
