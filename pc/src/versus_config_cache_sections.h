// versus_config_cache_sections.h -- the configuration cache's section maps with their members
// out of line, for the functions that change whole sections
#ifndef VERSUS_CONFIG_CACHE_SECTIONS_H
#define VERSUS_CONFIG_CACHE_SECTIONS_H

#include "versus_core_misc.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

template <class T> class TPairArray : public FArray {
public:
    TPairArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    ~TPairArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Empty(INT Slack = 0);
};

template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        TPair(const TCHAR *InKey, const TCHAR *InValue) : Key(InKey), Value(InValue) {}

        INT HashNext;
        TK Key;
        TI Value;
    };

    // Walks the pairs in the order they were added.
    class TIterator {
    public:
        TIterator(TMapBase &Map) : Pairs(Map.Pairs), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Pairs.Num(); }
        TK &Key() const { return Pairs(Index).Key; }
        TI &Value() const { return Pairs(Index).Value; }

    private:
        TPairArray<TPair> &Pairs;
        INT Index;
    };

    TMapBase();
    ~TMapBase();
    INT Num() const { return Pairs.Num(); }
    void Empty()
    {
        Pairs.Empty();
        HashCount = 8;
        Rehash();
    }
    void Rehash();
    TI &Add(const TCHAR *InKey, const TI &InValue);
    TI &Set(const TCHAR *InKey, const TI &InValue);
    TI *Find(const TK &Key);
    INT Remove(const TCHAR *InKey);

    TPairArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// The map of a section's values adds from plain text.
class FConfigSection : public TMapBase<FString, FString> {
public:
    FString &Add(const TCHAR *InKey, const TCHAR *InValue);
};

class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    void ProcessInputFileContents(FString &Contents);
    void WriteToText(FString &Text);

    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
};

// The map of all files; its members are units of their own.
class TMapFConfigFile {
public:
    TMapFConfigFile();
    INT Remove(const TCHAR *InKey);

    void *Pairs;
    INT PairsNum;
    INT PairsMax;
    INT *Hash;
    INT HashCount;
};

// The cache's members in the order of its vtable. The second argument of the members that take
// a section is not read; its meaning is not known.
class FConfigCacheIni : public TMapFConfigFile {
public:
    FConfigCacheIni(const TCHAR *InSystem, const TCHAR *InUser);
    FConfigFile *Find(const TCHAR *InFilename, UBOOL CreateIfNotFound);

    virtual UBOOL GetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL &Value,
        const TCHAR *Filename);
    virtual UBOOL GetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT &Value,
        const TCHAR *Filename);
    virtual UBOOL GetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT &Value,
        const TCHAR *Filename = 0);
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename);
    virtual UBOOL GetSection(const TCHAR *Section, UBOOL bUnknown, TCHAR *Result, INT Size,
        const TCHAR *Filename);
    virtual FConfigSection *GetSectionPrivate(const TCHAR *Section, UBOOL bUnknown, UBOOL Force,
        UBOOL Const, const TCHAR *Filename);
    virtual void EmptySection(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Filename);
    virtual void SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
        const TCHAR *Filename);
    virtual void SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
        const TCHAR *Filename);
    virtual void SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT Value,
        const TCHAR *Filename = 0);
    virtual void SetString(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Value, const TCHAR *Filename);
    virtual void Flush(UBOOL Read, const TCHAR *Filename);
    virtual void UnloadFile(const TCHAR *Filename);
    virtual void Detach(const TCHAR *Filename);
    virtual void Init(const TCHAR *InSystem, const TCHAR *InUser, UBOOL bUnknown);
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void ReadText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text);
    virtual void WriteText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text);

    FString SystemIni;
    FString UserIni;
};

#endif
