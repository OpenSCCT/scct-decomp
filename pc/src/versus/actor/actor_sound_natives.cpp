// Work item 0017: Versus RVA 0x1259b0-0x125d06, AActor audio script natives.
//   0x1259b0 AActor::execGetAllPlayingSounds
//   0x125b80 AActor::execSetAudioZoom
//   0x125c00 AActor::execSetWeirdEffect
//   0x125c60 AActor::execPlayMusic

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/core_globals.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_empty.h"
#include "../core/array_clear.h"
#include "../sound/audio_subsystem.h"

#define RESULT_DECL void *const Result

class UProperty;
class USound;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame
{
    void *VfTable;
    void *Node;         // +0x04
    UObject *Object;    // +0x08
    BYTE *Code;         // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
    __forceinline void StepRef(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        GPropAddr = 0;
        (Context->*GNatives[B])(*this, Result);
    }
};

class UEngine
{
public:
    BYTE unk_00[0x34];
    UAudioSubsystem *Audio; // +0x34
};

class ULevel
{
public:
    BYTE unk_00[0xf0];
    UEngine *Engine;        // +0xf0
};

class AActor : public UObject
{
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;         // +0x1a4

    void execGetAllPlayingSounds(FFrame &Stack, RESULT_DECL);
    void execSetAudioZoom(FFrame &Stack, RESULT_DECL);
    void execSetWeirdEffect(FFrame &Stack, RESULT_DECL);
    void execPlayMusic(FFrame &Stack, RESULT_DECL);
};

// Command-line query helpers (Core UnMisc.cpp / appCmdLine).
inline const TCHAR *appCmdLine() { return GCmdLine; }

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *S);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(
    const TCHAR *A, const TCHAR *B, unsigned int Count);
inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return _wcsnicmp(A, B, Count);
}

#pragma auto_inline(off)
// 0x11f90: UE2 appStrfind (Str in EAX).
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find)
{
    UBOOL Alnum = 0;
    TCHAR f = (*Find < 'a' || *Find > 'z') ? (*Find) : (*Find + 'A' - 'a');
    INT Length = appStrlen(Find++) - 1;
    TCHAR c = *Str++;
    while (c)
    {
        if (c >= 'a' && c <= 'z')
            c += 'A' - 'a';
        if (!Alnum && c == f && !appStrnicmp(Str, Find, Length))
            return Str - 1;
        Alnum = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        c = *Str++;
    }
    return 0;
}

// 0x121c0: UE2 ParseParam (Stream in EDI, Param in ESI).
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream)
    {
        while ((Start = appStrfind(Start + 1, Param)) != 0)
        {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
#pragma auto_inline(on)

#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_ARRAY_REF(Type, Var) \
    Type Var##T[256]; \
    Stack.StepRef(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T
#define P_FINISH Stack.Code++

// RVA 0x1259b0: AActor::execGetAllPlayingSounds
void AActor::execGetAllPlayingSounds(FFrame &Stack, RESULT_DECL)
{
    P_GET_ARRAY_REF(TArray<FVector>, Locations);
    P_GET_ARRAY_REF(TArray<INT>, Ids);
    P_FINISH;

    ULevel *Level = XLevel;
    if (Level->Engine->Audio)
    {
        Level->Engine->Audio->GetAllPlayingSounds(Locations, Ids);
    }
    else
    {
        Locations->Empty(0);
        Ids->Empty(0);
    }
}

// RVA 0x125b80: AActor::execSetAudioZoom
void AActor::execSetAudioZoom(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_OPTX(Zoom, -1.0f);
    P_FINISH;

    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
    {
        if (Zoom >= 0.0f)
            Audio->SetZoom(Zoom);
        else
            Audio->UpdateRadius(0);
    }
}

// RVA 0x125c00: AActor::execSetWeirdEffect
void AActor::execSetWeirdEffect(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Effect);
    P_FINISH;

    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->SetWeirdEffect(Effect);
}

// RVA 0x125c60: AActor::execPlayMusic
void AActor::execPlayMusic(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Song);
    P_GET_FLOAT(FadeInTime);
    P_FINISH;

    if (ParseParam(appCmdLine(), L"nomusic"))
    {
        *(INT *)Result = 0;
        return;
    }

    INT Ret = 0;
    if (XLevel->Engine->Audio)
        Ret = XLevel->Engine->Audio->PlayMusic(Song, FadeInTime);
    *(INT *)Result = Ret;
}

// Scaffolding for LTCG link of execPlayMusic, not part of the unit.
void Escape(void *);
void Escape(UBOOL);
typedef void (AActor::*ActorNative)(FFrame &Stack, RESULT_DECL);
void Driver_125c60(ActorNative *Out, const TCHAR *S, const TCHAR *P)
{
    *Out = &AActor::execPlayMusic;
    Escape(GNatives);
    Escape(GCmdLine);
    Escape(ParseParam(S, P));
}
