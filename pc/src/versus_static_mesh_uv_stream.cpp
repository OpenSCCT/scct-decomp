// versus_static_mesh_uv_stream.cpp -- constructor of a static mesh's texture coordinate stream
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

// The next cache identifier; each cached resource takes one.
extern unsigned __int64 GCacheIdCounter;

inline unsigned __int64 MakeCacheId(INT Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

struct FStaticMeshUV {
    FLOAT U, V;
};

template <class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

#pragma pack(push, 4)
class FStaticMeshUVStream {
public:
    FStaticMeshUVStream();
    virtual unsigned __int64 GetCacheId();

    TArray<FStaticMeshUV> UVs;
    INT                   CoordinateIndex;
    unsigned __int64      CacheId;
    INT                   Revision;
};
#pragma pack(pop)

// FStaticMeshUVStream::FStaticMeshUVStream (0xcd6a0)
__declspec(noinline) FStaticMeshUVStream::FStaticMeshUVStream()
{
    CacheId = MakeCacheId(0xe1);
    CoordinateIndex = 0;
    Revision = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticMeshUVStream(void *Mem, void *Other)
{
    Escape(new (Mem) FStaticMeshUVStream);
    Escape(new (Other) FStaticMeshUVStream);
}
