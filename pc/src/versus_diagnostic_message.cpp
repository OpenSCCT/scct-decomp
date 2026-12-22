// versus_diagnostic_message.cpp -- writes one message of the ubi.com online library as text

#include "versus_diagnostic_log.h"
#include "versus_cldata_list.h"

// The kinds of message told apart here, after the names AppendMessageName prints. guess: 209
// carries the messages of the lobby server.
enum {
    MessageSuccess = 38,
    MessageFail = 39,
    MessageLobby = 209
};

// FAKEMATCH: another function of the original file that the linker dropped. The compiler numbers
// the next function's exception states as it does only after it has compiled a clData destructor.
void EmptyText()
{
    clDataString Name;
}

// DiagnosticLog::AppendMessage: writes a message's kind and content. An answer names the kind it
// answers. A lobby message has a kind of its own inside.
void DiagnosticLog::AppendMessage( clDataText& Text, unsigned char Message, clDataList* Data )
{
    clDataList* Content;
    unsigned short ShortKind; // a message's kind read as a short: the answered or the lobby one
    unsigned char Answered;
    int Kind;

    Text << "[";
    AppendMessageName( Message, Text );
    Text << "] ";
    switch ( Message ) {
    case MessageSuccess:
    case MessageFail:
        if ( !Data->GetBytes( &Answered, 1, 0 ) ) {
            Data->GetShort( &ShortKind, 0 );
            Answered = (unsigned char)ShortKind;
        }
        Text << "[ ";
        AppendMessageName( Answered, Text );
        Text << " ";
        if ( Data->GetList( &Content, 1 ) ) {
            Content->AppendText( Text );
        }
        Text << "]\n";
        break;
    case MessageLobby:
        Data->GetShort( &ShortKind, 0 );
        if ( ShortKind == 0 ) {
            clDataString Name;
            clDataList* Inner;

            Data->GetText( &Name, 0 );
            Data->GetList( &Inner, 1 );
            Inner->GetShort( &ShortKind, 0 );
            Inner->GetList( &Content, 1 );
            Text << "[\"" << Name << "\" ";
        } else if ( !Data->GetList( &Content, 1 ) ) {
            Content = new clDataList;
            Data->push_back( Content );
        }
        Text << "[ ";
        AppendLobbyName( ShortKind, Text );
        Text << ' ';
        Kind = ShortKind;
        if ( Kind >= MessageSuccess && Kind <= MessageFail ) {
            unsigned short LobbyAnswered;
            clDataList* Reason;

            Content->GetShort( &LobbyAnswered, 0 );
            Text << "[ ";
            AppendLobbyName( LobbyAnswered, Text );
            Text << " ";
            if ( Content->GetList( &Reason, 1 ) ) {
                Reason->AppendText( Text );
            }
        } else {
            Content->AppendText( Text );
        }
        Text << "]\n";
        break;
    default:
        Data->AppendText( Text );
        Text << '\n';
        break;
    }
}
