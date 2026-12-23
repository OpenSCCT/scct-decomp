// stats_register.cpp -- FStats::RegisterStats
//
// The class comes from engine/stats_data.h. A value is stored in one of three groups, by its data
// type; the category list records where it went and how it is shown.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

#include "stats_data.h"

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

// Scaffolding for the link, not part of the units.
INT Driver_RegisterStats(FStats *Stats, const FString &A, const FString &B)
{
    return Stats->RegisterStats(STATSTYPE_Game, STATSDATATYPE_Integer, A, B, STATSUNIT_MSec)
        + Stats->RegisterStats(STATSTYPE_Net, STATSDATATYPE_Float, B, A, STATSUNIT_Byte);
}
