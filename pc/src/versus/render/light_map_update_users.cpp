// light_map_update_users.cpp -- calls the update of a light map as the renderer does, from
// an object without link-time code
#include "light_map_update.h"

void UpdateLightMap(FLightMap *LightMap, void *Dest, INT Stride)
{
    LightMap->FLightMap::GetTextureData(0, Dest, Stride, (ETextureFormat)0, 0);
}
