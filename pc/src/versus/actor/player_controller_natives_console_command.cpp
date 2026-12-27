// Work item w3_0232: Versus RVA 0xefd20-0xefff3, APlayerController natives
// (UnPlayerController / UnScript natives in Engine): execSetViewTarget,
// SetViewTarget, execNativeGlobalPlayerCalcView, execConsoleCommand.
// Retail compiled this object with VC7.0 /GL and linked it with /LTCG:
// SetViewTarget takes this in ESI and the target in ECX, and
// FString::operator= (0x4750) takes this in ESI and the string in EDI.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// RVA 0x4750 (published separately); defined here so the LTCG link gives
// it retail's ESI/EDI convention.
FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

#include "../core/string_output_device_construct.h"
#include "controller.h"
#include "../engine/player.h"
#include "../object/uclass.h"
#include "../script/frame.h"

class UProperty;

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();

class UEngine : public UObject, public FExec {
};

class ULevel : public UObject {
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine; // 0xf0
};

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

template <class T> T *Cast(UObject *Src)
{
    return Src && ((AActor *)Src)->IsA(T::StaticClass()) ? (T *)Src : 0;
}

#define P_GET_ACTOR(V) AActor *V = 0; Stack.Step(Stack.Object, &V);
#define P_GET_STR(V) FString V; Stack.Step(Stack.Object, &V);
#define P_GET_REF_TAIL(Type, V) GPropAddr = 0; Stack.Step(Stack.Object, &V##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *V = GPropAddr ? (Type *)GPropAddr : &V##T;
#define P_GET_ACTOR_REF(V) AActor *V##T = 0; P_GET_REF_TAIL(AActor *, V)
#define P_GET_VECTOR_REF(V) FVector V##T; P_GET_REF_TAIL(FVector, V)
#define P_GET_ROTATOR_REF(V) FRotator V##T; P_GET_REF_TAIL(FRotator, V)
#define P_FINISH Stack.Code++;

// RVA 0xefd20
void APlayerController::execSetViewTarget(FFrame &Stack, void *Result)
{
    P_GET_ACTOR(NewTarget);
    P_FINISH;
    SetViewTarget(NewTarget);
}

// RVA 0xefd70
void APlayerController::SetViewTarget(AActor *NewViewTarget)
{
    ViewTarget = NewViewTarget;
    if (ViewTarget == this)
        RealViewTarget = 0;
    else
        RealViewTarget = Cast<AController>(ViewTarget);
    GetViewTarget();
    if (ViewTarget == this)
        RealViewTarget = 0;
}

// RVA 0xefdd0
void APlayerController::execNativeGlobalPlayerCalcView(FFrame &Stack, void *Result)
{
    P_GET_ACTOR_REF(ViewActor);
    P_GET_VECTOR_REF(CameraLocation);
    P_GET_ROTATOR_REF(CameraRotation);
    P_FINISH;
    PlayerCalcView(*ViewActor, *CameraLocation, *CameraRotation, 1);
}

// RVA 0xefee0
void APlayerController::execConsoleCommand(FFrame &Stack, void *Result)
{
    P_GET_STR(Command);
    P_FINISH;
    *(FString *)Result = L"";
    FStringOutputDevice StrOut;
    if (Player)
        Player->Exec(*Command, StrOut);
    else
        GetLevel()->Engine->Exec(*Command, StrOut);
    *(FString *)Result = *StrOut;
}

// Scaffolding for the link, not part of the unit: the natives are reached
// through the GNatives table, so their addresses are taken. GPropAddr,
// GPropObject and GProperty are deliberately not escaped: retail's
// scheduling of the by-reference fetches only matches without it.
void Escape(void *);
typedef void (APlayerController::*PCNative)(FFrame &Stack, void *Result);
void Driver_efd20()
{
    Escape(&GNatives);
    Escape(&GMalloc);
    PCNative A = &APlayerController::execSetViewTarget;
    PCNative B = &APlayerController::execNativeGlobalPlayerCalcView;
    PCNative C = &APlayerController::execConsoleCommand;
    Escape(&A);
    Escape(&B);
    Escape(&C);
}
