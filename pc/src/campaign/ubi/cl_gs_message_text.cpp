// cl_gs_message_text.cpp -- the messages of the ubi.com services as readable text
#include "cl_message.h"

extern "C" int __cdecl sprintf( char* Text, const char* Format, ... );

// clGSMessage::clGSMessage: a copy that is enciphered with other keys.
clGSMessage::clGSMessage( UbiMessageKeys* InKeys, const clGSMessage& Other )
    : clMessage( InKeys )
{
    MessageKind = Service;
    Type = Other.Type;
    Priority = Other.Priority;
    Sender = Other.Sender;
    Receiver = Other.Receiver;
    if ( Other.Data != 0 ) {
        Data = new clDataList( *Other.Data );
    } else {
        Data = new clDataList;
    }
}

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
    if ( Type == MESSAGE_SUCCESS || Type == MESSAGE_FAILURE ) {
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
    } else if ( Type == MESSAGE_LOBBY ) {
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
        if ( LobbyType == MESSAGE_SUCCESS || LobbyType == MESSAGE_FAILURE ) {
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
