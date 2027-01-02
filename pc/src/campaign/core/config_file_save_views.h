// config_file_save_views.h -- the strings and maps of the settings without their bodies
//
// FConfigFile::Write calls the destructor of every string. A file that sees the body of FString::~FString expands it
// in the inner loop, so the classes stand here once more with declarations alone.
#ifndef CAMPAIGN_CORE_CONFIG_FILE_SAVE_VIEWS_H
#define CAMPAIGN_CORE_CONFIG_FILE_SAVE_VIEWS_H

#include "../../unreal_types.h"

class FFileManager;
extern FFileManager *GFileManager;

// VIEW: part of TArray, to be joined with containers.h
template<class T> class TArray {
public:
    T *Data;                    // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08

    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

// VIEW: part of FString, to be joined with containers.h
class FString : public TArray<TCHAR> {
public:
    FString() {}
    ~FString();                                                         // 0xba70
    const TCHAR *operator*() const { return Num() ? Data : L""; }
    FString &operator+=(const TCHAR *Str);                              // 0x9850
    FString &operator+=(const FString &Str) { return operator+=(*Str); }
    static FString Printf(const TCHAR *Format, ...);                    // 0x3ce920
};

// VIEW: part of TMapBase, to be joined with map_template.h
template<class K, class V> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        K   Key;
        V   Value;
    };

    TArray<TPair> Pairs;        // 0x00
    INT          *Hash;         // 0x0c
    INT           HashCount;    // 0x10

    void Rehash();
    // Halves the table while it is too long for the pairs.
    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }
};

// Goes through the pairs of a map in the order they were added. A pass that removed pairs makes the table of the map
// smaller at its end. The name is invented.
template<class K, class V> class TMapIterator {
public:
    TMapIterator(TMapBase<K, V> &InMap) : Map(InMap), Pairs(InMap.Pairs), Index(0), Removed(0) {}
    ~TMapIterator()
    {
        if (Removed)
            Map.Relax();
    }
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Pairs.Num(); }
    K &Key() const { return Pairs(Index).Key; }
    V &Value() const { return Pairs(Index).Value; }

private:
    TMapBase<K, V> &Map;
    TArray<typename TMapBase<K, V>::TPair> &Pairs;
    INT Index;
    INT Removed;
};

// VIEW: part of FConfigSection, to be joined with config_cache_ini.h
class FConfigSection : public TMapBase<FString, FString> {
};

// VIEW: part of FConfigFile, to be joined with config_cache_ini.h
class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    UBOOL Dirty;                // 0x14, it differs from the file
    UBOOL NoSave;               // 0x18

    UBOOL Write(const TCHAR *Filename);                                 // 0x22820
};

UBOOL appSaveStringToFile(const FString &Text, const TCHAR *Filename, FFileManager *FileManager = GFileManager);

#endif // CAMPAIGN_CORE_CONFIG_FILE_SAVE_VIEWS_H
