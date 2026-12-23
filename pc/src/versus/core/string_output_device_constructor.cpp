// Work item 0006: Versus RVA 0x4990-0x4b6c.
// FString helpers from Unreal Engine 2 (Core/UnTemplate.h). FString is a
// TArray<TCHAR> holding Data, ArrayNum and ArrayMax.
//
// Not matched here (link-time-generated calling conventions):
//   0x4a10 FString::operator*(const TCHAR*) const  - this passed on the stack
//   0x4ab0 FString::operator*(const FString&) const - args in EAX/ESI
//   0x4af0 FString::FString(INT, const TCHAR*)       - args in EAX/ESI
#include "string_output_device.h"

// RVA 0x4990
FString FString::operator+(const TCHAR* Str) const
{
    return FString(*this) += Str;
}

// RVA 0x4b50
FStringOutputDevice::FStringOutputDevice(const TCHAR *InStr)
    : FString(InStr)
{
}
