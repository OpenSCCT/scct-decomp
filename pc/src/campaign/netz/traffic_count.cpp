// traffic_count.cpp -- counts the bytes that the stations of the co-op session exchange
#include "session_object_views.h"

// TrafficCount::operator+= (0x5c5b0): adds to the count. The name of the class is invented.
TrafficCount TrafficCount::operator+=(INT Bytes)
{
    *this = *this + Bytes;
    return *this;
}

// CountTraffic (0x5d080): adds the parts of a vector to one of the two counts. The name is
// invented.
void CountTraffic(const TCHAR *Name, const FVector *Value, UBOOL bFirst)
{
    if (Value && Name) {
        INT Sum = (INT)Value->X + (INT)Value->Y + (INT)Value->Z;
        if (bFirst)
            GTrafficA += Sum;
        else
            GTrafficB += Sum;
    }
}

// CountTraffic (0x5d0f0): adds the parts of a rotation to one of the two counts. The name is
// invented.
void CountTraffic(const TCHAR *Name, const FRotator *Value, UBOOL bFirst)
{
    if (Value && Name) {
        INT Sum = Value->Pitch + Value->Yaw + Value->Roll;
        if (bFirst)
            GTrafficA += Sum;
        else
            GTrafficB += Sum;
    }
}

// ResetTraffic (0x5d150): sets both counts to 0. The name is invented.
void ResetTraffic()
{
    GTrafficA = 0;
    GTrafficB = 0;
}
