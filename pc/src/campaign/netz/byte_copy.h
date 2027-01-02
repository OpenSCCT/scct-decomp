// byte_copy.h -- copies a block of memory in place
//
// The registers that the CD key functions of the ubi.com client use for their copies (0x20a050,
// 0x20ae20) show that the original called an inline function which returned the result of memcpy.
// The name is invented.
#ifndef CAMPAIGN_NETZ_BYTE_COPY_H
#define CAMPAIGN_NETZ_BYTE_COPY_H

#include <string.h>

// CopyBytes: copies Count bytes and returns the destination.
inline void *CopyBytes(void *Dest, const void *Source, INT Count)
{
    return memcpy(Dest, Source, Count);
}

#endif // CAMPAIGN_NETZ_BYTE_COPY_H
