// versus_import_msvcr70.cpp -- calls into the C runtime DLL that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport). The runtime's own headers
// declare it so when the source is compiled without /MD, as the libraries in retail were.

#include <ctype.h>
#include <exception>
#include <float.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <typeinfo>

typedef void ( __cdecl *PVFV )();

// Functions of the runtime's start code and compiler support, which no header declares.
extern "C" {
void __cdecl _amsg_exit( int Message );
void __cdecl _initterm( PVFV *First, PVFV *Last );
int __cdecl _XcptFilter( unsigned long Code, void *Pointers );
long __cdecl _ftol();
PVFV __cdecl __dllonexit( PVFV Function, PVFV **First, PVFV **Last );
void __cdecl __security_error_handler( int Code, void *Data );
}

// These calls pass their arguments on the floating-point stack, to the _CI functions, when the source is
// compiled without optimization and with intrinsic functions.
#pragma intrinsic( acos, asin, fmod, log, pow )

// A pure virtual function: the table's slot holds _purecall.
class AbstractBase {
public:
    AbstractBase();
    virtual void Run() = 0;
};

class ConcreteDerived : public AbstractBase {
public:
    virtual void Run();
};

// AbstractBase::AbstractBase: stores the table with the pure virtual function.
AbstractBase::AbstractBase()
{
}

// Driver_Memory: scaffolding for the link.
void Driver_Memory( char *Text, const wchar_t *Wide )
{
    void *Block = calloc( 1, 2 );

    Block = realloc( Block, 3 );
    memmove( Block, Text, 2 );
    memset( Block, 1, 3 );
    free( Block );
    strncpy( Text, _strdup( Text ), wcslen( Wide ) );
    strtok( Text, Text );
}

// Driver_Characters: scaffolding for the link.
int Driver_Characters( int Character, char *Text )
{
    if ( isalnum( Character ) || isalpha( Character ) || isdigit( Character ) || isspace( Character ) ) {
        return toupper( Character );
    }
    srand( atoi( Text ) );
    return rand() + strtol( Text, &Text, 10 );
}

// Driver_Numbers: scaffolding for the link.
double Driver_Numbers( double Value, double Other )
{
    _controlfp( 0, 0 );
    if ( !_finite( Value ) ) {
        return _j1( floor( Value ) );
    }
    return ( acos( Value ) + asin( Other ) + log( Value ) + pow( Value, Other ) + fmod( Other, Value ) );
}

// Driver_Files: scaffolding for the link.
void Driver_Files( char *Text, wchar_t *Wide, char *Arguments )
{
    FILE *File = fopen( Text, Text );

    fread( Text, 1, 2, File );
    fputc( 1, File );
    fprintf( File, Text );
    fflush( File );
    fclose( File );
    printf( Text );
    sprintf( Text, Text );
    swprintf( Wide, Wide );
    sscanf( Text, Text );
    _snprintf( Text, 1, Text );
    _vsnprintf( Text, 1, Text, Arguments );
    remove( Text );
    rename( Text, Text );
    setlocale( 1, Text );
}

// Driver_Convert: scaffolding for the link. VC6 converts to an integer with _ftol; VC7.0 has a newer function.
long Driver_Convert()
{
    return _ftol();
}

// Driver_Time: scaffolding for the link.
double Driver_Time( time_t *Time )
{
    gmtime( Time );
    return difftime( time( Time ), 0 );
}

// Driver_Program: scaffolding for the link.
void Driver_Program( PVFV *First, PVFV *Last, void *Data )
{
    _initterm( First, Last );
    __dllonexit( *First, &First, &Last );
    __security_error_handler( 1, Data );
    _amsg_exit( 1 );
    terminate();
}

// Driver_Exit: scaffolding for the link.
void Driver_Exit()
{
    exit( 1 );
}

// Driver_Fault: scaffolding for the link.
int Driver_Fault( int *Pointer )
{
    __try {
        return *Pointer;
    } __except ( _XcptFilter( 1, Pointer ) ) {
        return 0;
    }
}

// Driver_Throw: scaffolding for the link.
void Driver_Throw()
{
    exception Error;

    throw Error;
}

// Driver_TypeInfo: scaffolding for the link.
void Driver_TypeInfo( type_info *Info )
{
    Info->type_info::~type_info();
}

// Driver_Cast: scaffolding for the link.
ConcreteDerived *Driver_Cast( AbstractBase *Base )
{
    return dynamic_cast<ConcreteDerived *>( Base );
}
