// versus_ubi_lobby_room_entry.cpp -- the lobby client of the ubi.com library: entering a room
//
// The names are invented, see versus_ubi_lobby_events.h. The list's begin and the two helpers
// under copy and distance are calls in the image, so they are only declared here. The layers of
// copy follow STLport 4.5; their names are invented where they differ from its own.

#include "versus_ubi_string.h"

class clData;

namespace _STL {
    typedef list<clData*, ExtAlloc::Allocator<clData*> > DataPointers;

    template <>
    DataPointers::const_iterator DataPointers::begin() const;

    // iterator_category: the tag of a list's iterator.
    template <class I>
    inline bidirectional_iterator_tag iterator_category( const I& )
    {
        return bidirectional_iterator_tag();
    }

    template <class I>
    int __cdecl distance( const I& First, const I& Last, const bidirectional_iterator_tag& );

    // distance: how many elements a range of the list has.
    inline int distance( const DataPointers::const_iterator& First,
        const DataPointers::const_iterator& Last )
    {
        return distance( First, Last, iterator_category( First ) );
    }

    // PlainData: the tag that says a type may be copied as memory.
    template <class T>
    struct PlainData {
        static true_type Tag()
        {
            return true_type();
        }
    };

    template <class T>
    inline PlainData<T> IsPlainData( T* )
    {
        return PlainData<T>();
    }

    template <class T>
    inline T* value_type( const T* )
    {
        return (T*)0;
    }

    // BothPointers: the tag that says both iterators of a copy are pointers.
    struct BothPointers {
        static true_type Answer()
        {
            return true_type();
        }
    };

    void* __stdcall copy_bytes( const void* First, const void* Last, void* Result );

    template <class I, class O>
    inline O copy_pointers( I First, I Last, O Result, const true_type& )
    {
        return (O)copy_bytes( First, Last, Result );
    }

    template <class I, class O>
    inline O copy_aux( I First, I Last, O Result, const true_type& )
    {
        return copy_pointers( First, Last, Result, IsPlainData( value_type( Result ) ).Tag() );
    }

    // copy: copies a range and gives the end of the copy.
    template <class I, class O>
    inline O copy( I First, I Last, O Result )
    {
        return copy_aux( First, Last, Result, BothPointers::Answer() );
    }
}

#include "versus_ubi_lobby_events.h"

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
// not expanded. No unit is recorded from them.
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

// LobbyClient::OnMessage35: the client entered a room. Tells about the room, the rooms in it and
// the groups in it, as far as the message has them.
bool LobbyClient::OnMessage35()
{
    clDataList Values;
    clDataList Details;
    clDataList Groups;
    clDataList Item;
    char* Block = 0;
    int unk_18 = 0;
    clDataBin Bytes;
    unsigned short unk_ec = 0;
    int ServerId = Message->ServerId;
    unsigned short Type;
    unsigned short AnsweredKind;
    int Parts;
    int RoomId;

    WaitFor( 0x35 );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x35 ) {
        return false;
    }
    ReadJoined( &Parts, &AnsweredKind, &RoomId );

    unsigned short Kind;
    char Name[0x21];
    int unk_28;
    int unk_1c;
    unsigned short unk_30;
    char Address[0x10];
    char unk_204[0x84];
    char unk_17c[0x64];
    char unk_158[0x21];
    char unk_134[0x21];
    char unk_288[0x81];
    char unk_30c[0x81];
    int unk_7c;
    int unk_78;
    int unk_74;
    int unk_6c;
    int unk_68;
    int unk_60;
    int BlockSize;
    int ChildId;
    clDataList* Members;
    int Index;

    if ( ( Parts & 0x40 ) && Values.GetList( &Details, 2 ) ) {
        BlockSize = GetBlockSize( &Details );
        if ( BlockSize != 0 ) {
            Block = NewBlock( BlockSize );
        }
        if ( AnsweredKind == 0
            && EnterRoom( &Details, &Kind, Name, &RoomId, &ServerId, &unk_28, &unk_1c, &unk_30,
                Address, unk_204, unk_17c, Block, BlockSize, &unk_7c, &unk_78, &unk_18 ) ) {
            Callbacks->OnRoom( Kind, Name, RoomId, ServerId, unk_28, unk_1c, unk_30, Address,
                unk_204, unk_17c, Block, BlockSize, unk_7c, unk_78, unk_18 );
        } else if ( EnterRoom( &Details, &Kind, Name, &RoomId, &ServerId, &unk_28, &unk_1c,
                        &unk_30, Address, unk_204, unk_17c, unk_158, unk_134, Block, BlockSize,
                        &unk_74, &unk_6c, &unk_68, &unk_60, unk_288, unk_30c, &unk_18 ) ) {
            Callbacks->OnRoomEx( Kind, Name, RoomId, ServerId, unk_28, unk_1c, unk_30, Address,
                unk_204, unk_17c, unk_158, unk_134, Block, BlockSize, unk_74, unk_6c, unk_68,
                unk_60, unk_288, unk_30c, unk_18 );
        }
        if ( Block != 0 ) {
            UbiRelease( Block );
            Block = 0;
        }
    }
    if ( ( Parts & 0x100 ) && Values.GetList( &Members, 3 ) ) {
        Index = 0;

        bool bFound = Members->GetList( &Item, Index++ );

        while ( bFound ) {
            BlockSize = GetBlockSize( &Item );
            if ( BlockSize != 0 ) {
                Block = NewBlock( BlockSize );
            }
            Item.GetNumber( &AnsweredKind, 0 );
            if ( AnsweredKind == 0
                && EnterRoom( &Item, &Kind, Name, &ChildId, &ServerId, &unk_28, &unk_1c, &unk_30,
                    Address, unk_204, unk_17c, Block, BlockSize, &unk_7c, &unk_78, &unk_18 ) ) {
                Callbacks->OnChildRoom( Kind, Name, ChildId, ServerId, unk_28, unk_1c, unk_30,
                    Address, unk_204, unk_17c, Block, BlockSize, unk_7c, unk_78, unk_18 );
            } else if ( EnterRoom( &Item, &Kind, Name, &ChildId, &ServerId, &unk_28, &unk_1c,
                            &unk_30, Address, unk_204, unk_17c, unk_158, unk_134, Block,
                            BlockSize, &unk_74, &unk_6c, &unk_68, &unk_60, unk_288, unk_30c,
                            &unk_18 ) ) {
                Callbacks->OnChildRoomEx( Kind, Name, ChildId, ServerId, unk_28, unk_1c, unk_30,
                    Address, unk_204, unk_17c, unk_158, unk_134, Block, BlockSize, unk_74, unk_6c,
                    unk_68, unk_60, unk_288, unk_30c, unk_18 );
            }
            if ( Block != 0 ) {
                UbiRelease( Block );
                Block = 0;
            }
            bFound = Members->GetList( &Item, Index++ );
        }
    }
    if ( ( Parts & 0x80 ) && Values.GetList( &Groups, 4 ) ) {
        char GroupName[0x21];
        unsigned char Flag;
        bool bFlag;
        unsigned short unk_e4;

        Index = 0;

        bool bGroup = Groups.GetList( &Item, Index++ );

        while ( bGroup ) {
            if ( !Item.GetText( GroupName, 0 ) ) {
                return false;
            }
            if ( !Item.GetNumber( &Flag, 1 ) ) {
                return false;
            }
            bFlag = Flag != 0;
            if ( !Item.GetText( unk_288, 2 ) ) {
                return false;
            }
            if ( !Item.GetText( unk_30c, 3 ) ) {
                return false;
            }
            if ( !Item.GetBinary( &Bytes, 4 ) ) {
                return false;
            }

            char* Data;
            int DataSize = Bytes.size();

            if ( DataSize != 0 ) {
                Data = (char*)UbiAllocate( DataSize + 1 );
                _STL::copy( Bytes.begin(), Bytes.end(), Data );
                Data[DataSize] = 0;
            } else {
                Data = 0;
            }
            if ( !Item.GetList( &Members, 5 ) ) {
                return false;
            }
            if ( !Item.GetNumber( &unk_e4, 6 ) ) {
                unk_e4 = 0xffff;
            }
            if ( !Item.GetNumber( &unk_ec, 7 ) ) {
                return false;
            }

            int RoomsSize = ( Members->size() + 1 ) * sizeof( int );
            int* Rooms = 0;
            int Count = 1;

            if ( RoomsSize != 0 ) {
                Rooms = (int*)UbiAllocate( RoomsSize );
                Rooms[0] = RoomId;
                while ( Members->GetNumber( &Rooms[Count], Count - 1 ) ) {
                    Count++;
                }
            }
            Callbacks->OnGroup( GroupName, bFlag, Rooms, Count, ServerId, unk_288, unk_30c,
                unk_e4, Data, DataSize, false, unk_ec );
            UbiRelease( Data );
            UbiRelease( Rooms );
            bGroup = Groups.GetList( &Item, Index++ );
        }
    }
    return true;
}

// LobbyClient::OnMessage2d
bool LobbyClient::OnMessage2d()
{
    unsigned short Result;
    clDataList* Values;
    clDataList* Answer;
    int First;
    int Second;

    WaitFor( 0x2d );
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
Callbacks->OnAnswer2d( Result, First, Second, Message->ServerId );
    return true;
}
