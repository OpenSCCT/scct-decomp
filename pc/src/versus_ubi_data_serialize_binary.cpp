// versus_ubi_data_serialize_binary.cpp -- how the ubi.com library reads a block of bytes back
#include "versus_ubi_data_list.h"
#include "versus_ubi_data_serialize.h"

extern "C" __declspec(dllimport) unsigned long __stdcall ntohl( unsigned long Value );

// clDataSerialize::LoadBinary
bool clDataSerialize::LoadBinary( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    bool bFailed = false;
    const char* Current = *Position;
    const char* Last = Source->end();
    clDataBin* Value = new clDataBin;

    if ( Current != Last && Current + 1 != Last ) {
        char SizeBytes[4];

        SizeBytes[0] = *Current++;
        SizeBytes[1] = *Current++;
        SizeBytes[2] = *Current++;
        SizeBytes[3] = *Current++;

        unsigned long Size = ntohl( *(unsigned long*)SizeBytes );

        if ( (size_t)( Last - Current ) >= Size && Size <= (size_t)-1 ) {
            *Position = Current;
            Current += Size;
            Value->insert( Value->begin(), *Position, Current );
        } else {
            bFailed = true;
        }
    } else {
        bFailed = true;
    }
    Target->push_back( Value );
    *Position = Current;
    return bFailed ? false : true;
}
