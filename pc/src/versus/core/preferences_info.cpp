// preferences_info.cpp -- FRegistryObjectInfo and FPreferencesInfo: classes and settings listed in
// The packages'.int files
// Core UnObj.cpp driver cache. FRegistryObjectInfo copy constructor (five FStrings, 0x3c bytes),
// UObject::GetPreferences and UTextBuffer::UTextBuffer. GObjPreferences is the TArray
// (FPreferencesInfo, 0x2c bytes), GObjDrivers the one.

#include "../build.h"
#include "../../unreal_types.h"
#include "name.h"
#include "containers.h"

// For FPreferencesInfo.
template<class T> void TArray<T>::Empty( INT Slack )
{
    for( INT i=0; i<ArrayNum; i++ )
        (&(*this)(i))->~T();
    FArray::Empty( sizeof(T), Slack );
}
template<class T> inline void* operator new( unsigned int Size, TArray<T>& Array )
{
    INT Index = Array.FArray::Add( 1, sizeof(T) );
    return &Array(Index);
}

#include "preferences_info.h"
#include "../object/registry_object_info.h"
#include "../object/object.h"

// Defined here so that the link gives it the convention of the executable.
FPreferencesInfo::FPreferencesInfo( const FPreferencesInfo& Other )
:   Caption( Other.Caption )
,   ParentCaption( Other.ParentCaption )
,   Class( Other.Class )
,   Category( Other.Category )
,   Immediate( Other.Immediate )
{
}

// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) inline FPreferencesInfo::~FPreferencesInfo()
{
}

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp( const TCHAR*, const TCHAR* );
inline INT appStricmp( const TCHAR* A, const TCHAR* B ) { return _wcsicmp( A, B ); }

// UObject::GetPreferences
void UObject::GetPreferences( TArray<FPreferencesInfo>& Results, const TCHAR* ParentCaption, UBOOL ForceRefresh )
{
    CacheDrivers( ForceRefresh );
    Results.Empty(0);
    for( INT i=0; i<GObjPreferences.Num(); i++ )
    {
        if( appStricmp( *GObjPreferences(i).ParentCaption, ParentCaption )==0 )
            new(Results)FPreferencesInfo( GObjPreferences(i) );
    }
}

// Scaffolding for the link, not part of the units.
void Escape( void* );
inline void* operator new( unsigned int, void* Mem ) { return Mem; }
// The tool gives each stub one byte, so GObjPreferences+4 would land on the
// next stub (__imp___wcsicmp); this extra stub moves that collision away.
void Scaffold_Spacer();
void Driver_1e8a0( TArray<FPreferencesInfo>* Results, const TCHAR* Caption )
{
    Scaffold_Spacer();
    Escape( &UObject::GObjPreferences );
    UObject::GetPreferences( *Results, Caption, 0 );
    // CacheDrivers and others also call Empty, which keeps it out of line.
    UObject::GObjPreferences.Empty(0);
    Escape( Results );
    Results[1].Empty(0);
    Escape( Results );
    Results[2].Empty(0);
}
