// versus_app_init_link.cpp -- functions with double locals, linked in as context for appInit
//
// The link keeps the stack aligned to eight bytes at a call to such a function. It pads the frame of
// the caller for it, and gives that caller no tail jump. Never a unit of its own.
extern double GSecondsPerCycle;
void Escape(double *Value);

#pragma optimize("", off)

// FAKEMATCH: the original is the start-up of the platform layer, 0xe980. Only what decides its
// caller's frame is here: it is unoptimised, has an exception frame and keeps double locals.
void appPlatformInit()
{
    double Clocks = 1.0;
    try {
        Escape(&Clocks);
        GSecondsPerCycle = Clocks + 1.0;
    } catch (...) {
        GSecondsPerCycle = 1.0;
    }
}

#pragma optimize("", on)

// Scaffolding for the driver: three functions that keep a double local.
__declspec(noinline) void DoubleUser1()
{
    double Value = 1.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 1.0;
}

__declspec(noinline) void DoubleUser2()
{
    double Value = 2.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 2.0;
}

__declspec(noinline) void DoubleUser3()
{
    double Value = 3.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 3.0;
}
