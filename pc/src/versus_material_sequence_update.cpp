// versus_material_sequence_update.cpp -- UMaterialSequence chooses the material of the moment
#include "versus_script_object_types.h"
#include "versus_core_output_device.h"

extern "C" __declspec(dllimport) double floor(double);

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline INT appFloor(FLOAT F) { return appTrunc((FLOAT)floor(F)); }
inline INT appRound(FLOAT F) { return appFloor(F + 0.5f); }

extern UObject *GObjTransientPkg;

// The element of an array whose storage unreal_containers.h leaves untyped.
template<class T> inline T &Item(const TArray<T> &Array, INT Index)
{
    return ((T *)Array.Data)[Index];
}

__forceinline UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName InName,
                                      DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                      UObject *SubobjectRoot)
{
    UObject *Result = UObject::StaticAllocateObject(Class, InOuter, InName, SetFlags, Template,
                                                    Error, 0, SubobjectRoot);
    if (Result)
        Class->ClassConstructor(Result);
    return Result;
}

template<class T> __forceinline T *ConstructObject(UClass *Class, UObject *InOuter = GObjTransientPkg,
                                            FName InName = NAME_None, DWORD SetFlags = 0)
{
    return (T *)StaticConstructObject(Class, InOuter, InName, SetFlags, 0, GError, 0);
}

class FObjectPointerArray : public TArray<UObject **> {
public:
    INT Add(INT Count, INT ElementSize);    // the engine's FArray::Add
    INT AddItem(UObject **const &Pointer)
    {
        INT Index = Add(1, sizeof(UObject **));
        ((UObject ***)Data)[Index] = Pointer;
        return Index;
    }
};

// The class keeps the addresses of global object pointers, so that it can clear those pointers
// when the objects they name go away.
class UGlobalTempObjects : public UObject {
public:
    FObjectPointerArray GlobalObjectPtrs;
};
extern UGlobalTempObjects *GGlobalTempObjects;

// Engine.Material: 0x4c bytes
class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void PreSetMaterial(FLOAT TimeSeconds);
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual UBOOL RequiresSorting();
    virtual void VirtualSlot29();
    virtual BYTE RequiredUVStreams();
    virtual void VirtualSlot31();
    virtual UBOOL VirtualSlot32();
    virtual UMaterial *CheckFallback();
    virtual void VirtualSlot34();

    BYTE unk_28[0x24];
};

// Engine.ConstantColor
class UConstantColor : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FColor Color;               // +0x4c
};

enum EColorOperation { CO_AlphaBlend_With_Mask = 5 };

// Engine.Combiner
class UCombiner : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE CombineOperation;      // +0x4c
    BYTE AlphaOperation;
    UMaterial *Material1;       // +0x50
    UMaterial *Material2;
    UMaterial *Mask;
};

// Engine.Modifier
class UModifier : public UMaterial {
public:
    UMaterial *Material;        // +0x4c
};

enum EMaterialSequenceAction { MSA_ShowMaterial, MSA_FadeToMaterial };

struct FMaterialSequenceItem {
    UMaterial *Material;
    FLOAT Time;
    BYTE Action;
};

// Engine.MaterialSequence: 0x70 bytes
class UMaterialSequence : public UModifier {
public:
    virtual void PreSetMaterial(FLOAT TimeSeconds);

    TArray<FMaterialSequenceItem> SequenceItems;
    BYTE TriggerAction;
    BITFIELD Loop : 1;
    BITFIELD Paused : 1;
    FLOAT CurrentTime;
    FLOAT LastTime;
    FLOAT TotalTime;
};

// The two objects that fade one material into the next. Their names are invented.
UConstantColor *GFadeColor;
UCombiner *GFadeCombiner;

// UMaterialSequence::PreSetMaterial
void UMaterialSequence::PreSetMaterial(FLOAT TimeSeconds)
{
    if (!Paused) {
        if (LastTime > TimeSeconds)
            CurrentTime = LastTime = 0.0f;
        else if (LastTime > 0.0f)
            CurrentTime += TimeSeconds - LastTime;
        LastTime = TimeSeconds;

        if (Loop && TotalTime > 0.0f && CurrentTime > TotalTime) {
            CurrentTime -= appFloor(CurrentTime / TotalTime) * TotalTime;
            while (CurrentTime > TotalTime)
                CurrentTime -= TotalTime;
        }

        FLOAT Time = 0.0f;
        for (INT i = 0; i < SequenceItems.ArrayNum; i++) {
            if (CurrentTime >= Time
                && (Time + Item(SequenceItems, i).Time > CurrentTime
                    || (!Loop && i == SequenceItems.ArrayNum - 1))) {
                switch (Item(SequenceItems, i).Action) {
                case MSA_ShowMaterial:
                    Material = Item(SequenceItems, i).Material;
                    break;
                case MSA_FadeToMaterial:
                    if (Time + Item(SequenceItems, i).Time <= CurrentTime) {
                        Material = Item(SequenceItems, i).Material;
                    } else {
                        if (!GFadeColor) {
                            GFadeColor = ConstructObject<UConstantColor>(
                                UConstantColor::StaticClass());
                            GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&GFadeColor);
                        }
                        if (!GFadeCombiner) {
                            GFadeCombiner = ConstructObject<UCombiner>(UCombiner::StaticClass());
                            GGlobalTempObjects->GlobalObjectPtrs.AddItem(
                                (UObject **)&GFadeCombiner);
                            GFadeCombiner->Mask = GFadeColor;
                            GFadeCombiner->CombineOperation = CO_AlphaBlend_With_Mask;
                        }
                        INT Alpha = appRound((CurrentTime - Time) / Item(SequenceItems, i).Time
                                             * 255.0f);
                        GFadeColor->Color = FColor(255, 255, 255, Clamp(Alpha, 0, 255));
                        INT Previous = i - 1;
                        if (Previous < 0)
                            Previous = SequenceItems.ArrayNum - 1;
                        GFadeCombiner->Material1 = Item(SequenceItems, Previous).Material;
                        GFadeCombiner->Material2 = Item(SequenceItems, i).Material;
                        Material = GFadeCombiner;
                    }
                    break;
                }
                break;
            }
            Time += Item(SequenceItems, i).Time;
        }
    }
    if (Material)
        Material->CheckFallback()->PreSetMaterial(TimeSeconds);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_MaterialSequence(void *Where)
{
    Escape(new (Where) UMaterialSequence);
}
