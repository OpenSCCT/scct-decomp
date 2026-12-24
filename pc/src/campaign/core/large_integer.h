// large_integer.h -- the 64-bit number of the Windows clock functions
#ifndef CAMPAIGN_CORE_LARGE_INTEGER_H
#define CAMPAIGN_CORE_LARGE_INTEGER_H

union _LARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        long HighPart;
    } u;
    __int64 QuadPart;
};
typedef union _LARGE_INTEGER LARGE_INTEGER;

#endif
