// platform_math.cpp -- functions at file offsets 0x3cabe0 to 0x3caca0.

// A free function at VA 0x10ccabe0 that returns whether the function at VA 0x10f330c5 returns 1 for
// its double argument. The function names are invented; the addresses are the binary's.

int Unk_10f330c5(double Value);

// Unk_10ccabe0
int Unk_10ccabe0(double Value)
{
    return Unk_10f330c5(Value) == 1;
}

// A free function at VA 0x10ccac70 that returns rand() scaled by 1/32767, a float from 0 to 1. The
// function name is invented; rand is the C runtime's (its object is named in
// pc/evidence/library-functions.tsv).

extern "C" int __cdecl rand(void);

// Unk_10ccac70
float Unk_10ccac70()
{
    return rand() * (1.0f / 32767.0f);
}

// A free function at VA 0x10ccaca0 that widens its float argument to double, passes it to the
// function at VA 0x10f333d0 and returns the result converted to int. guess: rounds down (floor).
// The function names are invented; the addresses are the binary's.

double Unk_10f333d0(double Value);

// Unk_10ccaca0
int Unk_10ccaca0(float Value)
{
    return (int)Unk_10f333d0(Value);
}
