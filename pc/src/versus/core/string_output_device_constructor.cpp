// string_output_device_constructor.cpp -- FString::operator+,
// FStringOutputDevice::FStringOutputDevice
// FString helpers from Unreal Engine 2 (Core/UnTemplate.h). FString is a TArray<TCHAR> holding
// Data, ArrayNum and ArrayMax.
// FString::operator*(const TCHAR*) const

#include "string_output_device.h"

// FString::operator+
FString FString::operator+(const TCHAR* Str) const
{
    return FString(*this) += Str;
}

// FStringOutputDevice::FStringOutputDevice
FStringOutputDevice::FStringOutputDevice(const TCHAR *InStr)
    : FString(InStr)
{
}
