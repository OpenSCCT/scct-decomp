// campaign_leaf_3ee480.cpp -- method at VA 0x10cee480: returns the free function at VA 0x10ccabd0
// for Value and the natural logarithm of Bias over that of 0.5 (Value raised to that power, if
// 0x10ccabd0 is a power function). It does not read its this pointer. The class, method and
// parameter names are invented; appLoge is the engine's, and the constant and the address are the
// binary's.

#include "unreal_math.h"

DOUBLE Unk_10ccabd0(DOUBLE First, DOUBLE Second);

class UnkType_10cee480
{
public:
    FLOAT Unk_10cee480(FLOAT Bias, FLOAT Value);
};

// UnkType_10cee480::Unk_10cee480
FLOAT UnkType_10cee480::Unk_10cee480(FLOAT Bias, FLOAT Value)
{
    return Unk_10ccabd0(Value, appLoge(Bias) / appLoge(0.5));
}
