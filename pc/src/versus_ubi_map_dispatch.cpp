// versus_ubi_map_dispatch.cpp -- call of the object a ubi.com library map holds for a byte

#include "versus_ubi_map.h"

// None of the classes or members is identified; every name here is descriptive and invented,
// and the int types of the two passed arguments are not established.
class UbiDispatchTarget {
public:
    void unk_method( int unk_a, int unk_b );
    void unk_method_all();
};

class UbiDispatchTable {
public:
    int unk_0;
    TUbiMap<unsigned char, UbiDispatchTarget*> Map;
};

class UbiDispatcher {
public:
    void Dispatch( unsigned char Key, int unk_a, int unk_b );
    void CallAll();

    int unk_0;
    UbiDispatchTable* Table;
};

// UbiDispatcher::Dispatch: finds the object mapped to a byte in the table at +4 and, when
// there is one, calls a member of it with the other two arguments.
void UbiDispatcher::Dispatch( unsigned char Key, int unk_a, int unk_b )
{
    TUbiMap<unsigned char, UbiDispatchTarget*>::Iterator Found = Table->Map.Find( Key );

    if ( Found != Table->Map.End() ) {
        Found->Value->unk_method( unk_a, unk_b );
    }
}

// UbiDispatcher::CallAll: calls a member of every object the table at +4 maps, in key order.
void UbiDispatcher::CallAll()
{
    TUbiMap<unsigned char, UbiDispatchTarget*>::Iterator Position;

    for ( Position = Table->Map.Begin(); Position != Table->Map.End(); ++Position ) {
        Position->Value->unk_method_all();
    }
}
