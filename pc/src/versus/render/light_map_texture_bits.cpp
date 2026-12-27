// light_map_texture_bits.cpp -- the logarithms of a light map's dimensions
//
// The class name is invented. The slot names are those of d3d/normalization_cubemap.h.
#include "../materials/base_texture.h"
#include "light_maps.h"

BYTE appCeilLogTwo(DWORD Arg);          // 0x12050

// One surface's light map (vtable 0x10c03b80).

// FLightMap::GetWidthBits
INT FLightMap::GetWidthBits()
{
    return appCeilLogTwo(SizeX);
}

// FLightMap::GetHeightBits
INT FLightMap::GetHeightBits()
{
    return appCeilLogTwo(SizeY);
}

// Scaffolding for the link, not part of the units. Only the vtable reaches them in retail.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_LightMapBits(void *Mem)
{
    Escape(new (Mem) FLightMap);
}
