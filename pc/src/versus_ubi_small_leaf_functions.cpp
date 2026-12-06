// versus_ubi_small_leaf_functions.cpp -- small functions in the ubi.com library part of Versus
// (file offsets 0x25af30 to 0x26a350) that call nothing and name no global. Visual C++ 6.0
// reproduces them; the two later compilers do not.
// Every class, function and member name here is an invented placeholder; the offsets, element
// sizes and constants are the binary's.

struct UnkElement_10b5af30
{
    unsigned char unk_0[0x18];
};

// guess: unk_20 and unk_24 are the first and last pointers of a std::vector at +0x1c.
class UnkType_10b5af30
{
public:
    unsigned char unk_0[0x20];
    UnkElement_10b5af30* unk_20;
    UnkElement_10b5af30* unk_24;
    unsigned char unk_28[0x18];
    UnkElement_10b5af30* unk_40;

    int Unk_10b5af30();
    int Unk_10b5af90();
};

// UnkType_10b5af30::Unk_10b5af30: the number of elements.
int UnkType_10b5af30::Unk_10b5af30()
{
    return unk_24 - unk_20;
}

// UnkType_10b5af30::Unk_10b5af90: selects the next element; 5 at the end.
int UnkType_10b5af30::Unk_10b5af90()
{
    if (unk_24 == unk_40) {
        return 5;
    }
    unk_40++;
    return 0;
}

struct UnkCounter_10b56a70
{
    unsigned char unk_0[0x10];
    __int64 unk_10;
};

class UnkType_10b56a70
{
public:
    unsigned char unk_0[4];
    UnkCounter_10b56a70* unk_4;

    void Unk_10b56a70();
};

// UnkType_10b56a70::Unk_10b56a70: adds one to the 64-bit count of the object at +4, if any.
void UnkType_10b56a70::Unk_10b56a70()
{
    if (unk_4) {
        unk_4->unk_10++;
    }
}

// Unk_10b6a320: true when all Count words are zero.
int __stdcall Unk_10b6a320(const unsigned int* Words, unsigned int Count)
{
    unsigned int Index;

    for (Index = 0; Index < Count; Index++) {
        if (Words[Index] != 0) {
            return 0;
        }
    }
    return 1;
}

// Unk_10b6a350: the number of words up to and including the last one that is not zero.
int __stdcall Unk_10b6a350(const unsigned int* Words, int Count)
{
    int Index;

    for (Index = Count - 1; Index >= 0; Index--) {
        if (Words[Index] != 0) {
            break;
        }
    }
    return Index + 1;
}

struct UnkValue_10b64e70
{
    int unk_0[5];
};

class UnkType_10b64e70
{
public:
    unsigned char unk_0[8];
    bool unk_8;
    unsigned char unk_9[7];
    UnkValue_10b64e70 unk_10;

    bool Unk_10b64e70(UnkValue_10b64e70* Out);
};

// UnkType_10b64e70::Unk_10b64e70: copies the 20-byte value out when the flag at +8 is set.
bool UnkType_10b64e70::Unk_10b64e70(UnkValue_10b64e70* Out)
{
    if (!unk_8) {
        return false;
    }
    *Out = unk_10;
    return true;
}

// Unk_10b68570: keeps the low Bits bits of Value.
__int64 __stdcall Unk_10b68570(__int64 Value, unsigned int Bits)
{
    if (Bits < 64) {
        return Value & ((1 << Bits) - 1);
    }
    return Value;
}
