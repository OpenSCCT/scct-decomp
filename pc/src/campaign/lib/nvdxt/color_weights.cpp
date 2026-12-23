// color_weights.cpp -- functions at file offsets 0x64bc10 to 0x64bc30.

// Free function at VA 0x10f4bc10: calls the cdecl function at VA 0x10f4bb80 with three float
// arguments of 1.0. All names are invented.

void Unk_10f4bb80(float First, float Second, float Third);

// Unk_10f4bc10
void Unk_10f4bc10()
{
    Unk_10f4bb80(1.0f, 1.0f, 1.0f);
}

// Free function at VA 0x10f4bc30: calls the cdecl function at VA 0x10f4bb80 with the floats 0.309,
// 0.609 and 0.082. guess: red, green and blue luminance weights. All names are invented.

// Unk_10f4bc30
void Unk_10f4bc30()
{
    Unk_10f4bb80(0.309f, 0.609f, 0.082f);
}
