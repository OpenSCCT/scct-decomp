// file_stream.h -- files that are read in pieces, on demand by another thread
#ifndef CAMPAIGN_CORE_FILE_STREAM_H
#define CAMPAIGN_CORE_FILE_STREAM_H

#include "../lib/win32/kernel32.h"
#include "../../unreal_types.h"

// Who reads a stream. Only the plain files are read by this class. The names are invented.
enum EFileStreamType { ST_Regular };

// One stream, 0x28 bytes. The class name is in the tag of the array. The member names are invented.
struct FStream {
    BYTE *Data;             // where the next piece goes
    HANDLE Handle;
    void *Owner;            // the last argument of CreateStream, nothing here reads it
    INT unk_c;
    INT ChunkSize;
    INT ChunksRequested;
    INT Locked;
    INT Used;
    INT EndOfFile;
    INT Type;               // an EFileStreamType
};

// All streams. The class name is in the tag of its allocation. The member names are invented.
class FFileStream {
public:
    ~FFileStream() {}
    static FFileStream *Init(INT InMaxStreams);                                             // 0x3cc7f0
    static void Exit();                                                                     // 0x3cdca0
    void Enter(INT Id);                                                                     // 0x3cc880
    void Leave(INT Id);                                                                     // 0x3cc8c0
    INT CreateStream(const TCHAR *Filename, INT ChunkSize, INT InitialChunks, BYTE *Data, INT Type, void *Owner);
    void DestroyStream(INT Id, UBOOL bReadRest);                                            // 0x3cca50
    void RequestChunks(INT Id, INT Count, BYTE *Data);                                      // 0x3ccae0
    UBOOL QueryStream(INT Id, INT &ChunksRequested);                                        // 0x3ccb50
    UBOOL Read(INT Id, DWORD Size);                                                         // 0x3d1d90
    UBOOL Create(INT Id, const TCHAR *Filename);                                            // 0x3d1e10
    UBOOL Destroy(INT Id);                                                                  // 0x3d1f10

    static FFileStream *Instance;       // 0x11252f30
    static FStream *Streams;            // 0x11252f34
    static INT StreamIndex;             // 0x11252f38: the slot that the next stream takes
    static INT MaxStreams;              // 0x11252f3c
    static INT Destroyed;               // 0x11252f40: 1 asks the thread to end
};

#endif // CAMPAIGN_CORE_FILE_STREAM_H
