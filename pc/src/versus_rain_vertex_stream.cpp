// versus_rain_vertex_stream.cpp -- how the rain's vertex stream hands over its vertices
#include "versus_build.h"
#include "unreal_types.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // RVA 0x40a0

struct FRainVertex {
    FLOAT X, Y, Z;
    DWORD Color;
    FLOAT U, V;
};

template<class T> class TArray {
public:
    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FRainVertexStream {
public:
    virtual void GetStreamData(void *Dest);

    TArray<FRainVertex> Vertices;
};

// FRainVertexStream::GetStreamData
void FRainVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FRainVertex));
}
