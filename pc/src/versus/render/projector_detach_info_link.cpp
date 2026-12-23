// projector_detach_info_link.cpp -- destroying the piece of a surface a projector lights
#include "../core/array_storage.h"
#include "../core/containers.h"
#include "projector_uv.h"
#include "../static_mesh/static_mesh_records.h"

// TArray
template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

// The 16-bit index array is destroyed out of this link, 0xc4e0.
extern template TArray<_WORD>::~TArray();

struct FStaticProjectorInfo {
    class FProjectorRenderInfo *RenderInfo;
    class UMaterial *BaseMaterial;
    TArray<FStaticProjectorPoint> Vertices;
    TArray<FProjectorUV> BaseUVs;
    TArray<_WORD> Indices;
    UBOOL bTwoSided;

    ~FStaticProjectorInfo();
};

// FStaticProjectorInfo::~FStaticProjectorInfo
__declspec(noinline) FStaticProjectorInfo::~FStaticProjectorInfo()
{
}
