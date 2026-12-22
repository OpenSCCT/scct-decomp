// versus_bsp_light_map_bits.cpp -- the size of a surface light map as a power of two

typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef int INT;

BYTE appCeilLogTwo(DWORD Value);        // 0x12050

// The light map with the vtable at VA 0x10c033e0, named as where its texels are recorded.
class UnnamedLightMap_10c033e0 {
public:
    virtual INT GetUBits();

    BYTE unk_4[0xc - 0x4];
    INT Size;                           // 0x0c
};

// 0x14fad0: UnnamedLightMap_10c033e0::GetUBits
INT UnnamedLightMap_10c033e0::GetUBits()
{
    return appCeilLogTwo(Size);
}

// Scaffolding for the link, not part of the unit.
// Only the vtable holds the function.
void Escape(UnnamedLightMap_10c033e0 *Map);
void Driver_LightMapBits()
{
    UnnamedLightMap_10c033e0 Map;
    Escape(&Map);
}
