// switch_settings.cpp -- settings that change no body, and the program selector: allowed
#define UNICODE
#define SWITCH_SCALE 8
#define SCCT_VERSUS
#include "switch_math.h"

// Names the class.
int SettingsClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int SettingsNumber(int Value)
{
    return Value * 3;
}
