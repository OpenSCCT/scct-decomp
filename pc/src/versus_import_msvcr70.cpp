// versus_import_msvcr70.cpp -- calls into the C runtime DLL that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

typedef unsigned int size_t;
typedef void ( __cdecl *PVFV )();
struct FILE;
struct tm;

extern "C" {
// memory and strings
void * __cdecl calloc( size_t Count, size_t Size );
void * __cdecl realloc( void *Block, size_t Size );
void __cdecl free( void *Block );
void * __cdecl memmove( void *To, const void *From, size_t Size );
void * __cdecl memset( void *To, int Value, size_t Size );
char * __cdecl _strdup( const char *Text );
char * __cdecl strncpy( char *To, const char *From, size_t Count );
char * __cdecl strtok( char *Text, const char *Delimiters );
size_t __cdecl wcslen( const unsigned short *Text );

// characters and numbers
int __cdecl isalnum( int Character );
int __cdecl isalpha( int Character );
int __cdecl isdigit( int Character );
int __cdecl isspace( int Character );
int __cdecl toupper( int Character );
int __cdecl atoi( const char *Text );
long __cdecl strtol( const char *Text, char **End, int Radix );
void __cdecl srand( unsigned int Seed );
int __cdecl rand();
int __cdecl _finite( double Value );
double __cdecl _j1( double Value );
double __cdecl floor( double Value );
double __cdecl acos( double Value );
double __cdecl asin( double Value );
double __cdecl fmod( double Value, double Divisor );
double __cdecl log( double Value );
double __cdecl pow( double Base, double Exponent );
unsigned int __cdecl _controlfp( unsigned int Value, unsigned int Mask );

// files, text output and time
FILE * __cdecl fopen( const char *Name, const char *Mode );
int __cdecl fclose( FILE *File );
int __cdecl fflush( FILE *File );
size_t __cdecl fread( void *Buffer, size_t Size, size_t Count, FILE *File );
int __cdecl fputc( int Character, FILE *File );
int __cdecl fprintf( FILE *File, const char *Format, ... );
int __cdecl printf( const char *Format, ... );
int __cdecl sprintf( char *Buffer, const char *Format, ... );
int __cdecl swprintf( unsigned short *Buffer, const unsigned short *Format, ... );
int __cdecl sscanf( const char *Text, const char *Format, ... );
int __cdecl _snprintf( char *Buffer, size_t Count, const char *Format, ... );
int __cdecl _vsnprintf( char *Buffer, size_t Count, const char *Format, char *Arguments );
int __cdecl remove( const char *Name );
int __cdecl rename( const char *From, const char *To );
char * __cdecl setlocale( int Category, const char *Locale );
long __cdecl time( long *Time );
double __cdecl difftime( long End, long Start );
tm * __cdecl gmtime( const long *Time );

// start, end and faults of a program
void __cdecl exit( int Code );
void __cdecl _amsg_exit( int Message );
void __cdecl _initterm( PVFV *First, PVFV *Last );
int __cdecl _XcptFilter( unsigned long Code, void *Pointers );
long __cdecl _ftol();
PVFV __cdecl __dllonexit( PVFV Function, PVFV **First, PVFV **Last );
void __cdecl __security_error_handler( int Code, void *Data );
}

void __cdecl terminate();

// These calls pass their arguments on the floating-point stack, to the _CI functions, when the source is
// compiled without optimization and with intrinsic functions.
#pragma intrinsic( acos, asin, fmod, log, pow )

class exception {
public:
    exception();
    exception( const exception &Other );
    virtual ~exception();
};

class type_info {
public:
    virtual ~type_info();
};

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

AbstractBase::AbstractBase()
{
}

void Driver_Memory( char *Text, const unsigned short *Wide )
{
    void *Block = calloc( 1, 2 );

    Block = realloc( Block, 3 );
    memmove( Block, Text, 2 );
    memset( Block, 1, 3 );
    free( Block );
    strncpy( Text, _strdup( Text ), wcslen( Wide ) );
    strtok( Text, Text );
}

int Driver_Characters( int Character, char *Text )
{
    if ( isalnum( Character ) || isalpha( Character ) || isdigit( Character ) || isspace( Character ) ) {
        return toupper( Character );
    }
    srand( atoi( Text ) );
    return rand() + strtol( Text, &Text, 10 );
}

double Driver_Numbers( double Value, double Other )
{
    _controlfp( 0, 0 );
    if ( !_finite( Value ) ) {
        return _j1( floor( Value ) );
    }
    return ( acos( Value ) + asin( Other ) + log( Value ) + pow( Value, Other ) + fmod( Other, Value ) );
}

void Driver_Files( char *Text, unsigned short *Wide, char *Arguments )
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

// VC6 calls _ftol for a conversion to an integer. VC7.0 has a newer function for it.
long Driver_Convert()
{
    return _ftol();
}

double Driver_Time( long *Time )
{
    gmtime( Time );
    return difftime( time( Time ), 0 );
}

void Driver_Program( PVFV *First, PVFV *Last, void *Data )
{
    _initterm( First, Last );
    __dllonexit( *First, &First, &Last );
    __security_error_handler( 1, Data );
    _amsg_exit( 1 );
    terminate();
    exit( 1 );
}

int Driver_Fault( int *Pointer )
{
    __try {
        return *Pointer;
    } __except ( _XcptFilter( 1, Pointer ) ) {
        return 0;
    }
}

void Driver_Throw()
{
    exception Error;

    throw Error;
}

void Driver_TypeInfo( type_info *Info )
{
    Info->type_info::~type_info();
}

ConcreteDerived *Driver_Cast( AbstractBase *Base )
{
    return dynamic_cast<ConcreteDerived *>( Base );
}
