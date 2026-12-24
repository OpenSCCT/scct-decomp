// raw_index_buffer.cpp -- FRawIndexBuffer, a list of 16-bit indices as an index buffer
#include "../render/vertex_streams.h"

// FRawIndexBuffer::GetRevision: grows with each change of the indices
INT FRawIndexBuffer::GetRevision()
{
    return Revision;
}

// FRawIndexBuffer::GetSize
//
// Without indices of its own the buffer answers a size that was set from outside.
INT FRawIndexBuffer::GetSize()
{
    if (Indices.Num())
        return Indices.Num() * sizeof(_WORD);
    return unk_28;
}

// FRawIndexBuffer::GetContents: copies all indices
void FRawIndexBuffer::GetContents(void *Dest)
{
    appMemcpy(Dest, Indices.Data, Indices.Num() * sizeof(_WORD));
}

// FRawIndexBuffer::FRawIndexBuffer
FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = MakeCacheID(GNextStaticMeshCacheId, CID_RawIndexBuffer);
    Revision = 0;
    unk_24 = 0;
    unk_28 = 0;
}

// FRawIndexBuffer::VirtualSlot1: answers the first value that VirtualSlot2 stored
INT FRawIndexBuffer::VirtualSlot1()
{
    return unk_24;
}

// FRawIndexBuffer::VirtualSlot2: stores a value and the size of a buffer without indices of its own
void FRawIndexBuffer::VirtualSlot2(INT InValue, INT InSize)
{
    unk_24 = InValue;
    unk_28 = InSize;
}
