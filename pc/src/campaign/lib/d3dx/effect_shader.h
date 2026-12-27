// effect_shader.h -- the shader compiler's back end for the expressions of an effect
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_EFFECT_SHADER_H
#define CAMPAIGN_LIB_D3DX_EFFECT_SHADER_H

#include "shader_target.h"

class CEffectShader : public CShaderTarget {
public:
    CEffectShader();                                                                // 0x6dc2b5
    virtual ~CEffectShader();                                                       // 0x6dc2ce
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6dc430
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6dc619
    virtual int SetLimits();                                                        // 0x6dc2d9

    int unk_10c;
};

#endif // CAMPAIGN_LIB_D3DX_EFFECT_SHADER_H
