// versus_stats_register.cpp -- FStats::RegisterStats
//
// The class comes from versus_stats_data.h. A value is stored in one of three groups, by its data
// type; the category list records where it went and how it is shown.
typedef unsigned short TCHAR;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef int INT;
typedef float FLOAT;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
};

class FString : public TArray<TCHAR> {
public:
    FString(const FString &Other);
    ~FString();
    FString operator+(const TCHAR *Text) const;
    FString operator+(const FString &Other) const;
};

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

#include "versus_stats_data.h"

// FStats::RegisterStats: adds a value, with its short and full descriptions, and returns its index.
INT FStats::RegisterStats(EStatsType Type, EStatsDataType DataType, FString Description,
                          FString SectionDescription, EStatsUnit Unit)
{
    INT Index = -1;
    switch (DataType) {
    case STATSDATATYPE_Integer:
        Index = Integers.Current.Add();
        Integers.Previous.Add();
        new(Integers.Descriptions) FString(Description);
        new(Integers.FullDescriptions) FString(SectionDescription + L" " + Description);
        break;
    case STATSDATATYPE_Float:
        Index = Floats.Current.Add();
        Floats.Previous.Add();
        new(Floats.Descriptions) FString(Description);
        new(Floats.FullDescriptions) FString(SectionDescription + L" " + Description);
        break;
    case STATSDATATYPE_String:
        Index = Strings.Current.Add();
        Strings.Previous.Add();
        new(Strings.Descriptions) FString(Description);
        new(Strings.FullDescriptions) FString(SectionDescription + L" " + Description);
        break;
    }
    FStatsData Data;
    Data.Index = Index;
    Data.DataType = DataType;
    Data.Unit = Unit;
    Stats[Type].AddItem(Data);
    return Index;
}

// Scaffolding for the link, not part of the unit.
INT Driver_RegisterStats(FStats *Stats, const FString &A, const FString &B)
{
    return Stats->RegisterStats(STATSTYPE_Game, STATSDATATYPE_Integer, A, B, STATSUNIT_MSec)
        + Stats->RegisterStats(STATSTYPE_Net, STATSDATATYPE_Float, B, A, STATSUNIT_Byte);
}
