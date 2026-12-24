// diagnostic_log.h -- the log the ubi.com online library writes its messages to
//
// Nothing names this class: it and all its members are named here for what they do.

#ifndef CAMPAIGN_UBI_DIAGNOSTIC_LOG_H
#define CAMPAIGN_UBI_DIAGNOSTIC_LOG_H

#include <stdio.h>

#include "diagnostic_text.h"
#include "../lib/stlport/stlport_tree.h"

// The categories of message to be logged.
typedef _STL::set<int, _STL::less<int>, ExtAlloc::Allocator<int> > LogCategories;

class clDataList;
class clMessage;

// How the log file is opened.
enum {
    AppendToFile = 0,
    BeginFile = 1
};

// The log and its file, which is renamed and begun anew every twelve hours.
class DiagnosticLog {
public:
    bool WriteMessage( int InLevel, const char* Module, const char* DefaultModule,
        const char* Source, clMessage* Message );
    void AppendMessage( DiagnosticText& Text, unsigned char Message, clDataList* Data );
    void AppendMessageName( unsigned char Message, DiagnosticText& Text );
    void AppendLobbyName( unsigned short Message, DiagnosticText& Text );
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
