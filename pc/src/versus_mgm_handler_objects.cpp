// versus_mgm_handler_objects.cpp -- the three timings of the Magma library, made together

#include "versus_mgm_heap.h"

// The library's heap.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

// Decides how a linked area advances.
class MgmTiming {
public:
    MgmTiming() {}
    virtual ~MgmTiming();
};

// Vtable at VA 0x10bf14b8.
class MgmTiming_2f14b8 : public MgmTiming {
public:
    virtual ~MgmTiming_2f14b8();
};

// Vtable at VA 0x10bf14d4.
class MgmTiming_2f14d4 : public MgmTiming {
public:
    virtual ~MgmTiming_2f14d4();
};

// Vtable at VA 0x10bf14f0.
class MgmTiming_2f14f0 : public MgmTiming {
public:
    virtual ~MgmTiming_2f14f0();
};

class MgmHandlerSet {
public:
    MgmHandlerSet();

private:
    MgmTiming *Timings[3];
};

// MgmHandlerSet::MgmHandlerSet
MgmHandlerSet::MgmHandlerSet()
{
    Timings[0] = new MgmTiming_2f14b8;
    Timings[1] = new MgmTiming_2f14d4;
    Timings[2] = new MgmTiming_2f14f0;
}
