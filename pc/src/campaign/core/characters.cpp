// characters.cpp -- functions at file offsets 0x13c0 to 0x1a3fc0.

// File offset 0x13c0, VA 0x109013c0: it subtracts 0x20 from the values 0x61-0x7a and 0xe0-0xfd (the
// ASCII lowercase letters and the Latin-1 range above them), and returns every other value
// unchanged, widened to int. It has no this pointer. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_109013c0
{
public:
    static int ToUpperChar(unsigned short Value);
};

// UnkType_109013c0::ToUpperChar
int UnkType_109013c0::ToUpperChar(unsigned short Value)
{
    if ( Value >= 0x61 && ( Value <= 0x7a || Value >= 0xe0 ) && Value <= 0xfd )
    {
        return Value - 0x20;
    }
    return Value;
}

// File offset 0x9190, VA 0x10909190: it adds 0x20 to the values 0x41-0x5a and 0xc0-0xdd (the ASCII
// uppercase letters and the Latin-1 range above them), and returns every other value unchanged,
// widened to int. It has no this pointer. The class, method and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_10909190
{
public:
    static int ToLowerChar(unsigned short Value);
};

// UnkType_10909190::ToLowerChar
int UnkType_10909190::ToLowerChar(unsigned short Value)
{
    if ( ( Value >= 0x41 && Value <= 0x5a ) || ( Value >= 0xc0 && Value <= 0xdd ) )
    {
        return Value + 0x20;
    }
    return Value;
}

// File offset 0x65920, VA 0x10965920: it returns 1 when its unsigned short argument is an ASCII
// digit, and 0 otherwise. It has no this pointer. The class, method and parameter names are
// invented; the offset and the bytes are the binary's.

class UnkType_10965920
{
public:
    static int UnkIsDigit(unsigned short Value);
};

// UnkType_10965920::UnkIsDigit
int UnkType_10965920::UnkIsDigit(unsigned short Value)
{
    if ( Value >= 0x30 && Value <= 0x39 )
    {
        return 1;
    }
    return 0;
}

// Returns 1 when the 16-bit character argument is an ASCII letter or digit, otherwise 0. File
// offset 0x1a3fc0, VA 0x10aa3fc0. The class and method names are invented; the offsets are the
// binary's. The character type is a guess.

class UnkType_10aa3fc0
{
public:
    static int UnkMethod_10aa3fc0(unsigned short c);
};

// UnkType_10aa3fc0::UnkMethod_10aa3fc0
int UnkType_10aa3fc0::UnkMethod_10aa3fc0(unsigned short c)
{
    if (c >= 'a' && c <= 'z')
        return 1;
    if (c >= 'A' && c <= 'Z')
        return 1;
    if (c >= '0' && c <= '9')
        return 1;
    return 0;
}
