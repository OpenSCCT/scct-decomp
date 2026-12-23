// performance_timer.cpp -- functions at file offsets 0x4fb740 to 0x4fbc00.

#include "../win32/kernel32.h"

// File offset 0x4fb740, VA 0x10dfb740: it returns the current value of the performance counter from
// QueryPerformanceCounter. The function name is invented; the offset and the bytes are the
// binary's.

// Unk_10dfb740
__int64 Unk_10dfb740()
{
    LARGE_INTEGER Count;

    QueryPerformanceCounter(&Count);
    return Count.QuadPart;
}

// Constructor at VA 0x10dfbc00: stores the performance-counter frequency from
// QueryPerformanceFrequency at 0x0 and 1000 over it, the milliseconds per count, at 0x8. The class
// and member names are invented; the import is named by the retail import table.

class UnkType_10dfbc00
{
public:
    UnkType_10dfbc00();

private:
    LARGE_INTEGER unk_0;
    double unk_8;
};

// UnkType_10dfbc00::UnkType_10dfbc00
UnkType_10dfbc00::UnkType_10dfbc00()
{
    QueryPerformanceFrequency(&unk_0);
    unk_8 = 1000.0 / unk_0.QuadPart;
}
