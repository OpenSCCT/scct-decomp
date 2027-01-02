// string_map.cpp -- the maps from text to text that the sections of an ini file are
#include "map_template.h"

DWORD appStrihash(const TCHAR *Data);

// A text whose copy constructor is a call in this file.
// VIEW: part of FString, to be joined with containers.h
class FMapText : public FString {
public:
    FMapText(const FMapText &Other);    // 0xb9a0
};

inline DWORD GetTypeHash(const FMapText &Key) { return appStrihash(*Key); }

// The new element of a list of texts. This file puts the operator in line, other files call it.
// VIEW: part of operator new(TArray), to be joined with containers.h
template<> inline void *operator new(unsigned int, TArray<FMapText> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

// VIEW: part of TMap, to be joined with map_template.h
template<class K, class V> class TMultiMap : public TMapBase<K, V> {
public:
    void MultiFind(const K &Key, TArray<V> &Values);
};

// TMultiMap::MultiFind (0x3d2f80): adds the values of all pairs with a key to a list. The name is that of Versus.
template<class K, class V> void TMultiMap<K, V>::MultiFind(const K &Key, TArray<V> &Values)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            new(Values) V(Pairs(i).Value);
}

template void TMultiMap<FMapText, FMapText>::MultiFind(const FMapText &, TArray<FMapText> &);
