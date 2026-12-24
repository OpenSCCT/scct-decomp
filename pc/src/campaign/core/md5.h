// md5.h -- the MD5 digest of a piece of memory
#ifndef CAMPAIGN_CORE_MD5_H
#define CAMPAIGN_CORE_MD5_H

#include "../../unreal_types.h"

// The state between two pieces. The names in this file are invented after the published algorithm (RFC 1321).
struct FMD5Context {
    DWORD State[4];
    DWORD Count[2];         // bits so far, low word first
    BYTE Buffer[64];
};

void appMD5Init(FMD5Context *Context);                                          // 0x3cb900
void appMD5Update(FMD5Context *Context, const BYTE *Input, INT InputLen);       // 0x3ce180
void appMD5Final(BYTE *Digest, FMD5Context *Context);                           // 0x3ce240
void appMD5Transform(DWORD *State, const BYTE *Block);                          // 0x3cd080
void appMD5Encode(BYTE *Output, const DWORD *Input, INT Len);                   // 0x3cb930
void appMD5Decode(DWORD *Output, const BYTE *Input, INT Len);                   // 0x3cb980

#endif // CAMPAIGN_CORE_MD5_H
