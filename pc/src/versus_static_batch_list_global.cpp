// versus_static_batch_list_global.cpp -- a global list of 0x2c-byte elements, constructed at startup
//
// Only the initializer and the exit callback at RVA 0x2dd530 name the object at RVA 0x3b7848. The
// destructor they register is the one at RVA 0x14e510. All names are invented.
#include "versus_static_mesh_arrays.h"

struct FElement_2c {
    TArray<BYTE> unk_0;
    BYTE         unk_c[0x2c - 0xc];
};

class FUnnamedList_3b7848 {
public:
    INT                 unk_0;
    TArray<FElement_2c> Entries;

    ~FUnnamedList_3b7848() { Entries.Empty(0); }
};

FUnnamedList_3b7848 GUnnamedList_3b7848;
