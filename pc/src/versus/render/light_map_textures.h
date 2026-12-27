// light_map_textures.h -- the light maps of a model as textures
//
// Three texture classes stand behind a level's light maps: a page of stored samples (vtable
// 0x10c03ac8), one surface's light map (0x10c03b80) and the page that gathers the light maps of many
// surfaces (0x10c03b18). The class and member names are invented; the interfaces are the ones in
// materials/base_texture.h.
#ifndef VERSUS_RENDER_LIGHT_MAP_TEXTURES_H
#define VERSUS_RENDER_LIGHT_MAP_TEXTURES_H

#include "../core/registration_arrays.h"
#include "../materials/base_texture.h"
#include "../materials/mipmap.h"
#include "light_maps.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

class ULevel;

class UModel {
public:
    BYTE                     unk_0[0xec];
    TArray<FLightMap> LightMaps;
};

class ULevel {
public:
    BYTE    unk_0[0x13c];
    UModel *Model;
};

#endif
