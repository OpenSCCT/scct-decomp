// versus_shader_is_transparent.cpp -- UShader::IsTransparent
//
// The slot names are those of versus_texture_layout.h. Two more rendered materials share this body.
#include "versus_texture_layout.h"

// Engine.Shader, from its vtable at 0x10c07b50.
class UShader : public URenderedMaterial {
public:
    virtual UBOOL IsTransparent();
};

// UShader::IsTransparent
UBOOL UShader::IsTransparent()
{
    return RequiresSorting();
}
