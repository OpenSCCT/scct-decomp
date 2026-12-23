// asm_evasions.cpp -- functions that dress a helper up, and some that only look like it
#include "asm_evasions.h"

// Blocked: the helper is naked.
int UseNaked(int Num)
{
    AsmNaked();
    return Num + 1;
}

// Blocked: the same, behind a macro.
int UseBare(int Num)
{
    AsmBare();
    return Num + 1;
}

// Blocked: a macro emits bytes inside the helper.
int UseHiddenBytes(int Num)
{
    AsmHiddenBytes();
    return Num + 1;
}

// Blocked: two functions share the listed name.
int UseTwice(char *Data, int Num)
{
    AsmTwice(Data);
    return Num + 1;
}

// Blocked: assembly of its own, behind a macro.
int UseHiddenBlock(char *Data, int Num)
{
    AsmFill(Data, Num);
    END_MEDIA;
    return Num + 1;
}

// Blocked: nothing but the call, behind a macro.
void OnlyMacro(char *Data, int Num)
{
    FILL_BUFFER(Data, Num);
}

// Blocked: the same, and the macro holds the arguments.
void OnlyBareMacro(char *Data, int Num)
{
    FILL_DATA;
}

// Blocked: nothing but the call and a cast.
int OnlyCast()
{
    return (int)AsmClock();
}

// Blocked: nothing but the call in parentheses.
unsigned long OnlyParentheses()
{
    return (AsmClock());
}

// Blocked: nothing but the call and a local that holds its result.
unsigned long OnlyLocal()
{
    unsigned long Time = AsmClock();
    return Time;
}

// Blocked: the same, set behind its declaration.
unsigned long OnlyAssigned()
{
    unsigned long Time;
    Time = AsmClock();
    return Time;
}

// Blocked: two calls and nothing else.
void OnlyTwoCalls(char *Data, int Num)
{
    AsmFill(Data, Num), AsmFill(Data, 4);
}

// Blocked: the call sits in the constructor of a local.
void OnlyObject()
{
    FCleared Buffer;
}

// Blocked: the call sits in a method.
void OnlyMethod(FCleared *Item, FStore *Store)
{
    Store->Clear(16);
}

// Allowed: a condition is code of its own.
void UseBehindCondition(char *Data, int Num)
{
    if (Data)
        AsmFill(Data, Num);
}

// Allowed: so is a store into an object.
void FStore::Begin()
{
    Start = AsmClock();
}

// Allowed: so is arithmetic.
int UseWithProduct(int Num, int Scale)
{
    int Product;
    AsmFill(&Product, 4);
    return Num * Scale;
}
