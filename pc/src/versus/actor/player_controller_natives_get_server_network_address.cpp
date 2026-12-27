// Work item 0397: Versus RVA 0x122360-0x12261c
// APlayerController::execGetPBConnectStatus, execGetServerNetworkAddress,
// execCopyToClipboard, execPasteFromClipboard;
// ALevelInfo::execDetailChange, execGetLocalURL.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "detail_mode.h"
#include "../engine/url.h"
#include "controller.h"
#include "game_info.h"
#include "../net/net_driver.h"
#include "../script/frame.h"

typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef void *HGLOBAL;


extern "C" __declspec(dllimport) HWND __stdcall GetActiveWindow();
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(HWND);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) HANDLE __stdcall SetClipboardData(unsigned int, HANDLE);
extern "C" __declspec(dllimport) HGLOBAL __stdcall GlobalAlloc(unsigned int, DWORD);
extern "C" __declspec(dllimport) size_t __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline TCHAR *appStrcpy(TCHAR *D, const TCHAR *S) { return wcscpy(D, S); }
inline INT appStricmp(const TCHAR *S1, const TCHAR *S2) { return _wcsicmp(S1, S2); }

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var)  FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH        Stack.Code++

class ULevel {
public:
    BYTE        unk_00[0x2c];
    AActor    **ActorsData;       // +0x2c
    INT         ActorsNum;        // +0x30
    INT         ActorsMax;        // +0x34
    BYTE        unk_38[0xb4];
    UNetDriver *NetDriver;        // +0xec
    BYTE        unk_f0[0x4];
    FURL        URL;              // +0xf4

    void DetailChange(EDetailMode NewDetailMode);
};

void appClipboardCopy(const TCHAR *Str);
FString appClipboardPaste();

// RVA 0x122360: APlayerController::execGetPBConnectStatus
void APlayerController::execGetPBConnectStatus(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = L"";
}

// RVA 0x122380: APlayerController::execGetServerNetworkAddress
void APlayerController::execGetServerNetworkAddress(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (GetLevel() && GetLevel()->NetDriver && GetLevel()->NetDriver->ServerConnection)
        *(FString *)Result = GetLevel()->NetDriver->ServerConnection->LowLevelGetRemoteAddress();
    else
        *(FString *)Result = L"";
}

// RVA 0x122430: APlayerController::execCopyToClipboard
void APlayerController::execCopyToClipboard(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_FINISH;
    appClipboardCopy(*Text);
}

// RVA 0x1224c0: APlayerController::execPasteFromClipboard
void APlayerController::execPasteFromClipboard(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_FINISH;
    *(FString *)Result = appClipboardPaste();
}

// RVA 0x122560: ALevelInfo::execDetailChange
void ALevelInfo::execDetailChange(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewDetailMode);
    P_FINISH;
    XLevel->DetailChange((EDetailMode)NewDetailMode);
}

// RVA 0x1225b0: ALevelInfo::execGetLocalURL
void ALevelInfo::execGetLocalURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = XLevel->URL.String();
}

// ---------------------------------------------------------------------------
// Scaffolding for LTCG links, not part of the unit.
// Retail linked these /GL callers together with their /GL callees, so LINK
// /LTCG assigned custom calling conventions to the callees below. Defining
// the callees here (with __declspec(noinline) so retail call sites stay out
// of line) lets LINK /LTCG assign the same calling conventions.
// ---------------------------------------------------------------------------

#define GMEM_DDESHARE  0x2000
#define CF_UNICODETEXT 13

// Exact retail body of FString::operator=(const TCHAR *) (core/string_operators.cpp).
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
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

// Exact retail body of appClipboardCopy (core/platform_windows.cpp).
__declspec(noinline) void appClipboardCopy(const TCHAR *Str)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        HGLOBAL GlobalMem = GlobalAlloc(GMEM_DDESHARE, sizeof(TCHAR) * (appStrlen(Str) + 1));
        appStrcpy((TCHAR *)GlobalMem, Str);
        SetClipboardData(CF_UNICODETEXT, GlobalMem);
        CloseClipboard();
    }
}

extern void *GDetailResetTarget;
void __stdcall ResetDetailState(void *);

// Retail body of ULevel::DetailChange (RVA 0xf5660).
__declspec(noinline) void ULevel::DetailChange(EDetailMode NewDetailMode)
{
    ResetDetailState(&GDetailResetTarget);
    ALevelInfo *Info = (ALevelInfo *)ActorsData[0];
    Info->DetailMode = (BYTE)NewDetailMode;
    Info = (ALevelInfo *)ActorsData[0];
    if (Info->Game)
        Info->Game->ProcessEvent(Info->Game->FindFunctionChecked(0xc84, 0), 0, 0);
    for (INT i = 0; i < ActorsNum; i++) {
        if (ActorsData[i])
            ActorsData[i]->StaticFilterState = 0;
    }
}

extern FString GDefaultProtocol;
extern FString GDefaultHost;
extern INT     GDefaultPort;
extern const TCHAR FURL_Question[];
extern const TCHAR FURL_Hash[];
FString __cdecl appItoa(INT Value);

// UE2 FURL::String body (triggers LTCG stack-passed `this` with `ret 0xc`).
static inline void AppendStr(FString &Dst, const TCHAR *Str)
{
    if (*Str) {
        if (Dst.ArrayNum) {
            INT Index = Dst.ArrayNum - 1;
            Dst.FArray::Add(appStrlen(Str), sizeof(TCHAR));
            appStrcpy(&Dst(Index), Str);
        } else {
            Dst.FArray::Add(appStrlen(Str) + 1, sizeof(TCHAR));
            appStrcpy(&Dst(0), Str);
        }
    }
}

__declspec(noinline) FString FURL::String(UBOOL FullyQualified) const
{
    FString Result;
    if (appStricmp(*Protocol, *GDefaultProtocol) != 0 || FullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != GDefaultHost)
            Result += L"//";
    }
    if (appStricmp(*Host, *GDefaultHost) != 0 || Port != GDefaultPort) {
        Result += *Host;
        if (Port != GDefaultPort) {
            Result += L":";
            Result += *appItoa(Port);
        }
        Result += L"/";
    }
    Result += *Map;
    for (INT i = 0; i < Op.Num(); i++) {
        AppendStr(Result, FURL_Question);
        AppendStr(Result, *Op(i));
    }
    if (Portal.ArrayNum) {
        AppendStr(Result, FURL_Hash);
        Result += *Portal;
    }
    return Result;
}

void Escape(void *);

void Driver_122360(APlayerController *PC, FFrame *S, void *R, FString *Str, const TCHAR *T)
{
    void (APlayerController::*Fn)(FFrame &, RESULT_DECL) = &APlayerController::execGetPBConnectStatus;
    Escape(&Fn);
    Escape(&GMalloc);
    *Str = T;
    PC->execGetPBConnectStatus(*S, R);
}

void Driver_122380(APlayerController *PC, FFrame *S, void *R, FString *Str, const TCHAR *T)
{
    void (APlayerController::*Fn)(FFrame &, RESULT_DECL) = &APlayerController::execGetServerNetworkAddress;
    Escape(&Fn);
    Escape(&GMalloc);
    *Str = T;
    PC->execGetServerNetworkAddress(*S, R);
}

void Driver_122430(APlayerController *PC, FFrame *S, void *R, const TCHAR *T)
{
    void (APlayerController::*Fn)(FFrame &, RESULT_DECL) = &APlayerController::execCopyToClipboard;
    Escape(&Fn);
    Escape(&GNatives);
    appClipboardCopy(T);
    PC->execCopyToClipboard(*S, R);
}

void Driver_122560(ALevelInfo *LI, FFrame *S, void *R, ULevel *L, EDetailMode M)
{
    void (ALevelInfo::*Fn)(FFrame &, RESULT_DECL) = &ALevelInfo::execDetailChange;
    Escape(&Fn);
    Escape(&GNatives);
    L->DetailChange(M);
    LI->execDetailChange(*S, R);
}

void Driver_1225b0(ALevelInfo *LI, FFrame *S, void *R, FURL *U, FString *Out)
{
    void (ALevelInfo::*Fn)(FFrame &, RESULT_DECL) = &ALevelInfo::execGetLocalURL;
    Escape(&Fn);
    Escape(&GMalloc);
    Escape(&GDefaultProtocol);
    Escape(&GDefaultHost);
    Escape(&GDefaultPort);
    *Out = U->String(1);
    *Out = U->String(0);
    FURL Local;
    Escape(&Local);
    *Out = Local.String(0);
    *Out = Local.String(1);
    LI->execGetLocalURL(*S, R);
}
