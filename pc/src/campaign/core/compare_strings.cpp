// compare_strings.cpp -- the order of two strings, for the runtime's sort
#include "containers.h"

// CompareStrings (0x3d24d0): the elements are pointers to strings. The name is that of Versus.
INT __cdecl CompareStrings(const void *A, const void *B)
{
    return appStricmp(***(const FString **)A, ***(const FString **)B);
}
