// shared_table.h -- the table of open sound streams that a thread of its own reads ahead for
//
// The class is not identified: the names are invented.
#ifndef VERSUS_CORE_SHARED_TABLE_H
#define VERSUS_CORE_SHARED_TABLE_H

#include "../../unreal_types.h"
#include "critical_lock.h"

struct OggVorbis_File;

enum EStreamType { STREAM_File, STREAM_Vorbis, STREAM_VorbisLooping };

struct FSharedItem {
    BYTE *Buffer;                       // where the next block goes
    void *File;
    OggVorbis_File *Vorbis;
    INT BitStream;
    INT BlockSize;
    INT Requests;                       // blocks still to be read
    UBOOL bActive;
    UBOOL bEnded;
    INT Type;                           // EStreamType
};

class FSharedTable {
public:
    static FSharedTable *Create(INT Count);
    static void Exit();
    UBOOL Read(INT Index, INT Size);
    static void Close(INT Index);

    static FSharedTable *Instance;
    static FSharedItem *Items;
    static INT ItemCount;
    static INT ExitState;
    static FCriticalLock *Lock;
};

#endif
