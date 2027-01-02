// text_natives.cpp -- script natives: joined strings, texts of the .int files, names of enumeration values
#include "script_frame.h"
#include "../core/fstring_inline.h"
#include "../core/app_text.h"
#include "../object/class.h"

// UObject::execGetEnum: the name of a value of an enumeration
void UObject::execGetEnum(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, E);
    P_GET_INT(I);
    P_FINISH;
    *(FName *)Result = NAME_None;
    if (Cast<UEnum>(E) && I >= 0 && I < Cast<UEnum>(E)->Names.Num())
        *(FName *)Result = Cast<UEnum>(E)->Names(I);
}

// UObject::execConcat_StringString: two strings in one
void UObject::execConcat_StringString(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = A + B;
}

// UObject::execAt_StringString: two strings with a blank between them
void UObject::execAt_StringString(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = A + L" " + B;
}

// UObject::execRight: the last characters of a string
void UObject::execRight(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_GET_INT(I);
    P_FINISH;
    *(FString *)Result = S.Right(I);
}

// UObject::execLocalize: the text of a key in the .int files
void UObject::execLocalize(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(SectionName);
    P_GET_STR(KeyName);
    P_GET_STR(PackageName);
    P_FINISH;
    *(FString *)Result = Localize(*SectionName, *KeyName, *PackageName, 0, 0, 1);
}
