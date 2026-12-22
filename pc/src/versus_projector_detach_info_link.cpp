// versus_projector_detach_info_link.cpp -- destroying the piece of a surface a projector lights
//
// Context for the link, never a unit of its own. The bodies follow the recorded units at 0x8ffe0,
// 0x17f6a0 and 0x1fb4d0.
#include "versus_array_storage.h"

template <class T> class TArray : public FArray {
public:
    ~TArray();
};

template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum, sizeof(T));
}

// The 16-bit index array is destroyed out of this link, 0xc4e0.
extern template TArray<_WORD>::~TArray();

struct FStaticProjectorPoint {
    FLOAT X, Y, Z;
    FLOAT Attenuation;
};

struct FProjectorUV {
    FLOAT U, V;
};

struct FStaticProjectorInfo {
    class FProjectorRenderInfo *RenderInfo;
    class UMaterial *BaseMaterial;
    TArray<FStaticProjectorPoint> Vertices;
    TArray<FProjectorUV> BaseUVs;
    TArray<_WORD> Indices;
    UBOOL bTwoSided;

    ~FStaticProjectorInfo();
};

// FStaticProjectorInfo::~FStaticProjectorInfo (0x8ffe0)
__declspec(noinline) FStaticProjectorInfo::~FStaticProjectorInfo()
{
}
