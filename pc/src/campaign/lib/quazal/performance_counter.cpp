// performance_counter.cpp -- functions at file offsets 0x4ab240 to 0x4ab270.

#include "quazal_globals.h"

// File offset 0x4ab240, VA 0x10dab240: it stores the current value of the performance counter from
// QueryPerformanceCounter in Count. The function and parameter names are invented; the offset and
// the bytes are the binary's.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64* Count);

// Unk_10dab240
void Unk_10dab240(__int64* Count)
{
    __int64 Now;

    QueryPerformanceCounter(&Now);
    *Count = Now;
}

// File offset 0x4ab270, VA 0x10dab270: it returns the performance counter frequency, which it reads
// with QueryPerformanceFrequency into the global at 0x1131b17c the first time, setting the flag at
// 0x1131b184. The function and global names are invented; the offset and the bytes are the
// binary's.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64* Frequency);

// Unk_10dab270
__int64 Unk_10dab270()
{
    if ( !GUnk_1131b184 )
    {
        QueryPerformanceFrequency(&GUnk_1131b17c);
        GUnk_1131b184 = true;
    }
    return GUnk_1131b17c;
}
