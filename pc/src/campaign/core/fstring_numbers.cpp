// fstring_numbers.cpp -- the constructors of FString from numbers, which this build leaves empty
#include "containers.h"

// FString::FString(BYTE, INT), 0x3ce400: an empty string. That the type is BYTE is not proved.
FString::FString(BYTE Value, INT Digits)
{
}

// FString::FString(signed char, INT), 0x3ce410: an empty string. The type is not proved.
FString::FString(signed char Value, INT Digits)
{
}

// FString::FString(_WORD, INT), 0x3ce420: an empty string. The type is not proved.
FString::FString(_WORD Value, INT Digits)
{
}

// FString::FString(short, INT), 0x3ce430: an empty string. The type is not proved.
FString::FString(short Value, INT Digits)
{
}

// FString::FString(INT, INT), 0x3ce440: an empty string. The script natives pass 0 and 1.
FString::FString(INT Value, INT Digits)
{
}

// FString::FString(DWORD, INT), 0x3ce450: an empty string. The type is not proved.
FString::FString(DWORD Value, INT Digits)
{
}

// FString::FString(FLOAT, INT, INT, INT), 0x3ce460: an empty string. It takes four words.
FString::FString(FLOAT Value, INT Digits, INT RightDigits, INT Option4)
{
}

// FString::FString(DOUBLE, INT, INT, INT), 0x3ce470: an empty string. It takes five words.
FString::FString(DOUBLE Value, INT Digits, INT RightDigits, INT Option4)
{
}
