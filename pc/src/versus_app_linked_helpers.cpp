// versus_app_linked_helpers.cpp -- small helpers whose arguments the link passes in registers
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" {
__declspec(dllimport) double __cdecl atof(const char *Text);
double __cdecl sqrt(double Value);
}
#pragma intrinsic(sqrt)

ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Dest);

// appIsAlnum
__declspec(noinline) INT appIsAlnum(TCHAR c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

// appIsDigit
__declspec(noinline) INT appIsDigit(TCHAR c)
{
    return c >= '0' && c <= '9';
}

// appAtof
__declspec(noinline) DOUBLE appAtof(const TCHAR *Text)
{
    return atof(appToAnsi(Text, 0));
}

// FDist: the distance between two points.
__declspec(noinline) FLOAT FDist(const FVector &V1, const FVector &V2)
{
    FVector Delta = V2 - V1;
    return sqrt(Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z);
}

// Scaffolding for the link, not part of the unit.
void Driver_c9d0(const TCHAR *Text, INT *Out, const FVector *V, FLOAT *Dist)
{
    Out[0] = appIsAlnum(Text[0]);
    Out[1] = appIsAlnum(Text[1]);
    Out[2] = appIsDigit(Text[0]);
    Out[3] = appIsDigit(Text[1]);
    Dist[0] = FDist(V[0], V[1]);
    Dist[1] = FDist(V[2], V[0]);
    Dist[2] = (FLOAT)appAtof(Text);
    Dist[3] = (FLOAT)appAtof(Text + 1);
}
