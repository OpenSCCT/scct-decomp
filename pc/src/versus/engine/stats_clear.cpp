// stats_clear.cpp -- FStats: registering counters and clearing them, and UServerCommandlet::Main

#include "../build.h"
#include "../object/native_subsystem.h"
#include "stats_data.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
// Retail has a distinct zero-initialized TCHAR in writable static storage.
TCHAR EmptyStatString[1];

#include "../core/app_memzero.h"

void FStats::Clear()
{
    if (Integers.Current.Num())
        appMemcpy(Integers.Previous.Data, Integers.Current.Data,
                  Integers.Current.Num() * sizeof(DWORD));
    if (Floats.Current.Num())
        appMemcpy(Floats.Previous.Data, Floats.Current.Data,
                  Floats.Current.Num() * sizeof(FLOAT));
    for (INT i = 0; i < Strings.Current.Num(); ++i)
        Strings.Previous(i) = Strings.Current(i);

    if (Integers.Current.Num())
        appMemzero(Integers.Current.Data, Integers.Current.Num() * sizeof(DWORD));
    if (Floats.Current.Num())
        appMemzero(Floats.Current.Data, Floats.Current.Num() * sizeof(FLOAT));
    for (i = 0; i < Strings.Current.Num(); ++i)
        Strings.Current(i) = EmptyStatString;
}

#include "../object/commandlet.h"
#include "../core/core_globals.h"
#include "../core/config_cache.h"
#include "../core/output_device.h"

DOUBLE appSeconds();
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD dwMilliseconds);

inline void appSleep(FLOAT Seconds)
{
    Sleep((DWORD)(Seconds * 1000.0));
}
template<class T> inline T Max(const T A, const T B)
{
    return (A >= B) ? A : B;
}

class UEngine : public USubsystem
{
public:
    static UClass PrivateStaticClass;

    virtual void Init();                     // 0x5c
    virtual void ESlot24();
    virtual void ESlot25();
    virtual void ESlot26();
    virtual void ESlot27();
    virtual void ESlot28();
    virtual void ESlot29();
    virtual void ESlot30();
    virtual void ESlot31();
    virtual void ESlot32();
    virtual void ESlot33();
    virtual void ESlot34();
    virtual void ESlot35();
    virtual void ESlot36();
    virtual void ESlot37();
    virtual void ESlot38();
    virtual void ESlot39();
    virtual FLOAT GetMaxTickRate();          // 0xa0
    DWORD UEngineData[32];
    FLOAT CurrentTickRate;                   // 0xa8
};

template<class T>
T *ConstructObject(UClass *Class, UObject *Outer = UObject::GObjTransientPkg, FName Name = NAME_None,
                   DWORD Flags = 0, UObject *Template = 0, FOutputDevice *Error = GError,
                   UObject *Ptr = 0, UObject *SubobjectRoot = 0)
{
    T *Result = (T *)UObject::StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, Ptr, SubobjectRoot);
    if (Result)
        (*Class->ClassConstructor)(Result);
    return Result;
}

#include "../object/server_object_loading.inl"

INT UServerCommandlet::Main(const TCHAR* Parms)
{
    const EName EnginePackage = (EName)21;
    const EName GameEngineClass = (EName)196;
    GUnknown_96910 = 3;
    if (const TCHAR* Language = GConfig->GetStr(L"Engine.Engine", 0, L"Language", 0))
        UObject::SetLanguage(Language);

    UClass *EngineClass = UObject::StaticLoadClass(&UEngine::PrivateStaticClass, 0, EnginePackage, NAME_None, GameEngineClass, 0, 1, 0);
    UEngine *Engine = ConstructObject<UEngine>(EngineClass);
    Engine->Init();

    GIsRunning = 1;
    DOUBLE OldTime = appSeconds();
    DOUBLE SecondStartTime = OldTime;
    INT TickCount = 0;
    while (GIsRunning && !GIsRequestingExit)
    {
        GStats.Clear();

        DOUBLE NewTime = appSeconds();
        Engine->Tick(NewTime - OldTime);
        OldTime = NewTime;
        TickCount++;
        if (OldTime > SecondStartTime + 1)
        {
            Engine->CurrentTickRate = (FLOAT)TickCount / (OldTime - SecondStartTime);
            SecondStartTime = OldTime;
            TickCount = 0;
        }

        FLOAT MaxTickRate = Engine->GetMaxTickRate();
        if (MaxTickRate > 0.0f)
        {
            FLOAT Delta = (1.0f / MaxTickRate) - (appSeconds() - OldTime);
            appSleep(Max(0.f, Delta));
        }
    }
    GIsRunning = 0;
    return 0;
}

// The class comes from engine/stats_data.h. A value is stored in one of three groups, by its data
// type; the category list records where it went and how it is shown.

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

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
