// config_map_iterator.cpp -- the end of a pass over the sections of a settings file
//
// Retail calls TMapBase::Relax here, which the compiler expands in a file that sees its body. So the classes stand
// here once more with a declaration in its place.
#include "../../unreal_types.h"

class FString;
class FConfigSection;

// VIEW: part of TMapBase, to be joined with config_maps.h
template<class K, class V> class TMapBase {
public:
    void Relax();               // 0x22a50
};

// VIEW: part of TMapIterator, to be joined with config_maps.h
template<class K, class V> class TMapIterator {
public:
    ~TMapIterator()
    {
        if (Removed)
            Map.Relax();
    }

private:
    TMapBase<K, V> &Map;        // 0x00
    INT unk_4;                  // 0x04
    INT Index;                  // 0x08
    INT Removed;                // 0x0c
};

// TMapIterator<FString, FConfigSection>::~TMapIterator: lets the map shorten its table when the pass removed pairs.
template TMapIterator<FString, FConfigSection>::~TMapIterator();
