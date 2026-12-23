/* shader_dimensions.c -- a shader's size */
#include "material_methods.h"

int __fastcall versus_shader_u_size(struct Shader *self) {
    struct Material *diffuse = self->diffuse;
    struct Material *illumination;
    if (diffuse) {
        return diffuse->methods->u_size(diffuse);
    }
    illumination = self->self_illumination;
    if (illumination) {
        return illumination->methods->u_size(illumination);
    }
    return 0;
}

int __fastcall versus_shader_v_size(struct Shader *self) {
    struct Material *diffuse = self->diffuse;
    struct Material *illumination;
    if (diffuse) {
        return diffuse->methods->v_size(diffuse);
    }
    illumination = self->self_illumination;
    if (illumination) {
        return illumination->methods->v_size(illumination);
    }
    return 0;
}

struct Material *__fastcall versus_lit_specular_fallback(struct LitSpecular *self) {
    struct Material *fallback, *diffuse;
    if (!(self->base.flags & 1)) {
        return &self->base;
    }
    fallback = self->base.fallback;
    if (fallback) {
        return fallback->methods->check_fallback(fallback);
    }
    diffuse = self->diffuse;
    if (diffuse) {
        return diffuse->methods->check_fallback(diffuse);
    }
    return 0;
}
