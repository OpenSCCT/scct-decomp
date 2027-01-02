// string_list_copy.cpp -- the copy of a list of strings
#include "containers.h"
#include "compiled_out_check.h"

// In retail the constructor below calls these two. Without a body in view they stay calls.
template<> void TArrayStorage<FString>::Resize(INT ElementSize);                // 0x9660
template<> INT TArrayStorage<FString>::Add(INT Count, INT ElementSize);         // 0xd4a0

// TArray<FString>::TArray: copies each string of another list. The template's name is that of containers.h, whose
// constructor this repeats with the assertions that keep the copy constructor of FString (0xb9a0) a call.
template<> TArray<FString>::TArray(const TArray<FString> &Other)
    : TArrayStorage<FString>(Other.ArrayNum, sizeof(FString))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++) {
        check(i >= 0);
        check(i < Other.ArrayNum);
        new (*this) FString(Other(i));
    }
}

template TArray<FString>::TArray(const TArray<FString> &Other);
