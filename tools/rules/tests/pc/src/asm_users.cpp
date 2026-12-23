// asm_users.cpp -- functions that use the helpers of asm_helpers.h
#include "asm_helpers.h"

struct FBuffer {
    char Data[16];
};

// Allowed: the call is one statement of an ordinary function.
int UseWithOwnCode(char *Data, int Num)
{
    int Bytes = Num * 4;
    AsmFill(Data, Bytes);
    return Bytes;
}

// Allowed: two helpers, one through a function that passes its arguments on.
unsigned long UseTwo(char *Data, int Num)
{
    if (Num > 0) {
        FillAll(Data, Num);
    }
    return AsmClock();
}

// Blocked: nothing but the call.
void OnlyCalls(char *Data, int Num)
{
    AsmFill(Data, Num);
}

// Blocked: a local and a return around the call are not code of its own.
FBuffer OnlyReturns()
{
    FBuffer Result;
    AsmFill(&Result, sizeof(FBuffer));
    return Result;
}

// Blocked: the call is two functions away.
void OnlyForwards(char *Data, int Num)
{
    FillAll(Data, Num);
}

// Blocked: assembly of its own beside the helper.
int UseBesideAssembly(char *Data, int Num)
{
    int Bytes = Num * 4;
    AsmFill(Data, Bytes);
    __asm emms
    return Bytes;
}

// Blocked: the helper is not listed.
int UseUnlisted(char *Data, int Num)
{
    AsmUnlisted(Data + Num);
    return Num + 1;
}

// Blocked: the row names a function that is not inline.
int UseOutOfLine(char *Data, int Num)
{
    AsmOutOfLine(Data + Num);
    return Num + 1;
}

// Blocked: emitted bytes are no assembly helper.
int UseEmitted(int Num)
{
    AsmEmitted();
    return Num + 1;
}

// Blocked: the helper is marked as a fakematch.
int UseMarked(char *Data, int Num)
{
    AsmMarked(Data + Num);
    return Num + 1;
}

// A class whose methods use a helper.
class FPool {
public:
    FPool() : Num(0) { AsmFill(Data, 16); }
    ~FPool() {}
    void Clear() { AsmFill(Data, 16); }
    int Grow(int Count)
    {
        Num += Count;
        AsmFill(Data, Count);
        return Num;
    }

    char Data[16];
    int Num;
};

// Allowed: it names a class whose methods use a helper, and holds no call of one.
void IgnoresPool(FPool *Pool)
{
}
