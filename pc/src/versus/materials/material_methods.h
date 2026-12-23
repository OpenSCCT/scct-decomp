/* material_methods.h -- the material classes as the C units of the material code read them

   A material is an object with a table of member functions. The slot order is the one of the
   retail tables; slots 28, 29 and 31 are queries whose original names are unconfirmed. */
#ifndef VERSUS_MATERIALS_MATERIAL_METHODS_H
#define VERSUS_MATERIALS_MATERIAL_METHODS_H

struct Material;

/* The materials already visited by a search for a cycle. */
struct History {
    struct Material **items;
    int count, capacity;
};
struct HistoryArg { struct History *history; };
/* The validated value is an explicit stack argument to an x86 member call. */
struct StackInt { int value; };

struct MaterialMethods {
    void *unk_00[22];
    int (__fastcall *check_cycle)(struct Material *, struct HistoryArg);
    int (__fastcall *get_validated)(struct Material *);
    void (__fastcall *set_validated)(struct Material *, struct StackInt value);
    void (__fastcall *pre_set)(struct Material *, float seconds);
    int (__fastcall *u_size)(struct Material *);
    int (__fastcall *v_size)(struct Material *);
    int (__fastcall *query28)(struct Material *);
    int (__fastcall *query29)(struct Material *);
    unsigned char (__fastcall *uv_streams)(struct Material *);
    int (__fastcall *query31)(struct Material *);
    void *unk_80;
    struct Material *(__fastcall *check_fallback)(struct Material *);
};

struct Material {
    const struct MaterialMethods *methods;
    unsigned char unk_04[0x3c - 0x04];
    struct Material *fallback;
    struct Material *default_material;
    unsigned flags;
    unsigned char unk_48[0x4c - 0x48];
};

struct Shader {
    struct Material base;
    struct Material *diffuse, *opacity, *specular, *specularity_mask;
    struct Material *self_illumination, *illumination_mask, *detail;
    float detail_scale;
    unsigned char output_blending;
};

struct LitSpecular {
    struct Material base;
    struct Material *diffuse, *specular, *specularity_mask;
};

struct Combiner {
    struct Material base;
    unsigned char operations[4];
    struct Material *material1, *material2, *mask;
};

struct Modifier {
    struct Material base;
    struct Material *material;
};

struct TextureModifier {
    struct Modifier base;
    unsigned char coordinate_source;
};

struct SequenceItem {
    struct Material *material;
    float time;
    int action;
};

struct MaterialSequence {
    struct Modifier base;
    struct SequenceItem *items;
    int count, capacity;
    unsigned char unk_5c[0x64 - 0x5c];
    float current_time, last_time, total_time;
};

struct MaterialSwitch {
    struct Modifier base;
    int current;
    struct Material **materials;
    int count;
};

struct EMFChannelTextures {
    struct Material base;
    struct Material **channels;
    int count;
};

#endif
