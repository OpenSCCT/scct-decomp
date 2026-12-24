// lobby_room_entry.cpp -- the lobby client of the ubi.com library: entering a room
//
// The names are invented, see ubi/lobby_events.h.

#include "lobby_events.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

// NewBlock: a block of zeros with room for a terminator.
inline char* NewBlock( int Size )
{
    char* Block = (char*)UbiAllocate( Size + 1 );

    memset( Block, 0, Size + 1 );
    return Block;
}

// FAKEMATCH: the originals are earlier functions of the lobby client that own clDataLists and
// clDataBins. The compiler keeps more exception states until it has compiled the constructors and
// destructors they call. These empty ones take that place, with enough objects that the calls are
// not expanded.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
    clDataList Third;
    clDataList Fourth;
    clDataList Fifth;
    clDataList Sixth;
}

void UseDataBins()
{
    clDataBin First;
    clDataBin Second;
}

// LobbyClient::OnGroupInfo: the client entered a room. Tells about the room, the rooms in it and
// the groups in it, as far as the message has them.
bool LobbyClient::OnGroupInfo()
{
    clDataList Values;
    clDataList Details;
    clDataList Players;
    clDataList Item;
    char* Info = 0;
    int Port = 0;
    clDataBin Bytes;
    unsigned short PlayerFlags = 0;
    int ServerId = Message->ServerId;
    unsigned short Type;
    unsigned short AnsweredKind;
    int Parts;
    int GroupId;

    WaitFor( LOBBY_GROUP_INFO );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != LOBBY_GROUP_INFO ) {
        return false;
    }
    ReadJoined( &Parts, &AnsweredKind, &GroupId );

    short Kind;
    char Name[0x21];
    int ParentId;
    int Flags;
    short unk_a6;
    char Host[0x10];
    char unk_a8[0x84];
    char unk_a9[0x64];
    char Version[0x21];
    char Game[0x21];
    char Address[0x81];
    char LocalAddress[0x81];
    unsigned int LobbyMaxPlayers;
    unsigned int LobbyNumPlayers;
    unsigned int MaxPlayers;
    unsigned int NumPlayers;
    unsigned int MaxVisitors;
    unsigned int NumVisitors;
    int InfoSize;
    int AddedId;
    clDataList* Members;
    int Index;

    if ( ( Parts & 0x40 ) && Values.GetList( &Details, 2 ) ) {
        InfoSize = GetBlockSize( &Details );
        if ( InfoSize != 0 ) {
            Info = NewBlock( InfoSize );
        }
        if ( AnsweredKind == 0 && EnterRoom( &Details, &Kind, Name, &GroupId, &ServerId, &ParentId,
                &Flags, &unk_a6, Host, unk_a8, unk_a9, Info, InfoSize, &LobbyMaxPlayers,
                &LobbyNumPlayers, &Port ) ) {
            Callbacks->OnLobbyInfo( Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6, Host,
                unk_a8, unk_a9, Info, InfoSize, LobbyMaxPlayers, LobbyNumPlayers, Port );
        } else if ( EnterRoom( &Details, &Kind, Name, &GroupId, &ServerId, &ParentId, &Flags,
                &unk_a6, Host, unk_a8, unk_a9, Version, Game, Info, InfoSize, &MaxPlayers,
                &NumPlayers, &MaxVisitors, &NumVisitors, Address, LocalAddress, &Port ) ) {
            Callbacks->OnRoomInfo( Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6, Host,
                unk_a8, unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers, MaxVisitors,
                NumVisitors, Address, LocalAddress, Port );
        }
        if ( Info != 0 ) {
            UbiRelease( Info );
            Info = 0;
        }
    }
    if ( ( Parts & 0x100 ) && Values.GetList( &Members, 3 ) ) {
        Index = 0;

        bool bMore = Members->GetList( &Item, Index++ );

        while ( bMore ) {
            InfoSize = GetBlockSize( &Item );
            if ( InfoSize != 0 ) {
                Info = NewBlock( InfoSize );
            }
            Item.GetNumber( &AnsweredKind, 0 );
            if ( AnsweredKind == 0 && EnterRoom( &Item, &Kind, Name, &AddedId, &ServerId, &ParentId,
                    &Flags, &unk_a6, Host, unk_a8, unk_a9, Info, InfoSize, &LobbyMaxPlayers,
                    &LobbyNumPlayers, &Port ) ) {
                Callbacks->OnLobbyAdded( Kind, Name, AddedId, ServerId, ParentId, Flags, unk_a6,
                    Host, unk_a8, unk_a9, Info, InfoSize, LobbyMaxPlayers, LobbyNumPlayers, Port );
            } else if ( EnterRoom( &Item, &Kind, Name, &AddedId, &ServerId, &ParentId, &Flags,
                    &unk_a6, Host, unk_a8, unk_a9, Version, Game, Info, InfoSize, &MaxPlayers,
                    &NumPlayers, &MaxVisitors, &NumVisitors, Address, LocalAddress, &Port ) ) {
                Callbacks->OnRoomAdded( Kind, Name, AddedId, ServerId, ParentId, Flags, unk_a6,
                    Host, unk_a8, unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers,
                    MaxVisitors, NumVisitors, Address, LocalAddress, Port );
            }
            if ( Info != 0 ) {
                UbiRelease( Info );
                Info = 0;
            }
            bMore = Members->GetList( &Item, Index++ );
        }
    }
    if ( ( Parts & 0x80 ) && Values.GetList( &Players, 4 ) ) {
        char PlayerName[0x21];
        unsigned char Flag;
        bool bFlag;
        unsigned short unk_a7;

        Index = 0;

        bool bMore = Players.GetList( &Item, Index++ );

        while ( bMore ) {
            if ( !Item.GetText( PlayerName, 0 ) ) {
                return false;
            }
            if ( !Item.GetNumber( &Flag, 1 ) ) {
                return false;
            }
            bFlag = Flag != 0;
            if ( !Item.GetText( Address, 2 ) ) {
                return false;
            }
            if ( !Item.GetText( LocalAddress, 3 ) ) {
                return false;
            }
            if ( !Item.GetBinary( &Bytes, 4 ) ) {
                return false;
            }

            char* PlayerInfo;
            int PlayerInfoSize = Bytes.size();

            if ( PlayerInfoSize != 0 ) {
                PlayerInfo = (char*)UbiAllocate( PlayerInfoSize + 1 );
                _STL::copy( Bytes.begin(), Bytes.end(), PlayerInfo );
                PlayerInfo[PlayerInfoSize] = 0;
            } else {
                PlayerInfo = 0;
            }
            if ( !Item.GetList( &Members, 5 ) ) {
                return false;
            }
            if ( !Item.GetNumber( &unk_a7, 6 ) ) {
                unk_a7 = 0xffff;
            }
            if ( !Item.GetNumber( &PlayerFlags, 7 ) ) {
                return false;
            }

            int GroupIdsSize = ( Members->size() + 1 ) * sizeof( int );
            int* GroupIds = 0;
            int Count = 1;

            if ( GroupIdsSize != 0 ) {
                GroupIds = (int*)UbiAllocate( GroupIdsSize );
                GroupIds[0] = GroupId;
                while ( Members->GetNumber( &GroupIds[Count], Count - 1 ) ) {
                    Count++;
                }
            }
            Callbacks->OnPlayerJoined( PlayerName, bFlag, GroupIds, Count, ServerId, Address,
                LocalAddress, unk_a7, PlayerInfo, PlayerInfoSize, false, PlayerFlags );
            UbiRelease( PlayerInfo );
            UbiRelease( GroupIds );
            bMore = Players.GetList( &Item, Index++ );
        }
    }
    return true;
}

// LobbyClient::OnFinishMatch
bool LobbyClient::OnFinishMatch()
{
    unsigned short Result;
    clDataList* Values;
    clDataList* Answer;
    int First;
    int Second;

    WaitFor( LOBBY_FINISH_MATCH );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Result, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetList( &Answer, 1 ) ) {
        return false;
    }
    switch ( Result ) {
    case MESSAGE_FAILURE:
        if ( !Answer->GetNumber( &First, 0 ) ) {
            return false;
        }
        if ( !Answer->GetNumber( &Second, 1 ) ) {
            return false;
        }
        break;
    case MESSAGE_SUCCESS:
        First = 0;
        if ( !Answer->GetNumber( &Second, 0 ) ) {
            return false;
        }
        break;
    default:
        return false;
    }
Callbacks->OnFinishMatch( Result, First, Second, Message->ServerId );
    return true;
}
