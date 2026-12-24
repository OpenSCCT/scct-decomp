// shader_profile.cpp -- the names and the numbers of the shader models
//
// The names are invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "shader_profile.h"

// Finds a shader model by its name. The flags say what it must be able to do. Invented name.
int FindProfile(const char *name, unsigned int flags, ShaderProfile *profile)
{
    if (!name) {
        return D3DERR_INVALIDCALL;
    }
    unsigned int low = 0;
    unsigned int high = SHADER_PROFILE_COUNT;
    while (low < high) {
        unsigned int middle = (high + low) / 2;
        int order = strcmp(ShaderProfiles[middle].Name, name);
        if (order == 0) {
            if ((ShaderProfiles[middle].Flags & flags) != flags) {
                break;
            }
            if (profile) {
                *profile = ShaderProfiles[middle];
            }
            return S_OK;
        }
        if (order < 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return E_FAIL;
}

// Finds a shader model by its version; of the two spellings of a name the later one wins.
// Invented name.
int FindProfile(unsigned int version, unsigned int flags, ShaderProfile *profile)
{
    for (unsigned int i = SHADER_PROFILE_COUNT; i > 0;) {
        i--;
        if (ShaderProfiles[i].Version == version && (ShaderProfiles[i].Flags & flags) == flags) {
            if (profile) {
                *profile = ShaderProfiles[i];
            }
            return S_OK;
        }
    }
    return E_FAIL;
}
