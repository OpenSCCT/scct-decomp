// packed_name_folder.cpp -- the names under which files are packed behind another one. All names here are invented.
#include "compiled_out_check.h"
#include "containers.h"

// FString::operator*: a folder and a name joined. Retail has it in line here and as a function at 0x1c110. The
// assertions are inferred: with them the compiler leaves the destructor of the string between as a call.
inline FString FString::operator*(const TCHAR *Str) const
{
    check(Str);
    check(Num() >= 0);
    return FString(*this) *= Str;
}

// NormalizePackedName (0x3d0120): a name without the step out of the folder of the program, or with that folder in front
FString NormalizePackedName(const TCHAR *Name)
{
    return Name[0] == '.' && Name[1] == '.' && (Name[2] == '\\' || Name[2] == '/')
        ? FString(Name + 3)
        : FString(L"System") * Name;
}
