// Work item 0398: Versus RVA 0x122620-0x122aa6, ALevelInfo script natives and helpers.

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/string_compare.h"
#include "../core/array_free.h"
#include "../engine/url.h"
#include "../actor/info.h"
#include "../object/uclass.h"
#include "../script/frame.h"

#define NULL 0
#define TEXT(s) L##s

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

class UPackageMap;

enum ELoadFlags
{
    LOAD_NoWarn = 0x0002,
    LOAD_Quiet  = 0x2000,
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

template<class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : NULL;
}

#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UTexture : public UObject
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UEngine : public UObject
{
};

class ULevel;

class UGameEngine : public UEngine
{
public:
    BYTE unk_28[0x130 - 0x28];
    ULevel *GLevel;
    ULevel *GEntry;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ULevel : public UObject
{
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;
    FURL URL;
};

// RVA 0x122620
void ALevelInfo::execGetAddressURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(TEXT("%s:%i"), *XLevel->URL.Host, XLevel->URL.Port);
}

// RVA 0x1226b0
void ALevelInfo::execIsEntry(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = 0;
    if (XLevel)
    {
        UGameEngine *GameEngine = Cast<UGameEngine>(XLevel->Engine);
        if (GameEngine)
        {
            if (GameEngine->GEntry == NULL || GameEngine->GLevel == GameEngine->GEntry)
                *(UBOOL *)Result = 1;
        }
    }
}

// RVA 0x122710
void ALevelInfo::execGetLevelBrief(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(MapName);
    P_FINISH;
    *(UTexture **)Result = GetLevelBrief(MapName);
}

// RVA 0x1227b0
UTexture *ALevelInfo::GetLevelBrief(FString MapName)
{
    if ((bool)(MapName.Right(4) == TEXT("?ERR")))
        return NULL;
    if (XLevel)
    {
        TCHAR Buffer[256];
        appSprintf(Buffer, TEXT("%s-i.Briefing"), *MapName);
        return (UTexture *)UObject::StaticLoadObject(
            UTexture::StaticClass(), NULL, Buffer, NULL, LOAD_NoWarn | LOAD_Quiet, NULL);
    }
    return NULL;
}

// RVA 0x1228e0
UTexture *ALevelInfo::GetLevelPicture(FString MapName)
{
    if ((bool)(MapName.Right(4) == TEXT("?ERR")))
        return NULL;
    if (XLevel)
    {
        TCHAR Buffer[256];
        appSprintf(Buffer, TEXT("%s-i.Menu"), *MapName);
        return (UTexture *)UObject::StaticLoadObject(
            UTexture::StaticClass(), NULL, Buffer, NULL, LOAD_NoWarn | LOAD_Quiet, NULL);
    }
    return NULL;
}

// RVA 0x122a10
void ALevelInfo::execGetLevelPicture(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(MapName);
    P_FINISH;
    *(UTexture **)Result = GetLevelPicture(MapName);
}

// Scaffolding for LTCG links, not part of the unit.
typedef void (ALevelInfo::*LevelNative)(FFrame &, RESULT_DECL);
void Escape(void *);

void Driver_122710(ALevelInfo *Self, FFrame &Stack, void *Result, FString S)
{
    LevelNative Fn = &ALevelInfo::execGetLevelBrief;
    Escape(&Fn);
    (Self->*Fn)(Stack, Result);
    Escape(Self->GetLevelBrief(S));
}

void Driver_122a10(ALevelInfo *Self, FFrame &Stack, void *Result, FString S)
{
    LevelNative Fn = &ALevelInfo::execGetLevelPicture;
    Escape(&Fn);
    (Self->*Fn)(Stack, Result);
    Escape(Self->GetLevelPicture(S));
}
