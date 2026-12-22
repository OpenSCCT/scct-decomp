// versus_cl_gs_message_text.cpp -- the messages of the ubi.com services as readable text
#include "versus_cl_message.h"

extern "C" int __cdecl sprintf( char* Text, const char* Format, ... );

// guess: a chain of texts is what the order of the temporaries in Format shows.
inline clDataText& operator<<( clDataText& Output, const char* Text )
{
    Output.append( Text );
    return Output;
}

enum {
    UBI_MESSAGE_ACCEPTED = 0x26,            // guess: both answer another message, whose type is
    UBI_MESSAGE_REFUSED = 0x27,             // the first of their data
    UBI_MESSAGE_LOBBY = 0xd1                // guess: wraps the messages of the lobby
};

// clGSMessage::GetServiceTypeName: a lobby message's type, which has no name, as a number.
void clGSMessage::GetServiceTypeName( unsigned short OfType, char* Name )
{
    sprintf( Name, "%d", OfType );
}

// clGSMessage::Format: adds the type of the message and its data to a text.
void clGSMessage::Format( clDataText& Output )
{
    clDataList* Values = 0;
    char Name[0x80];

    GetTypeName( Type, Name );
    Output << "[" << Name << "] ";
    if ( Type == UBI_MESSAGE_ACCEPTED || Type == UBI_MESSAGE_REFUSED ) {
        unsigned char AnsweredType;
        unsigned short Number;

        if ( !Data->GetBytes( &AnsweredType, 1, 0 ) ) {
            Data->GetNumber( &Number, 0 );
            AnsweredType = (unsigned char)Number;
        }
        GetTypeName( AnsweredType, Name );
        Output << "[ " << Name << " ";
        if ( Data->GetList( &Values, 1 ) ) {
            Values->AppendText( Output );
        }
        Output << "]\n";
    } else if ( Type == UBI_MESSAGE_LOBBY ) {
        bool bFromPlayer = false;
        unsigned short LobbyType;

        Data->GetNumber( &LobbyType, 0 );
        if ( LobbyType == 0 ) {
            char Player[0x10];
            clDataList* Wrapped;

            Data->GetText( Player, 0, sizeof( Player ) );
            Data->GetList( &Wrapped, 1 );
            Wrapped->GetNumber( &LobbyType, 0 );
            Wrapped->GetList( &Values, 1 );
            Output << "[\"" << Player << "\" ";
            bFromPlayer = true;
        } else {
            Data->GetList( &Values, 1 );
        }
        GetServiceTypeName( LobbyType, Name );
        Output << "[ " << Name << " ";
        if ( LobbyType == UBI_MESSAGE_ACCEPTED || LobbyType == UBI_MESSAGE_REFUSED ) {
            unsigned short AnsweredType;
            clDataList* Answer;

            Values->GetNumber( &AnsweredType, 0 );
            GetServiceTypeName( AnsweredType, Name );
            Output << "[ " << Name << " ";
            if ( Values->GetList( &Answer, 1 ) ) {
                Answer->AppendText( Output );
            }
        } else {
            Values->AppendText( Output );
        }
        if ( bFromPlayer ) {
            Output << "] ";
        }
        Output << "]\n";
    } else {
        Data->AppendText( Output );
        Output << "\n";
    }
}
