// input_axis_properties.cpp -- UInput: feeding held keys and axes to the player's properties

#include "input_axis_properties.h"

// MakeCacheID: the low eight bits of a cache id hold the kind of the item.
inline QWORD MakeCacheID(QWORD Index, INT Kind)
{

    return Index * 0x100 + Kind;
}

// GetInputProperties: the properties of a class that input writes to, from the cache or collected
// into it. The caller unlocks the item. Name invented from its role.
FInputPropertyList *GetInputProperties(UClass *Class, FMemCache::FCacheItem *&Item)
{
    const QWORD NoIndex = 0;
    QWORD Id = MakeCacheID(
        Class ? static_cast<DWORD>(Class->GetIndex()) : NoIndex, CID_InputProperties);
    FInputPropertyList *List = reinterpret_cast<FInputPropertyList *>(GCache.Get(Id, Item, 8));
    if (!List) {
        INT Count = 0;
        TFieldIterator<UProperty, CLASS_IsAUProperty> It(Class);
        for (; It; ++It)
            if (It->PropertyFlags & CPF_Input)
                Count++;
        List = reinterpret_cast<FInputPropertyList *>(
            GCache.Create(Id, Item, sizeof(INT) + Count * sizeof(UProperty *), 8, 0));
        List->Count = Count;
        INT Index = 0;
        for (It = TFieldIterator<UProperty, CLASS_IsAUProperty>(Class); It; ++It)
            if (It->PropertyFlags & CPF_Input)
                List->Properties[Index++] = *It;
    }
    return List;
}

// UInput::DirectAxis: gives an axis value to the commands bound to it, then runs them.
void UInput::DirectAxis(EInputKey Key, FLOAT Value, FLOAT DeltaSeconds)
{
    TArray<FInputCommand *> &Commands = CompiledBindings[Key];
    if (Commands.Num() > 0) {
        InputAction = IST_Hold;
        InputDelta = DeltaSeconds;
        for (INT i = 0; i < Commands.Num(); i++) {
            FInputCommand *Command = Commands(i);
            Command->SetAxisValue(Value);
            Command->Execute(this);
        }
        InputAction = IST_None;
        InputDelta = 0;
    }
}

// UInput::ReadInput: repeats every held key, then scales the axes the commands added up.
void UInput::ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar)
{
    if (!GIsRunning)
        return;
    FMemCache::FCacheItem *Item = 0;
    FInputPropertyList *List = GetInputProperties(Viewport->Actor->GetClass(), Item);

    FLOAT Scale;
    if (DeltaSeconds != -1.0f) {
        for (INT Key = 0; Key < IK_MAX; Key++)
            if (KeyDownTable[Key])
                Process(*GLog, static_cast<EInputKey>(Key), IST_Hold, DeltaSeconds);
        Scale = 2.0f / DeltaSeconds;
    } else {
        Scale = 0.0f;
    }

    for (INT i = 0; i < List->Count; i++) {
        UFloatProperty *Property = Cast<UFloatProperty>(List->Properties[i]);
        if (Property)
            *reinterpret_cast<FLOAT *>(
                reinterpret_cast<BYTE *>(Viewport->Actor) + Property->Offset) *= Scale;
    }
    Item->Unlock();
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
void Driver_InputAxes(UInput *Input, UStruct *Struct, UClass *Class, FMemCache::FCacheItem *Item)
{
    TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct);
    TFieldIterator<UProperty, CLASS_IsAUProperty> ItNext(Struct + 1);
    Escape(&It);
    Escape(&ItNext);
    Escape(GetInputProperties(Class, Item));
    Input->UInput::DirectAxis(IK_None, 1.0f, 2.0f);
    Input->UInput::ReadInput(1.0f, *GLog);
}

// Its callers pass the item in ebx and the alignment in eax, as link-time code generation chose.
// The function is a unit of core/mem_cache_get.cpp; noinline stands for its other callers.
// The executable names neither the class nor its members. FMemCache, Get and COST_INFINITE follow
// common usage for this engine and are not confirmed by evidence. The code shows only that Get adds

// The link reads the functions below as context. Other sources record them.

// Align
template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// FMemCache::Get
__declspec(noinline) BYTE *FMemCache::Get(QWORD Id, FCacheItem *&Item, INT Alignment)
{
    if (Id == MruId) {
        Item = MruItem;
        MruItem->Cost += COST_INFINITE;
        return Align(MruItem->Data, Alignment);
    }
    for (FCacheItem *HashItem = HashItems[GHash((DWORD)Id)]; HashItem;
         HashItem = HashItem->HashNext) {
        if (HashItem->Id == Id) {
            MruId = Id;
            MruItem = HashItem;
            Item = HashItem;
            HashItem->Time = Time;
            HashItem->Cost += COST_INFINITE;
            return Align(HashItem->Data, Alignment);
        }
    }
    return 0;
}
