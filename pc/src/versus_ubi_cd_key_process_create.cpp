// versus_ubi_cd_key_process_create.cpp -- makes a CCDKeyProcess for the ubi.com library's caller
//
// Every process that was made is kept in a map that owns it. The names of the functions are
// invented. guess: the inline helpers, a map made on first use and passed on in one expression,
// are read from how the stack slots are shared, as in versus_ubi_crypto_create.cpp.
#include "versus_ubi_cd_key_client.h"
#include "versus_ubi_pointer_map.h"

typedef clPointerMap<void*, CCDKeyProcess*> CdKeyProcessMap;

extern CdKeyProcessMap* GCdKeyProcesses;    // 0x10c74e84: every CCDKeyProcess that exists

// OwnedMap: the map a process is entered in.
// FAKEMATCH: the original has one more level of inlining where a map is made or returned. This
// function stands for it; what it was is not known.
template <class M>
inline M*& OwnedMap( M*& Map )
{
    return Map;
}

// CreatedMap: the same, made on first use.
template <class M>
inline M*& CreatedMap( M*& Map )
{
    if ( Map == 0 ) {
        Map = new M;
    }
    return OwnedMap( Map );
}

// KeepProcess: enters a process under its own address.
template <class M, class T>
inline void KeepProcess( M*& Map, T* Process )
{
    Map->insert( _STL::pair<void* const, T*>( Process, Process ) );
}

// UbiCreateCdKeyProcess: makes a process and puts it into the map of processes.
CCDKeyProcess* __stdcall UbiCreateCdKeyProcess( unsigned short Port )
{
    CCDKeyProcess* Process = new CCDKeyProcess( Port );

    if ( Process == 0 ) {
        return 0;
    }
    KeepProcess( CreatedMap( GCdKeyProcesses ), Process );
    return Process;
}
