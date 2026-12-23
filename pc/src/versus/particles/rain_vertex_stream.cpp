// rain_vertex_stream.cpp -- how the rain's vertex stream hands over its vertices
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "particle_records.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // 0x40a0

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
