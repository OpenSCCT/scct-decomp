// versus_core_linkers.h -- the package linkers and the network package map
#ifndef VERSUS_CORE_LINKERS_H
#define VERSUS_CORE_LINKERS_H

#include "versus_member_array_types.h"

// The archive half of a linker: one vtable pointer and the archive's state.
class FArchive {
public:
    virtual ~FArchive() {}

    BYTE unk_4[0x40 - 0x4];
};

// The parent of both linkers; its destructor is at RVA 0x3e450.
class ULinker : public UObject {
public:
    virtual ~ULinker();
    BYTE unk_28[0xa4 - 0x28];
};

class ULinkerLoad : public ULinker, public FArchive {
public:
    virtual ~ULinkerLoad();

    BYTE unk_e4[0x4ec - 0xe4];
    TArray<UObject *> unk_4ec;
};

class ULinkerSave : public ULinker, public FArchive {
public:
    virtual ~ULinkerSave();

    BYTE unk_e4[0xe8 - 0xe4];
    TArray<INT> unk_e8;
    TArray<INT> unk_f4;
};

// A hash map: an array of pairs and the hash chains that index it.
template<class Key, class Value> class TMap {
public:
    struct TPair {
        INT   HashNext;
        Key   Name;
        Value Item;
    };

    ~TMap();

    TArray<TPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};

template<class Key, class Value> TMap<Key, Value>::~TMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// The network index of packages, objects and names.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();

    TArray<FElement_44>  unk_28;
    TMap<UObject *, INT> unk_34;
    TMap<UObject *, INT> unk_48;
    TArray<INT>          unk_5c;
};

#endif
