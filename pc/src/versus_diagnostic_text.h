// versus_diagnostic_text.h -- the text the ubi.com online library builds its log lines in

#ifndef VERSUS_DIAGNOSTIC_TEXT_H
#define VERSUS_DIAGNOSTIC_TEXT_H

#include <stdio.h>

#include "versus_ubi_data_list.h"

// DiagnosticText: the library's text with members that add to its end. The name is invented.
// guess: its constructor and destructor stand in another file. The program calls them where it
// expands those of clDataText.
class DiagnosticText : public clDataText {
public:
    DiagnosticText();
    ~DiagnosticText();

    DiagnosticText& operator<<( const char* Text )
    {
        append( Text );
        return *this;
    }

    DiagnosticText& operator<<( char Value )
    {
        push_back( Value );
        return *this;
    }

    DiagnosticText& operator<<( short Value )
    {
        return *this << (int)Value;
    }

    DiagnosticText& operator<<( int Value )
    {
        char Digits[32];

        sprintf( Digits, "%d", Value );
        append( Digits );
        return *this;
    }

    DiagnosticText& operator<<( unsigned int Value )
    {
        char Digits[32];

        sprintf( Digits, "%u", Value );
        append( Digits );
        return *this;
    }
};

#endif
