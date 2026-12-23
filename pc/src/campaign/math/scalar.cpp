// scalar.cpp -- functions at file offsets 0x725d0 to 0x1575b0.

// File offset 0x725d0, VA 0x109725d0: it limits its first float argument to the range from the
// second up to the third: it returns the second when the first is less than it, the third when the
// first is at or above the third, and the first otherwise. It has no this pointer. The class,
// method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_109725d0
{
public:
    static float UnkClamp(float Value, float Low, float High);
};

// UnkType_109725d0::UnkClamp
float UnkType_109725d0::UnkClamp(float Value, float Low, float High)
{
    if ( Value < Low )
    {
        return Low;
    }
    if ( Value < High )
    {
        return Value;
    }
    return High;
}

// Free function at VA 0x10a28dd0: returns the floor of its float argument, computed by the C
// runtime floor (VA 0x10f32390). The function name is invented; floor is named from its jump into
// the runtime's _floor_default.

extern "C" double __cdecl floor(double Value);

// Unk_10a28dd0
float Unk_10a28dd0(float Value)
{
    return (float)floor(Value);
}

// Returns the absolute value of its float argument with the x87 fabs instruction. File offset
// 0x157150, VA 0x10a57150. The class and method names are invented; the offsets are the binary's.
// fabs is the C runtime intrinsic, declared here by hand. The argument type is a guess.

class UnkType_10a57150
{
public:
    static float UnkMethod_10a57150(float value);
};

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

// UnkType_10a57150::UnkMethod_10a57150
float UnkType_10a57150::UnkMethod_10a57150(float value)
{
    return (float)fabs(value);
}

// File offset 0x1575b0, VA 0x10a575b0: it returns 1.0 when the absolute difference of its first two
// arguments is less than its third, and 0.0 otherwise. It has no this pointer. The function and
// parameter names are invented; the offset and the bytes are the binary's.

extern "C" double __cdecl fabs(double Value);

// Unk_10a575b0
float Unk_10a575b0(float First, float Second, float Tolerance)
{
    return (float)( (float)fabs(First - Second) < Tolerance );
}
