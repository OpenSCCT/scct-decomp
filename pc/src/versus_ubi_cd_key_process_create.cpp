// versus_ubi_cd_key_process_create.cpp -- makes a CCDKeyProcess for the ubi.com library's caller
//
// Every process that was made is kept in a map that owns it. The names of the functions are
// invented. guess: the two inline helpers are read from how the stack slots are shared,
// as in versus_ubi_crypto_create.cpp.
#include "versus_ubi_cd_key_processes.h"

// CreateMap: makes a map on its first use.
template <class M>
inline void CreateMap( M*& Map )
{
    if ( Map == 0 ) {
        Map = new M;
    }
}

// KeepProcess: enters a process under its own address and gives it back.
template <class M, class T>
inline T* KeepProcess( M*& Map, T* Process )
{
    CreateMap( Map );
    Map->insert( _STL::pair<void* const, T*>( Process, Process ) );
    return Process;
}

// UbiCreateCdKeyProcess: makes a process and puts it into the map of processes.
CCDKeyProcess* __stdcall UbiCreateCdKeyProcess( unsigned short Port )
{
    CCDKeyProcess* Process = new CCDKeyProcess( Port );

    if ( Process == 0 ) {
        return 0;
    }
    return KeepProcess( GCdKeyProcesses, Process );
}

// UbiReleaseCdKeyProcess: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleaseCdKeyProcess( CCDKeyProcess* Process )
{
    if ( GCdKeyProcesses != 0 ) {
        GCdKeyProcesses->Erase( Process );
        if ( GCdKeyProcesses->size() == 0 ) {
            delete GCdKeyProcesses;
            GCdKeyProcesses = 0;
        }
    }
}

// UbiReleaseCdKeyProcesses: deletes the map with all of them.
void UbiReleaseCdKeyProcesses()
{
    if ( GCdKeyProcesses != 0 ) {
        delete GCdKeyProcesses;
        GCdKeyProcesses = 0;
    }
}

// UbiHasCdKeySocket: whether the socket of a process could be opened.
unsigned char __stdcall UbiHasCdKeySocket( CCDKeyProcess* Process )
{
    if ( Process != 0 ) {
        return Process->Socket->bOpen;
    }
    return 0;
}
