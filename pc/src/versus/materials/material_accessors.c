/* material_accessors.c -- small questions about a material and its textures */

struct material;
struct texture_interface;

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct material_fields {
    unsigned char prefix[0x3c];
    struct material *fallback;
    struct material *default_material;
    unsigned int use_fallback : 1;
    unsigned int validated : 1;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct bitmap_material {
    unsigned char prefix[0x4c];
    int width, height;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct texture {
    unsigned char prefix[0x6c];
    struct texture_interface *render_interface;
    unsigned char before_flags[0x44];
    unsigned int masked : 1;
    unsigned int alpha_texture : 1;
    unsigned int two_sided : 1;
    unsigned int realtime : 1;
    unsigned int parametric : 1;
    unsigned int realtime_changed : 1;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct proxy_bitmap_material {
    unsigned char prefix[0x64];
    struct texture_interface *render_interface;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct constant_color {
    unsigned char prefix[0x4c];
    unsigned int color;
};

int __fastcall UMaterial_GetValidated(const struct material_fields *self)
{
    return self->validated;
}

void __fastcall UMaterial_SetValidated(struct material_fields *self, void *unused, int validated)
{
    self->validated = validated;
}

int __fastcall UMaterial_HasFallback(const struct material_fields *self)
{
    return self->fallback != 0;
}

int __fastcall UBitmapMaterial_MaterialUSize(const struct bitmap_material *self)
{
    return self->width;
}

int __fastcall UBitmapMaterial_MaterialVSize(const struct bitmap_material *self)
{
    return self->height;
}

void __fastcall UTexture_MarkRealtimeChanged(struct texture *self)
{
    self->realtime_changed = 1;
}

int __fastcall UTexture_HasAlpha(const struct texture *self)
{
    return self->alpha_texture;
}

struct texture_interface *__fastcall texture_render_interface(const struct texture *self)
{
    return self->render_interface;
}

struct texture_interface *__fastcall UProxyBitmapMaterial_GetRenderInterface(const struct proxy_bitmap_material *self)
{
    return self->render_interface;
}

unsigned int *__fastcall UConstantMaterial_GetColor(const struct constant_color *self, void *unused,
                                                     unsigned int *result, float time_seconds)
{
    *result = self->color;
    return result;
}
