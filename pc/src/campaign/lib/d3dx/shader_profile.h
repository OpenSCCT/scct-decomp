// shader_profile.h -- the names and the numbers of the shader models
//
// The names are invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_PROFILE_H
#define CAMPAIGN_LIB_D3DX_SHADER_PROFILE_H

#include "shader_parser.h"

#define SHADER_PROFILE_COUNT 38

extern const ShaderProfile ShaderProfiles[SHADER_PROFILE_COUNT];                    // 0x11162c98

int FindProfile(unsigned int version, unsigned int flags, ShaderProfile *profile);  // 0x67cfce

#endif // CAMPAIGN_LIB_D3DX_SHADER_PROFILE_H
