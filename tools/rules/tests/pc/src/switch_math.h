// switch_math.h -- one header whose function bodies depend on macros, for the switch fixtures
#ifndef SWITCH_MATH_H
#define SWITCH_MATH_H

// The spelling that says whether a call is expanded.
#ifndef SWITCH_ADD_CALL
#define SWITCH_ADD_CALL
#endif

// A default the source may replace. It holds no function.
#ifndef SWITCH_SCALE
#define SWITCH_SCALE 4
#endif

// A body in the text of a macro.
#ifndef SWITCH_MIRROR_BODY
#define SWITCH_MIRROR_BODY { return FSwitchVector(-X); }
#endif

// A macro that follows from another one.
#ifdef SWITCH_NO_LENGTH
#define SWITCH_LENGTH_ELSEWHERE
#endif

class FSwitchVector {
public:
    int X;

#ifdef SWITCH_COPY_CALLED
    FSwitchVector(const FSwitchVector &Other);
#endif
    FSwitchVector(int InX) : X(InX) {}

#ifndef SWITCH_IS_ZERO_CALLED
    int IsZero() const { return X == 0; }
#else
    int IsZero() const;
#endif

#if !defined ( SWITCH_LIKE_FUNCTION ) && !defined(SWITCH_NEVER_SET)
    int Scaled() const { return X * SWITCH_SCALE; }
#endif

    int Length() const
#ifdef SWITCH_LENGTH_ELSEWHERE
    ;
#else
    {
        return X < 0 ? -X : X;
    }
#endif

    int Sum(int Other) const
    {
#ifdef SWITCH_SUM_OTHER
        return SumOther(Other);
#else
        return X + Other;
#endif
    }
    int SumOther(int Other) const;

    FSwitchVector Mirror() const SWITCH_MIRROR_BODY
};

// The operands stand for an operator: "A + B" does not name it.
SWITCH_ADD_CALL inline FSwitchVector operator+(const FSwitchVector &A, const FSwitchVector &B)
{
    return FSwitchVector(A.X + B.X);
}

// A function without a class is told by its own name.
#ifndef SWITCH_HALF_CALLED
inline int Half(int Value)
{
    return Value / 2;
}
#else
int Half(int Value);
#endif

// A header that is read in one state only.
#ifndef SWITCH_NO_TWICE
#include "switch_twice.h"
#endif

// Which program is compiled is no switch, whatever it selects.
#ifdef SCCT_VERSUS
// The second program's own.
inline int Program(int Value)
{
    return Value + 2;
}
#else
// The first program's own.
inline int Program(int Value)
{
    return Value + 1;
}
#endif

// A toolkit setting that selects a type, not a function.
#ifdef UNICODE
typedef unsigned short SwitchChar;
#else
typedef char SwitchChar;
#endif

#endif
