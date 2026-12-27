// string_natives.cpp -- string natives of Core.Object
#include "core_natives.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
                      const TCHAR *LangExt = 0, UBOOL Optional = 0);
extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);

// UObject::execEatString: evaluates a string expression and drops the value
void UObject::execEatString(FFrame &Stack, RESULT_DECL)
{
    FString Str;
    Stack.Step(this, &Str);
}

// UObject::execConcat_StrStr
void UObject::execConcat_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = A + B;
}

// UObject::execAt_StrStr: the two strings with a space between them
void UObject::execAt_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = A + L" " + B;
}

// UObject::execLen
void UObject::execLen(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_FINISH;
    *(INT *)Result = S.Len();
}

// UObject::execInStr
void UObject::execInStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_GET_STR(A);
    P_FINISH;
    *(INT *)Result = S.InStr(*A);
}

// UObject::execMid
void UObject::execMid(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_INT(I);
    INT C = 65535;
    Stack.Step(Stack.Object, &C);
    P_FINISH;
    *(FString *)Result = A.Mid(I, C);
}

// UObject::execLess_StrStr
void UObject::execLess_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) < 0;
}

// UObject::execGreater_StrStr
void UObject::execGreater_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) > 0;
}

// UObject::execLessEqual_StrStr
void UObject::execLessEqual_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) <= 0;
}

// UObject::execGreaterEqual_StrStr
void UObject::execGreaterEqual_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) >= 0;
}

// UObject::execEqualEqual_StrStr: tells upper from lower case
void UObject::execEqualEqual_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) == 0;
}

// UObject::execComplementEqual_StrStr: equality that ignores case
void UObject::execComplementEqual_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = _wcsicmp(*A, *B) == 0;
}

// UObject::execNotEqual_StrStr
void UObject::execNotEqual_StrStr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(UBOOL *)Result = wcscmp(*A, *B) != 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_strings(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execEatString;
    *Out++ = &UObject::execConcat_StrStr;
    *Out++ = &UObject::execAt_StrStr;
    *Out++ = &UObject::execLen;
    *Out++ = &UObject::execInStr;
    *Out++ = &UObject::execMid;
    *Out++ = &UObject::execLess_StrStr;
    *Out++ = &UObject::execGreater_StrStr;
    *Out++ = &UObject::execLessEqual_StrStr;
    *Out++ = &UObject::execGreaterEqual_StrStr;
    *Out++ = &UObject::execEqualEqual_StrStr;
    *Out++ = &UObject::execComplementEqual_StrStr;
    *Out++ = &UObject::execNotEqual_StrStr;
}
