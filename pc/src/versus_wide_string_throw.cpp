// versus_wide_string_throw.cpp -- how the wide string class reports a failed call
//
// Names are ours.
#include "versus_wide_string.h"

// What is thrown: the result of the call that failed.
struct FResultException {
    FResultException(long InResult) : Result(InResult) {}
    long Result;
};

// ThrowResult
__declspec(noreturn) void ThrowResult(long Result)
{
    throw FResultException(Result);
}
