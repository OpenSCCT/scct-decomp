// versus_small_leaf_functions.cpp -- small Versus functions that call nothing and name no global.
// Every class, function and member name here is an invented placeholder; the offsets, element
// sizes and constants are the binary's.

// Unk_10b9b6d0: true when Value is even.
int __stdcall Unk_10b9b6d0(int Value)
{
    return Value % 2 == 0;
}

// Unk_10b64c10: exclusive-ors each byte with its index less 0x77.
void __stdcall Unk_10b64c10(unsigned char* Bytes, int Count)
{
    int Index;

    for (Index = 0; Index < Count; Index++) {
        Bytes[Index] ^= (unsigned char)(Index - 0x77);
    }
}

struct UnkType_10b76980
{
    unsigned char* unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
};

// Unk_10b76980: clears the unk_18 bytes at unk_0 and the four counters.
void Unk_10b76980(UnkType_10b76980* Object)
{
    int Index;

    for (Index = 0; Index < Object->unk_18; Index++) {
        Object->unk_0[Index] = 0;
    }
    Object->unk_4 = 0;
    Object->unk_8 = 0;
    Object->unk_c = 0;
    Object->unk_14 = 0;
}

struct UnkElement_109caff0
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_109caff0
{
public:
    unsigned char unk_0[0xdc];
    UnkElement_109caff0* unk_dc;
    int unk_e0;

    void Unk_109caff0();
};

// UnkType_109caff0::Unk_109caff0: copies unk_4 to unk_8 in the first element where they differ.
void UnkType_109caff0::Unk_109caff0()
{
    int Index;
    UnkElement_109caff0* Element;

    for (Index = 0; Index < unk_e0; Index++) {
        Element = &unk_dc[Index];
        if (Element->unk_4 != Element->unk_8) {
            Element->unk_8 = Element->unk_4;
            return;
        }
    }
}
