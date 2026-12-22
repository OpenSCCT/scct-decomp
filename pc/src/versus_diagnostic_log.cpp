// versus_diagnostic_log.cpp -- the log file of the ubi.com online library

#include <time.h>

#include "versus_diagnostic_log.h"

enum {
    KeptFiles = 5,
    RotationSeconds = 12 * 60 * 60
};

extern const char EmptyFileName[];

// DiagnosticLog::FormatTime: writes the date and time of day in Greenwich.
char* DiagnosticLog::FormatTime( char* Text )
{
    time_t Now = time( 0 );
    struct tm* Date = gmtime( &Now );

    sprintf( Text, "[%.2d/%.2d/%.2d, %.2d:%.2d:%.2d]", Date->tm_mday, Date->tm_mon + 1,
        Date->tm_year + 1900, Date->tm_hour, Date->tm_min, Date->tm_sec );
    return Text;
}

// DiagnosticLog::Write: writes one line, if it is important enough, to the file and the console.
bool DiagnosticLog::Write( int InLevel, const char* Module, const char* DefaultModule,
    const char* Source, const char* Text )
{
    clDataText Line;
    char Time[128];

    if ( InLevel < Level ) {
        return false;
    }
    if ( *Module == 0 ) {
        Module = DefaultModule;
    }
    Line << FormatTime( Time ) << " " << "[" << Source << "] [" << Module << "] [" << Text << "]\n";
    Rotate();
    if ( File ) {
        if ( fprintf( File, "%s", Line.c_str() ) == 0 ) {
            Open( AppendToFile );
        } else {
            fflush( File );
        }
    }
    if ( IsPrinted() ) {
        printf( "%s", Line.c_str() );
    }
    return true;
}

// DiagnosticLog::IsLogged: every category is logged when none was asked for.
bool DiagnosticLog::IsLogged( int Category )
{
    if ( Categories.size() == 0 ) {
        return true;
    }
    if ( Categories.find( Category ) != Categories.end() ) {
        return true;
    }
    return false;
}

// DiagnosticLog::Open: opens the file to add to it or to begin it anew.
void DiagnosticLog::Open( unsigned char Mode )
{
    if ( File ) {
        fclose( File );
        File = 0;
    }
    if ( strcmp( FileName, EmptyFileName ) != 0 ) {
        switch ( Mode ) {
        case AppendToFile:
            File = fopen( FileName, "a" );
            break;
        case BeginFile:
            File = fopen( FileName, "w" );
            break;
        }
    }
}

// DiagnosticLog::Rotate: twice a day keeps the file under a number and begins a new one.
void DiagnosticLog::Rotate()
{
    if ( (unsigned int)time( 0 ) > NextRotation ) {
        if ( strcmp( FileName, EmptyFileName ) != 0 ) {
            char From[256];
            char Oldest[256];
            char To[256];

            if ( File ) {
                fclose( File );
                File = 0;
            }
            sprintf( Oldest, "%s.%i", FileName, KeptFiles );
            remove( Oldest );
            for ( int Index = KeptFiles - 1; Index >= 0; --Index ) {
                sprintf( To, "%s.%i", FileName, Index + 1 );
                if ( Index == 0 ) {
                    if ( File ) {
                        fclose( File );
                    }
                    strncpy( From, FileName, sizeof( From ) );
                    if ( From[sizeof( From ) - 1] ) {
                        From[sizeof( From ) - 1] = 0;
                    }
                } else {
                    sprintf( From, "%s.%i", FileName, Index );
                }
                rename( From, To );
            }
        }
        Open( AppendToFile );
        NextRotation = time( 0 ) + RotationSeconds;
    }
}
