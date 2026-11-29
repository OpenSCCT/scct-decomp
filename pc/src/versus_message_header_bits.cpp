// versus_message_header_bits.cpp -- field helpers of the six-byte ubi.com GameService
// message header, at file offsets 0x25f070 to 0x25f1a0.
//
// The class, record and method names are invented; the offsets, the masks, the shifts, the
// argument sizes and the __stdcall convention are the binary's.
#include "versus_build.h"
#include <stdio.h>

struct UnkBits_10b5f070
{
    unsigned char unk_00[0x3];          // the message size, read by Unk_10b5f040
    unsigned char unk_03;               // bits 6 and 7, bit 5 and the low six bits are used
    unsigned char unk_04;
    unsigned char unk_05;               // two four-bit fields
};

class UnkType_10b5f070
{
public:
    static int __stdcall Unk_10b5f040(UnkBits_10b5f070 *Value);
    static int __stdcall GetUnk03High(UnkBits_10b5f070 *Value);
    static int __stdcall GetUnk03Low(UnkBits_10b5f070 *Value);
    static int __stdcall GetUnk05High(UnkBits_10b5f070 *Value);
    static int __stdcall GetUnk05Low(UnkBits_10b5f070 *Value);
    static void __stdcall SetUnk03High(UnkBits_10b5f070 *Value, unsigned char Bits);
    static void __stdcall SetUnk03Bit5(UnkBits_10b5f070 *Value, unsigned char Bits);
    static void __stdcall SetUnk04(UnkBits_10b5f070 *Value, unsigned char Byte);
    static void __stdcall SetUnk05High(UnkBits_10b5f070 *Value, unsigned char Bits);
    static bool __stdcall IsSizeValid(UnkBits_10b5f070 *Value, int Size);
};

// UnkType_10b5f070::GetUnk03High
int __stdcall UnkType_10b5f070::GetUnk03High(UnkBits_10b5f070 *Value)
{
    return Value->unk_03 >> 6;
}

// UnkType_10b5f070::GetUnk03Low
int __stdcall UnkType_10b5f070::GetUnk03Low(UnkBits_10b5f070 *Value)
{
    return Value->unk_03 & 0x3f;
}

// UnkType_10b5f070::GetUnk05High
int __stdcall UnkType_10b5f070::GetUnk05High(UnkBits_10b5f070 *Value)
{
    return Value->unk_05 >> 4;
}

// UnkType_10b5f070::GetUnk05Low
int __stdcall UnkType_10b5f070::GetUnk05Low(UnkBits_10b5f070 *Value)
{
    return Value->unk_05 & 0xf;
}

// UnkType_10b5f070::SetUnk03High
void __stdcall UnkType_10b5f070::SetUnk03High(UnkBits_10b5f070 *Value, unsigned char Bits)
{
    Value->unk_03 = (Value->unk_03 & 0x1f) | (Bits << 6);
}

// UnkType_10b5f070::SetUnk03Bit5
void __stdcall UnkType_10b5f070::SetUnk03Bit5(UnkBits_10b5f070 *Value, unsigned char Bits)
{
    Value->unk_03 |= Bits & 0x20;
}

// UnkType_10b5f070::SetUnk04
void __stdcall UnkType_10b5f070::SetUnk04(UnkBits_10b5f070 *Value, unsigned char Byte)
{
    Value->unk_04 = Byte;
}

// UnkType_10b5f070::SetUnk05High
void __stdcall UnkType_10b5f070::SetUnk05High(UnkBits_10b5f070 *Value, unsigned char Bits)
{
    Value->unk_05 = (Bits << 4) | (Value->unk_05 & 0xf);
}

// UnkType_10b5f070::IsSizeValid
// Rejects a buffer shorter than the header and a header whose size is out of range.
bool __stdcall UnkType_10b5f070::IsSizeValid(UnkBits_10b5f070 *Value, int Size)
{
    int lSize;

    if (Size < 6) {
        return false;
    }
    lSize = Unk_10b5f040(Value);
    if (lSize > 3000000) {
        printf("On a lSize>MAXMESSAGESIZE\n");
        return false;
    }
    if (lSize < 6) {
        printf("On a lSize<GSHEADERSIZE\n");
        return false;
    }
    return true;
}
