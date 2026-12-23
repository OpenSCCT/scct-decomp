// min_max.cpp -- functions at file offsets 0x7850 to 0x2f1f0.

// File offset 0x7850, VA 0x10907850: it limits its first integer argument to the range from the
// second up to the third, returning the second when the value is below it and the third when the
// value is at or above it. It has no this pointer. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10907850
{
public:
    static int UnkClamp(int Value, int Low, int High);
};

// UnkType_10907850::UnkClamp
int UnkType_10907850::UnkClamp(int Value, int Low, int High)
{
    if (Value < Low)
    {
        return Low;
    }
    if (Value >= High)
    {
        return High;
    }
    return Value;
}

// File offset 0x78c0, VA 0x109078c0: it returns its first float argument when that is at least the
// second, and the second otherwise. It has no this pointer. The class, method and parameter names
// are invented; the offset and the bytes are the binary's.

class UnkType_109078c0
{
public:
    static float UnkMax(float First, float Second);
};

// UnkType_109078c0::UnkMax
float UnkType_109078c0::UnkMax(float First, float Second)
{
    if (First >= Second)
    {
        return First;
    }
    return Second;
}

// File offset 0x2f1f0, VA 0x1092f1f0: it returns its first float argument when that is at most the
// second, and the second otherwise. It has no this pointer. The class, method and parameter names
// are invented; the offset and the bytes are the binary's.

class UnkType_1092f1f0
{
public:
    static float UnkMin(float First, float Second);
};

// UnkType_1092f1f0::UnkMin
float UnkType_1092f1f0::UnkMin(float First, float Second)
{
    if ( First <= Second )
    {
        return First;
    }
    return Second;
}
