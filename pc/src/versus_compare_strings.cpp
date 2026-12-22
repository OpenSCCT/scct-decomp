// versus_compare_strings.cpp -- the order of two strings, for the runtime's sort
#include "versus_core_misc.h"

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// CompareStrings: the elements are pointers to strings
INT __cdecl CompareStrings(const void *A, const void *B)
{
    return appStricmp(***(const FString **)A, ***(const FString **)B);
}
