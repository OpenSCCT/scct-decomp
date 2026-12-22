// versus_core_natives_casts.cpp -- primitive cast natives of the Versus script interpreter
#include "versus_core_natives.h"

// UObject::execByteToString
void UObject::execByteToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(B);
    *(FString *)Result = FString::Printf(L"%i", B);
}

// UObject::execIntToByte
void UObject::execIntToByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(I);
    *(BYTE *)Result = I;
}

// UObject::execIntToFloat
void UObject::execIntToFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(I);
    *(FLOAT *)Result = I;
}

// UObject::execIntToString
void UObject::execIntToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(I);
    *(FString *)Result = FString::Printf(L"%i", I);
}

// UObject::execBoolToByte
void UObject::execBoolToByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(B);
    *(BYTE *)Result = B & 1;
}

// UObject::execBoolToInt
void UObject::execBoolToInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(B);
    *(INT *)Result = B & 1;
}

// UObject::execBoolToString
void UObject::execBoolToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(B);
    *(FString *)Result = B ? GTrue : GFalse;
}

// UObject::execFloatToByte
void UObject::execFloatToByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(F);
    *(BYTE *)Result = (BYTE)F;
}

// UObject::execFloatToInt
void UObject::execFloatToInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(F);
    *(INT *)Result = (INT)F;
}

// UObject::execFloatToString
void UObject::execFloatToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(F);
    *(FString *)Result = FString::Printf(L"%.2f", F);
}

// UObject::execObjectToString
void UObject::execObjectToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, Obj);
    *(FString *)Result = Obj ? Obj->GetPathName() : L"None";
}

// UObject::execObjectToBool
void UObject::execObjectToBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, Obj);
    *(UBOOL *)Result = Obj != 0;
}

// UObject::execStringToByte
void UObject::execStringToByte(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    *(BYTE *)Result = appAtoi(*Str);
}

// UObject::execStringToInt
void UObject::execStringToInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    *(INT *)Result = appAtoi(*Str);
}

// UObject::execStringToBool
void UObject::execStringToBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    if (appStricmp(*Str, L"True") == 0 || appStricmp(*Str, GTrue) == 0) {
        *(INT *)Result = 1;
    } else if (appStricmp(*Str, L"False") == 0 || appStricmp(*Str, GFalse) == 0) {
        *(INT *)Result = 0;
    } else {
        *(INT *)Result = appAtoi(*Str) ? 1 : 0;
    }
}

// UObject::execStringToFloat
void UObject::execStringToFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    *(FLOAT *)Result = appAtof(*Str);
}

// UObject::execStringToVector
void UObject::execStringToVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);

    const TCHAR *Stream = *Str;
    FVector Value(0.0f, 0.0f, 0.0f);
    Value.X = appAtof(Stream);
    Stream = appStrstr(Stream, L",");
    if (Stream) {
        Stream++;
        Value.Y = appAtof(Stream);
        Stream = appStrstr(Stream, L",");
        if (Stream) {
            Stream++;
            Value.Z = appAtof(Stream);
        }
    }
    *(FVector *)Result = Value;
}

// UObject::execStringToRotator
void UObject::execStringToRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);

    const TCHAR *Stream = *Str;
    FRotator Rotation(0, 0, 0);
    Rotation.Pitch = appAtoi(Stream);
    Stream = appStrstr(Stream, L",");
    if (Stream) {
        Stream++;
        Rotation.Yaw = appAtoi(Stream);
        Stream = appStrstr(Stream, L",");
        if (Stream) {
            Stream++;
            Rotation.Roll = appAtoi(Stream);
        }
    }
    *(FRotator *)Result = Rotation;
}

// UObject::execVectorToString
void UObject::execVectorToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(V);
    *(FString *)Result = FString::Printf(L"%0.2f,%0.2f,%0.2f", V.X, V.Y, V.Z);
}

// UObject::execRotatorToString
void UObject::execRotatorToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(R);
    *(FString *)Result = FString::Printf(L"%i,%i,%i", R.Pitch & 65535, R.Yaw & 65535,
                                          R.Roll & 65535);
}

// Scaffolding for the link, not part of the unit.
void Driver_casts(Native *Out)
{
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
    *Out++ = &UObject::execByteToString;
    *Out++ = &UObject::execIntToByte;
    *Out++ = &UObject::execIntToFloat;
    *Out++ = &UObject::execIntToString;
    *Out++ = &UObject::execBoolToByte;
    *Out++ = &UObject::execBoolToInt;
    *Out++ = &UObject::execBoolToString;
    *Out++ = &UObject::execFloatToByte;
    *Out++ = &UObject::execFloatToInt;
    *Out++ = &UObject::execFloatToString;
    *Out++ = &UObject::execObjectToString;
    *Out++ = &UObject::execObjectToBool;
    *Out++ = &UObject::execStringToByte;
    *Out++ = &UObject::execStringToInt;
    *Out++ = &UObject::execStringToBool;
    *Out++ = &UObject::execStringToFloat;
    *Out++ = &UObject::execStringToVector;
    *Out++ = &UObject::execStringToRotator;
    *Out++ = &UObject::execVectorToString;
    *Out++ = &UObject::execRotatorToString;
}
