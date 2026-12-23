// string_compare.h -- the comparisons of FString for the functions that have it in line
#ifndef VERSUS_CORE_STRING_COMPARE_H
#define VERSUS_CORE_STRING_COMPARE_H

#include "containers.h"

INT appStricmp(const TCHAR *A, const TCHAR *B);

inline UBOOL FString::operator==(const FString &Other) const { return appStricmp(**this, *Other) == 0; }
inline UBOOL FString::operator==(const TCHAR *Other) const { return appStricmp(**this, Other) == 0; }
inline UBOOL FString::operator!=(const FString &Other) const { return appStricmp(**this, *Other) != 0; }
inline UBOOL FString::operator!=(const TCHAR *Other) const { return appStricmp(**this, Other) != 0; }

#endif
