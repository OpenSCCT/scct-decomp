// timer_stream.cpp -- the buffer into which the Havok library writes its timers. All names are invented.
#include "timer_stream.h"

// Where the pointer to the start of the buffer is kept. The name is invented.
char** hkTimerStream::getStart()
{
    return &s_start;
}

// Where the pointer to the end of the buffer is kept. The name is invented.
char** hkTimerStream::getEnd()
{
    return &s_end;
}

// Begins again at the start of the buffer. The name is invented.
void hkTimerStream::rewind()
{
    s_current = s_start;
}

// Destructor: frees the buffer. The class has no name in the program; its name is invented.
hkTimerStream::~hkTimerStream()
{
    hkMemoryInstance->deallocate(s_start);
    s_start = 0;
    s_end = 0;
    s_current = 0;
    s_limit = 0;
}

// Gives the buffer another size. The name is invented.
void hkTimerStream::setCapacity(int numBytes)
{
    if (numBytes != s_end - s_start) {
        hkMemoryInstance->deallocate(s_start);
        s_start = (char*)hkMemoryInstance->allocate(numBytes, HK_USE_MONITOR);
        s_current = s_start;
        s_end = s_start + numBytes;
        s_limit = s_end - 16;
    }
}

// Makes the timer stream; entry of the list of single objects. The name is invented.
hkCountedObject* createTimerStream()
{
    return new hkTimerStream;
}
