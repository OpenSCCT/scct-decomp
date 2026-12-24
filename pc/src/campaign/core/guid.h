// guid.h -- FGuid, the 128-bit identifier of a package or a class
#ifndef CAMPAIGN_CORE_GUID_H
#define CAMPAIGN_CORE_GUID_H

#include "archive.h"

// The four words are named by the script package (Core.Object.Guid).
struct FGuid {
    DWORD A;
    DWORD B;
    DWORD C;
    DWORD D;

    TCHAR *String() const;              // 0x3cc6c0

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}

    friend UBOOL operator==(const FGuid &X, const FGuid &Y)
    {
        return X.A == Y.A && X.B == Y.B && X.C == Y.C && X.D == Y.D;
    }
    friend UBOOL operator!=(const FGuid &X, const FGuid &Y)
    {
        return X.A != Y.A || X.B != Y.B || X.C != Y.C || X.D != Y.D;
    }
    friend FArchive &operator<<(FArchive &Ar, FGuid &Guid)
    {
        return Ar << Guid.A << Guid.B << Guid.C << Guid.D;
    }
};

#endif // CAMPAIGN_CORE_GUID_H
