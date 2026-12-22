// versus_rain_volume_link.cpp -- the constructors that a rain volume's primitive calls
//
// Context for the link, never a unit of its own. Each comment gives the address of the recorded
// body in retail.
typedef int INT;
typedef unsigned __int64 QWORD;

#pragma pack(push, 4)

extern QWORD GCacheIdCounter;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FRainVertexStream {
public:
    FRainVertexStream();
    virtual void VirtualSlot0();

    FArray Vertices;
    QWORD CacheId;
    INT Revision;
};

class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    FArray Indices;
    QWORD CacheId;
    INT Revision;
};

// FRainVertexStream::FRainVertexStream (0xa2f40)
__declspec(noinline) FRainVertexStream::FRainVertexStream()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
}

// FRawIndexBuffer::FRawIndexBuffer (0x1126e0)
__declspec(noinline) FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe2;
}
#pragma pack(pop)
