// string_natives.cpp -- string natives of Core.Object
#include "core_natives.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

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

// UObject::execPSX2NetCnfGetCombinationList: a console service this build does not have
void UObject::execPSX2NetCnfGetCombinationList(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Netdb);
    P_FINISH;
    *(INT *)Result = 0;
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
    *Out++ = &UObject::execPSX2NetCnfGetCombinationList;
}
