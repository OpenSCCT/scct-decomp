// versus_ubi_message_log.cpp -- writes a message to the log of the ubi.com online library

#include "versus_diagnostic_log.h"

enum {
    LobbyMessage = 0xd1
};

// guess: the parameters of a message, a list that holds texts and further lists. Its functions
// are recorded by address; the names are invented.
class MessageParameters {
public:
    bool GetShort( unsigned short* Value, int Index );
    bool GetList( MessageParameters** List, int Index );
};

// The type information of the image names the two message classes. Their members are invented.
class clMessage {
public:
    virtual ~clMessage();
    virtual void VirtualSlot1();
    virtual void AppendText( clDataText& Text );

    unsigned char unk_04[8];
    bool bInternal;
    unsigned char Type;
    unsigned char unk_0e[2];
    unsigned int unk_10;
    MessageParameters* Parameters;
};

class clGSMessage : public clMessage {
};

// The log, with the functions that write a whole message. The names are invented.
class MessageLog : public DiagnosticLog {
public:
    bool WriteMessage( int InLevel, const char* Module, const char* DefaultModule,
        const char* Source, clMessage* Message );
    void AppendMessage( clDataText& Text, unsigned char Type, MessageParameters* Parameters );
};

// MessageLog::WriteMessage: writes a message, if its level and its category are logged.
bool MessageLog::WriteMessage( int InLevel, const char* Module, const char* DefaultModule,
    const char* Source, clMessage* Message )
{
    clDataText Text;

    if ( InLevel < Level ) {
        return false;
    }
    if ( !IsLogged( Message->Type ) ) {
        return true;
    }
    if ( Message->Type == LobbyMessage && !Message->bInternal ) {
        unsigned short LobbyType;

        if ( !Message->Parameters->GetShort( &LobbyType, 0 ) ) {
            MessageParameters* List;

            if ( !Message->Parameters->GetList( &List, 1 ) ) {
                return false;
            }
            List->GetShort( &LobbyType, 0 );
        }
        if ( !IsLogged( LobbyType ) ) {
            return true;
        }
    }

    char Time[128];

    if ( *Module == 0 ) {
        Module = DefaultModule;
    }
    Text << FormatTime( Time ) << " [" << Source << "] [" << Module << "] ";

    clGSMessage* GSMessage = dynamic_cast<clGSMessage*>( Message );

    if ( GSMessage != 0 ) {
        AppendMessage( Text, Message->Type, GSMessage->Parameters );
    } else {
        Message->AppendText( Text );
    }
    Rotate();
    if ( File != 0 ) {
        if ( fprintf( File, "%s", Text.c_str() ) == 0 ) {
            Open( 0 );
        } else {
            fflush( File );
        }
    }
    if ( bPrint ) {
        printf( "%s", Text.c_str() );
    }
    return true;
}
