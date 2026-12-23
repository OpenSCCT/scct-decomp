// switch_spelled.cpp -- a macro with parameters, a comment and a continued line, tested by defined( )
  #  define /* a comment */ \
    SWITCH_LIKE_FUNCTION( Value ) ( Value )
#include "switch_math.h"

// Names the class.
int SpelledClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int SpelledNumber(int Value)
{
    return Value * 3;
}
