// versus_diagnostic_log.h -- the log the ubi.com online library writes its messages to
//
// Nothing names this class: it and all its members are named here for what they do.

#ifndef VERSUS_DIAGNOSTIC_LOG_H
#define VERSUS_DIAGNOSTIC_LOG_H

#include <stdio.h>

#include "versus_diagnostic_text.h"

// The categories of message to be logged: the library's ordered set of int.
class LogCategories {
public:
    struct Node {
        int Color;
        Node* Parent;
        Node* Left;
        Node* Right;
        int Value;
    };

    struct iterator {
        iterator( Node* InPosition )
            : Position( InPosition )
        {
        }

        bool operator==( const iterator& Other ) const
        {
            return Position == Other.Position;
        }

        bool operator!=( const iterator& Other ) const
        {
            return Position != Other.Position;
        }

        Node* Position;
    };

    size_t size() const
    {
        return Count;
    }

    iterator end() const
    {
        return Header;
    }

    iterator find( const int& Value ) const
    {
        return find_node( Value );
    }

private:
    Node* find_node( const int& Value ) const
    {
        Node* Found = Header;
        Node* Current = Header->Parent;

        while ( Current != 0 ) {
            if ( !( Current->Value < Value ) ) {
                Found = Current;
                Current = Current->Left;
            } else {
                Current = Current->Right;
            }
        }
        if ( Found == Header || Value < Found->Value ) {
            Found = Header;
        }
        return Found;
    }

    Node* Header;
    size_t Count;
    int unk_8;
};

class clDataList;

// How the log file is opened.
enum {
    AppendToFile = 0,
    BeginFile = 1
};

// The log and its file, which is renamed and begun anew every twelve hours.
class DiagnosticLog {
public:
    void AppendMessage( clDataText& Text, unsigned char Message, clDataList* Data );
    void AppendMessageName( unsigned char Message, clDataText& Text );
    void AppendLobbyName( unsigned short Message, clDataText& Text );
    char* FormatTime( char* Text );
    bool IsLogged( int Category );
    void Open( unsigned char Mode );
    void Rotate();
    bool Write( int InLevel, const char* Module, const char* DefaultModule, const char* Source,
        const char* Text );

    // guess: whether every line goes to the console as well.
    bool IsPrinted() const
    {
        return bPrint;
    }

    int unk_0;
    char FileName[256];
    unsigned int NextRotation;
    LogCategories Categories;
    int unk_114;
    int Level;
    int unk_11c;
    FILE* File;
    bool bPrint;
};

// The empty text that stands for "no file".
extern const char EmptyFileName[];

#endif
