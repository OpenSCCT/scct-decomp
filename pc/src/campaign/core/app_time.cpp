// app_time.cpp -- functions at file offsets 0x3d1a20 to 0x3d2320.

// A free function at VA 0x10cd1a20 that calls the Win32 Sleep with its argument times 1000,
// converted to an integer: it sleeps for a number of seconds. The function and parameter names are
// invented; Sleep is the import's name.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long Milliseconds);

// Unk_10cd1a20
void Unk_10cd1a20(float Seconds)
{
    Sleep((unsigned long)(Seconds * 1000.0));
}

// A free function at VA 0x10cd2320 that passes its argument and the constant 0x23 to the function
// at VA 0x10cd0f40. The names are invented; the addresses and the constant are the binary's.

void Unk_10cd0f40(int Value, int Code);

// Unk_10cd2320
void Unk_10cd2320(int Value)
{
    Unk_10cd0f40(Value, 0x23);
}
