// warnings_windows.cpp -- the feedback context of Windows, whose functions stand in its class
#include "warnings_windows.h"

// FAKEMATCH: the functions of the launcher that stand in front of the class and use strings. The compiler leaves the
// destructor of FString as a call in the class once it has met it outside. The name is invented.
#pragma inline_depth(0)
FString CopyWarning(const FString &Warning)
{
    FString Result(Warning);
    Result = Warning;
    return Result;
}
#pragma inline_depth()

// Where the launcher sends warnings and questions. The name is that of the launcher's start, invented.
FFeedbackContextWindows GWarnWindows;           // 0x111b0e24
