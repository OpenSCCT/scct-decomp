// versus_ubi_group_manager.cpp -- the groups a player of the ubi.com library is a member of
//
// The class is not in the program's type information. Its name and the names of its members are
// invented, after what they do.
//
// RemoveMember and RemoveAllMembers, last here, sit between SetMemberReady and Send in the
// program. In front of Join they tell this compiler that clData's constructor throws nothing,
// which then leaves out a state store that Join has. The answer to a failed connection
// (0x252200), also missing here, does not match yet.
#include "versus_ubi_group_manager.h"

extern "C" char* __cdecl strncpy( char* To, const char* From, unsigned int Count );
extern "C" int __cdecl strcmp( const char* A, const char* B );

// UbiGroupManager::UbiGroupManager: keeps the connection, the handler and the player's credentials
UbiGroupManager::UbiGroupManager( UbiConnection* InConnection, clProxyHandler* InHandler,
    const char* InName, const char* InPassword )
{
    Connection = InConnection;
    Handler = InHandler;
    LastMember = 0;
    strncpy( Name, InName, 15 );
    Name[15] = 0;
    strncpy( Password, InPassword, 32 );
    Password[32] = 0;
}

// UbiGroupManager::~UbiGroupManager: closes every group and drops the waiting messages
UbiGroupManager::~UbiGroupManager()
{
    Clear();
}

// UbiGroupManager::OnConnected: marks a group as connected
void UbiGroupManager::OnConnected( unsigned short Group )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found != Groups.end() ) {
        ( *Found ).second.State = 2;
    }
}

// UbiGroupManager::IsConnected: whether any group is connected
bool UbiGroupManager::IsConnected()
{
    for ( UbiGroupMap::iterator It = Groups.begin(); It != Groups.end(); ++It ) {
        if ( ( *It ).second.State == 2 ) {
            return true;
        }
    }
    return false;
}

// UbiGroupManager::FindGroupOf: the group a member is in, or zero
unsigned short UbiGroupManager::FindGroupOf( const char* Name, unsigned short A, unsigned short B )
{
    UbiGroupMap::iterator Group = Groups.begin();

    while ( Group != Groups.end() ) {
        UbiMemberMap::iterator Member = ( *Group ).second.Members.begin();

        while ( Member != ( *Group ).second.Members.end() ) {
            if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.unk_24 == A
                && ( *Member ).second.unk_26 == B ) {
                return ( *Group ).first;
            }
            ++Member;
        }
        ++Group;
    }
    return 0;
}

// UbiGroupManager::FindActiveGroupOf: the same, among connecting and connected groups
unsigned short UbiGroupManager::FindActiveGroupOf( const char* Name, unsigned short A,
    unsigned short B )
{
    UbiGroupMap::iterator Group = Groups.begin();

    while ( Group != Groups.end() ) {
        if ( ( *Group ).second.State == 2 || ( *Group ).second.State == 1 ) {
            UbiMemberMap::iterator Member = ( *Group ).second.Members.begin();

            while ( Member != ( *Group ).second.Members.end() ) {
                if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.unk_24 == A
                    && ( *Member ).second.unk_26 == B ) {
                    return ( *Group ).first;
                }
                ++Member;
            }
        }
        ++Group;
    }
    return 0;
}

// UbiGroupManager::FindMember: a member's number in its group, or zero
unsigned short UbiGroupManager::FindMember( unsigned short Group, const char* Name,
    unsigned short A, unsigned short B )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found != Groups.end() ) {
        UbiMemberMap::iterator Member = ( *Found ).second.Members.begin();

        while ( Member != ( *Found ).second.Members.end() ) {
            if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.unk_24 == A
                && ( *Member ).second.unk_26 == B ) {
                return ( *Member ).first;
            }
            ++Member;
        }
    }
    return 0;
}

// UbiGroupManager::GetOwnName: copies the name of the member that is this player
bool UbiGroupManager::GetOwnName( unsigned short Group, char* Name )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }

    unsigned short OwnMember = ( *Found ).second.OwnMember;
    UbiMemberMap::iterator Own = ( *Found ).second.Members.find( OwnMember );

    if ( Own == ( *Found ).second.Members.end() ) {
        return false;
    }
    strncpy( Name, ( *Own ).second.Name, 0x21 );
    return true;
}

// UbiGroupManager::AddGroup: adds a group, not connected yet, and keeps the numbers in order.
bool UbiGroupManager::AddGroup( unsigned short Group, const char* Name, unsigned short Port )
{
    if ( Groups.find( Group ) != Groups.end() ) {
        return true;
    }

    UbiGroupMap::iterator Position;

    Position = Groups.begin();
    while ( Position != Groups.end() && ( *Position ).first <= Group ) {
        Position++;
    }

    UbiGroup Added;

    strncpy( Added.Name, Name, 0x80 );
    Added.Name[0x80] = 0;
    Added.Port = Port;
    Added.State = 0;
    Added.Connection = new clProxyConnection( Name, Port, Handler, 0, Group );
    Added.Members.clear();
    Groups.insert( Position, UbiGroupMap::value_type( Group, Added ) );
    return true;
}

// UbiGroupManager::RemoveGroup: deletes a group's connection and forgets the group
bool UbiGroupManager::RemoveGroup( unsigned short Group )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }
    if ( ( *Found ).second.Connection != 0 ) {
        delete ( *Found ).second.Connection;
        ( *Found ).second.Connection = 0;
    }
    ( *Found ).second.Members.clear();
    Groups.erase( Found );
    return true;
}

// UbiGroupManager::RemoveAllGroups
bool UbiGroupManager::RemoveAllGroups()
{
    UbiGroupMap::iterator It = Groups.begin();

    while ( It != Groups.end() ) {
        RemoveGroup( ( *It++ ).first );
    }
    Groups.clear();
    return true;
}

// UbiGroupManager::AddMember: gives a new member the next number; false when it is known
// FAKEMATCH: the original compares with Groups.end(), without the cast. With it the compiler
// expands one step more of the insertion, as the program has it.
bool UbiGroupManager::AddMember( unsigned short Group, const char* Name, int, unsigned short A,
    unsigned short B )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == ( (const UbiGroupMap&)Groups ).end() ) {
        return false;
    }
    if ( FindMember( Group, Name, A, B ) != 0 ) {
        return false;
    }

    UbiGroupMember Added;
    unsigned short Member = ++LastMember;

    strncpy( Added.Name, Name, 0x20 );
    Added.Name[0x20] = 0;
    Added.unk_24 = A;
    Added.unk_26 = B;
    Added.bReady = false;
    ( *Found ).second.Members.insert( _STL::pair<const unsigned short, UbiGroupMember>( Member,
        Added ) );
    return true;
}

// UbiGroupManager::IsMemberReady
bool UbiGroupManager::IsMemberReady( const char* Name, unsigned short A, unsigned short B )
{
    unsigned short Group = FindActiveGroupOf( Name, A, B );

    if ( Group == 0 ) {
        return false;
    }

    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }

    unsigned short Member = FindMember( Group, Name, A, B );

    if ( Member == 0 ) {
        return false;
    }

    UbiMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

    if ( Entry == ( *Found ).second.Members.end() ) {
        return false;
    }
    return ( *Entry ).second.bReady;
}

// UbiGroupManager::SetMemberReady
bool UbiGroupManager::SetMemberReady( unsigned short Group, unsigned short Member )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }

    UbiMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

    if ( Entry == ( *Found ).second.Members.end() ) {
        return false;
    }
    ( *Entry ).second.bReady = true;
    return true;
}

// UbiGroupManager::Send: sends a message to the group a member is in
int UbiGroupManager::Send( const char* Name, unsigned short A, unsigned short B,
    unsigned short Type, clDataList* Data )
{
    unsigned short Group = FindActiveGroupOf( Name, A, B );

    if ( Group == 0 ) {
        return 0;
    }

    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return 0;
    }
    return ( *Found ).second.Connection->Request( Type, Data );
}

// UbiGroupManager::Update: runs the connection of a member's group and sends what waits
bool UbiGroupManager::Update( const char* Name, unsigned short A, unsigned short B,
    int Milliseconds )
{
    unsigned short Group = FindActiveGroupOf( Name, A, B );

    if ( Group == 0 ) {
        return false;
    }

    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }
    if ( ( *Found ).second.State == 2 && ( *Found ).second.Connection->bConnected == 0 ) {
        Close( Group );
        RemoveGroup( Group );
        return false;
    }
    if ( Outgoing.size() != 0 ) {
        SendQueued( Group );
    }
    ( *Found ).second.Connection->Tick( Milliseconds );
    return true;
}

// UbiGroupManager::Join: asks for the group a member is in, or reports it when connected
bool UbiGroupManager::Join( const char* Name, unsigned short A, unsigned short B )
{
    unsigned short Group = FindGroupOf( Name, A, B );

    if ( Group == 0 ) {
        QueueJoinRefused( Name, A, B );
        return false;
    }

    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }
    if ( ( *Found ).second.State == 0 ) {
        clDataList Details;
        clDataList Data;

        Details.AddNumber( Group );
        Data.AddNumber( 2 );
        Data.Add( Details );
        if ( !Connection->Send( 0xcc, 1, &Data ) ) {
            return false;
        }
        ( *Found ).second.State = 1;
    }
    ( *Found ).second.OwnMember = FindMember( Group, Name, A, B );
    SetMemberReady( Group, ( *Found ).second.OwnMember );
    if ( ( *Found ).second.State == 2 ) {
        clDataList Details;
        clDataList Reply;
        clDataList Data;

        Details.AddNumber( Group );
        Reply.AddNumber( 0x4d );
        Reply.Add( Details );
        Data.AddNumber( 0x26 );
        Data.Add( Reply );
        Queue( 2, Group, 0xcc, Data );
    }
    return true;
}

// UbiGroupManager::LogOn: sends the player's credentials to a group
bool UbiGroupManager::LogOn( unsigned short Group )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }
    return ( *Found ).second.Connection->Login( Name, Password );
}

// UbiGroupManager::QueueJoinRefused: queues the answer to a join no group fits
bool UbiGroupManager::QueueJoinRefused( const char* Name, unsigned short A, unsigned short B )
{
    clDataList Details;
    clDataList Data;

    Details.Add( Name );
    Details.AddNumber( A );
    Details.AddNumber( B );
    Data.AddNumber( 0xc8 );
    Data.Add( Details );
    Queue( 2, 0, 0xcc, Data );
    return true;
}

// UbiGroupManager::ClearOutgoing
void UbiGroupManager::ClearOutgoing()
{
    UbiGroupMessageList::iterator It = Outgoing.begin();

    while ( It != Outgoing.end() ) {
        delete ( *It )->Data;
        delete *It;
        It = Outgoing.erase( It );
    }
}

// UbiGroupManager::ClearIncoming
void UbiGroupManager::ClearIncoming()
{
    UbiGroupMessageList::iterator It = Incoming.begin();

    while ( It != Incoming.end() ) {
        delete ( *It )->Data;
        delete *It;
        It = Incoming.erase( It );
    }
}

// UbiGroupManager::Queue: queues a copy of a message; bit 1 for received, bit 0 for sending
void UbiGroupManager::Queue( int Flags, unsigned short Group, unsigned short Type,
    const clDataList& Data )
{
    UbiGroupMessage* Message = new UbiGroupMessage;

    clDataList* Copy = new clDataList( Data );

    Message->Group = Group;
    Message->Data = Copy;
    Message->Type = Type;
    if ( Flags & 2 ) {
        Incoming.push_back( Message );
    }
    if ( Flags & 1 ) {
        Outgoing.push_back( Message );
    }
}

// UbiGroupManager::SendQueued: sends the messages that wait for a connected group
bool UbiGroupManager::SendQueued( unsigned short Group )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }
    if ( ( *Found ).second.State != 2 ) {
        return false;
    }

    UbiGroupMessageList::iterator It = Outgoing.begin();

    while ( It != Outgoing.end() ) {
        UbiGroupMessageList::iterator Current = It++;

        if ( ( *Current )->Group == Group ) {
            ( *Found ).second.Connection->Request( ( *Current )->Type, ( *Current )->Data );
            delete ( *Current )->Data;
            delete *Current;
            It = Outgoing.erase( Current );
        }
    }
    return true;
}

// UbiGroupManager::DropIncoming: drops the received messages of a group
void UbiGroupManager::DropIncoming( unsigned short Group )
{
    UbiGroupMessageList::iterator It = Incoming.begin();

    while ( It != Incoming.end() ) {
        if ( ( *It )->Group == Group ) {
            delete ( *It )->Data;
            delete *It;
            It = Incoming.erase( It );
        } else {
            ++It;
        }
    }
}

// UbiGroupManager::TakeMessage: the oldest received message, or null
clGSMessage* UbiGroupManager::TakeMessage()
{
    if ( Incoming.size() != 0 ) {
        UbiGroupMessageList::iterator First = Incoming.begin();
        clGSMessage* Message = new clGSMessage( (unsigned char)( *First )->Type, ( *First )->Data,
            0 );

        delete ( *First )->Data;
        delete *First;
        Incoming.erase( First );
        return Message;
    }
    return 0;
}

// UbiGroupManager::Leave: removes a member and closes the group it leaves empty
void UbiGroupManager::Leave( const char* Name, unsigned short A, unsigned short B )
{
    unsigned short Group = FindActiveGroupOf( Name, A, B );

    if ( Group != 0 ) {
        UbiGroupMap::iterator Found = Groups.find( Group );

        if ( Found != Groups.end() ) {
            unsigned short Member = FindMember( Group, Name, A, B );

            if ( Member != 0 ) {
                RemoveMember( Group, Member, false );
                if ( ( *Found ).second.Members.size() == 0 ) {
                    Close( Group );
                    RemoveGroup( Group );
                }
            }
        }
    }
}

// UbiGroupManager::Close: closes the connection of a connected group
void UbiGroupManager::Close( unsigned short Group )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found != Groups.end() && ( *Found ).second.State == 2 ) {
        RemoveAllMembers( Group, true );
        ( *Found ).second.Connection->Disconnect();
        ( *Found ).second.State = 0;
    }
}

// UbiGroupManager::CloseAll
void UbiGroupManager::CloseAll()
{
    for ( UbiGroupMap::iterator It = Groups.begin(); It != Groups.end(); ++It ) {
        Close( ( *It ).first );
    }
}

// UbiGroupManager::Clear: closes and forgets everything
void UbiGroupManager::Clear()
{
    CloseAll();
    RemoveAllGroups();
    ClearOutgoing();
    ClearIncoming();
}

// UbiGroupManager::RemoveMember: forgets a member and, when asked, queues a notice of it
bool UbiGroupManager::RemoveMember( unsigned short Group, unsigned short Member, bool bNotify )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found != Groups.end() ) {
        UbiMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

        if ( Entry != ( *Found ).second.Members.end() ) {
            if ( bNotify == true && ( *Entry ).second.bReady ) {
                clDataList Details;
                clDataList Data;

                Details.Add( ( *Entry ).second.Name );
                Details.AddNumber( ( *Entry ).second.unk_24 );
                Details.AddNumber( ( *Entry ).second.unk_26 );
                Data.AddNumber( 0xc9 );
                Data.Add( Details );
                Queue( 2, Group, 0xcc, Data );
            }
            ( *Found ).second.Members.erase( Entry );
            return true;
        }
    }
    return false;
}

// UbiGroupManager::RemoveAllMembers: the same for every member of a group
bool UbiGroupManager::RemoveAllMembers( unsigned short Group, bool bNotify )
{
    UbiGroupMap::iterator Found = Groups.find( Group );

    if ( Found == Groups.end() ) {
        return false;
    }

    UbiMemberMap::iterator Entry = ( *Found ).second.Members.begin();

    while ( Entry != ( *Found ).second.Members.end() ) {
        if ( bNotify == true && ( *Entry ).second.bReady ) {
            clDataList Details;
            clDataList Data;

            Details.Add( ( *Entry ).second.Name );
            Details.AddNumber( ( *Entry ).second.unk_24 );
            Details.AddNumber( ( *Entry ).second.unk_26 );
            Data.AddNumber( 0xc9 );
            Data.Add( Details );
            Queue( 2, Group, 0xcc, Data );
        }
        ( *Found ).second.Members.erase( Entry++ );
    }
    return true;
}
