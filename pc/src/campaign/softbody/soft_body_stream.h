// soft_body_stream.h -- the vertices with which ropes and soft bodies are drawn
//
// The class names are invented: only the table of the stream (0x110d7330) is known.
#ifndef CAMPAIGN_SOFTBODY_SOFT_BODY_STREAM_H
#define CAMPAIGN_SOFTBODY_SOFT_BODY_STREAM_H

#include "../render/vertex_streams.h"

// One vertex: 0x1c bytes.
struct FSoftBodyVertex {
    FVector Position;
    short   U, V;                           // 0x0c: 2048 is 1
    DWORD   TangentX;                       // 0x10: a byte for each axis
    DWORD   TangentY;                       // 0x14
    DWORD   Normal;                         // 0x18

    friend FArchive &operator<<(FArchive &Ar, FSoftBodyVertex &Vertex);                          // 0x154570
};

#pragma pack(push, 4)

class FSoftBodyVertexStream : public FVertexStream {
public:
    TArray<FSoftBodyVertex> Vertices;       // 0x14
    INT                     Revision;       // 0x20

    FSoftBodyVertexStream()
    {
        CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream);
        Revision = 0;
    }
    friend FArchive &operator<<(FArchive &Ar, FSoftBodyVertexStream &Stream)                     // 0x156640
    {
        return Ar << Stream.Vertices << Stream.Revision;
    }

    virtual INT  GetRevision() { return Revision; }                                              // 0x1565c0
    virtual INT  GetStride() { return sizeof(FSoftBodyVertex); }                                 // 0x1565d0
    virtual INT  GetSize() { return Vertices.Num() * sizeof(FSoftBodyVertex); }                  // 0x1565e0
    virtual void GetStreamData(void *Dest, INT First, INT Count)                                 // 0x1565f0
    {
        appMemcpy(Dest, &Vertices(First), Count * sizeof(FSoftBodyVertex));
    }
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = &Vertices(FirstVertex); }  // 0x156620
};

#pragma pack(pop)

#endif // CAMPAIGN_SOFTBODY_SOFT_BODY_STREAM_H
