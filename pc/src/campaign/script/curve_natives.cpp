// curve_natives.cpp -- script natives: Bias, RandBias and Gain, curves between 0 and 1
//
// The program calls the same curves itself. The scripts name the functions and their parameters.
#include "script_frame.h"
#include "../math/app_math.h"
#include "../math/core_math.h"

// UObject::Bias: a curve from 0 to 1 that has the value B in the middle
FLOAT UObject::Bias(FLOAT B, FLOAT T)
{
    return appPow(T, appLoge(B) / appLoge(0.5));
}

// UObject::execBias
void UObject::execBias(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(B);
    P_GET_FLOAT(T);
    P_FINISH;
    *(FLOAT *)Result = Bias(B, T);
}

// UObject::RandBias: a random value up to MaxValue, spread so that half of them lie below BiasValue
FLOAT UObject::RandBias(FLOAT BiasValue, FLOAT MaxValue)
{
    return Bias(BiasValue / MaxValue, appFrand()) * MaxValue;
}

// UObject::execRandBias
void UObject::execRandBias(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(BiasValue);
    P_GET_FLOAT(MaxValue);
    P_FINISH;
    *(FLOAT *)Result = RandBias(BiasValue, MaxValue);
}

// UObject::Gain: two halves of a bias curve
FLOAT UObject::Gain(FLOAT G, FLOAT T)
{
    if (G > 0.5)
        return Bias(1.f - G, 2.f * T) * 0.5f;
    else
        return (1.f - Bias(1.f - G, 2.f - 2.f * T)) * 0.5f;
}

// UObject::execGain: reads its parameters without P_FINISH
void UObject::execGain(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(G);
    P_GET_FLOAT(T);
    *(FLOAT *)Result = Gain(G, T);
}
