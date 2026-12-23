// versus_core_guid.h -- FGuid, the 128-bit identifier of a package or class
#ifndef VERSUS_CORE_GUID_H
#define VERSUS_CORE_GUID_H

#include "unreal_types.h"

class FArchive;

// The four words are named by the script package (Core.Object.Guid).
struct FGuid {
    DWORD A;
    DWORD B;
    DWORD C;
    DWORD D;

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}
    // The 32 hexadecimal digits, written to Buffer (versus_core_guid_text.h).
    TCHAR *String(TCHAR *Buffer) const;

    friend UBOOL operator==(const FGuid &X, const FGuid &Y)
    {
        return X.A == Y.A && X.B == Y.B && X.C == Y.C && X.D == Y.D;
    }
    friend UBOOL operator!=(const FGuid &X, const FGuid &Y)
    {
        return X.A != Y.A || X.B != Y.B || X.C != Y.C || X.D != Y.D;
    }
    friend FArchive &operator<<(FArchive &Ar, FGuid &Guid);
};

#endif // VERSUS_CORE_GUID_H
