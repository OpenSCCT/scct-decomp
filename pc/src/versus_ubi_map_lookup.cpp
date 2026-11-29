// versus_ubi_map_lookup.cpp -- lookup of an object in a ubi.com library map by number

#include "versus_ubi_map.h"

// None of the classes or members is identified; every name here is descriptive and invented.
class UbiMapped {
public:
    int unk_method();
};

class UbiMapOwner {
public:
    bool Lookup( unsigned int Key, int* Result );

    unsigned char unk_0[0x34];
    TUbiMap<unsigned int, UbiMapped*> Map;
};

// UbiMapOwner::Lookup: finds the object mapped to a number and stores what a member of that
// object returns; says whether the number was mapped.
bool UbiMapOwner::Lookup( unsigned int Key, int* Result )
{
    TUbiMap<unsigned int, UbiMapped*>::Iterator Found = Map.Find( Key );

    if ( Map.End() == Found ) {
        return false;
    }
    *Result = Found->Value->unk_method();
    return true;
}
