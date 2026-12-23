/* object_records.h -- the engine's objects as the C placement callbacks see them

   The member names are those of the C++ classes the other units declare. A range that no
   recovered code touches is named by its offset. */
#ifndef VERSUS_OBJECT_OBJECT_RECORDS_H
#define VERSUS_OBJECT_OBJECT_RECORDS_H

struct RuntimeClass;

/* UObject */
struct object_header {
    const void *methods;
    int index;
    struct object_header *hash_next;
    void *state_frame;
    void *linker;
    int linker_index;
    struct object_header *outer;
    unsigned int object_flags;
    int name;
    struct RuntimeClass *object_class;
};

struct dynamic_array {
    void *data;
    int count;
    int capacity;
};

/* UMaterial */
struct material_header {
    struct object_header object;
    unsigned int unk_28;
    float unk_2c;
    unsigned char unk_30[0x3c - 0x30];
    struct material_header *fallback;
    struct material_header *default_material;
    unsigned int flags;
};

/* UField */
struct field_header {
    struct object_header object;
    struct field_header *super_field;
    struct field_header *next;
};

/* UProperty */
struct property_header {
    struct field_header field;
    unsigned short array_dimension;
    unsigned short element_size;
    unsigned int property_flags;
    int unk_38;
    int offset;
    struct property_header *property_link_next;
    struct property_header *config_link_next;
    struct property_header *unk_48;
    struct property_header *constructor_link_next;
};

/* UVertexStreamBase and the array of vertices that every stream adds */
struct vertex_stream {
    struct object_header object;
    int unk_28;
    int stride;
    int unk_30;
    int format;
    struct dynamic_array vertices;
};

struct vector3 { float x, y, z; };

/* UParticleEmitter as far as its bounding box */
struct particle_emitter {
    struct object_header object;
    struct vector3 acceleration;
    struct vector3 extent_multiplier;
    float fade_out_factor[4];
    float fade_in_factor[4];
    struct vector3 start_location_offset;
    struct vector3 spin_ccw_or_cw;
    struct vector3 rotation_normal;
    struct vector3 max_abs_velocity;
    struct vector3 real_extent_multiplier;
    struct vector3 global_offset;
    struct vector3 real_mesh_normal;
    struct vector3 mesh_normal;
    struct vector3 box_minimum;
    struct vector3 box_maximum;
};

/* UEnum and UConst: a field with one array */
struct value_record {
    struct field_header field;
    struct dynamic_array value;
};

/* a render resource with one array */
struct buffer_record {
    struct object_header object;
    int unk_28;
    struct dynamic_array buffer;
};

/* UMeshAnimation */
struct mesh_animation {
    struct object_header object;
    int internal_version;
    struct dynamic_array ref_bones;
    struct dynamic_array moves;
    struct dynamic_array anim_seqs;
};

/* UFactory as far as its three texts */
struct text_buffer_factory {
    struct object_header object;
    struct RuntimeClass *supported_class;
    struct RuntimeClass *context_class;
    struct dynamic_array description;
    struct dynamic_array in_context_command;
    struct dynamic_array out_of_context_command;
};

/* UPrimitive */
struct primitive {
    struct object_header object;
    struct vector3 minimum, maximum;
    struct vector3 sphere_center;
    float sphere_radius;
};

/* one of the four entries an actor finds by a key */
struct actor_pair {
    unsigned int key;
    unsigned int value;
};

/* AActor */
struct actor_header {
    struct object_header object;
    unsigned char unk_28[0xc8 - 0x28];
    float unk_c8;
    unsigned char unk_cc[0xd4 - 0xcc];
    unsigned int unk_d4;
    unsigned char unk_d8[0x10c - 0xd8];
    struct actor_pair pairs[4];
    unsigned char unk_12c[0x2d9 - 0x12c];
    unsigned char unk_2d9;              /* the soft body actors start it with 13 */
    unsigned char unk_2da[0x2e8 - 0x2da];
    unsigned int flags;                 /* bit 0: the pairs are not used */

#ifdef __cplusplus
    __declspec(noinline) unsigned int FindPairValue(unsigned int key);
    __declspec(noinline) void ClearPair(unsigned int key);
#endif
};

/* AEmitter */
struct emitter_header {
    struct actor_header actor;
    unsigned char unk_2ec[0x32c - 0x2ec];
    float unk_32c;
    unsigned char unk_330[0x338 - 0x330];
    unsigned int unk_338;
};

/* AProjector */
struct projector_header {
    struct actor_header actor;
    unsigned char unk_2ec[0x444 - 0x2ec];
    float unk_444;
    unsigned char unk_448[0x450 - 0x448];
    unsigned int unk_450;
};

/* AESoftBodyActor */
struct soft_body_actor {
    struct actor_header actor;
};

/* UPackage */
struct package_header {
    struct object_header object;
    unsigned char unk_28[0x30 - 0x28];
    unsigned int unk_30;
};

/* UStruct and UFunction */
struct struct_header {
    struct field_header field;
    unsigned char unk_30[0x3c - 0x30];
    unsigned int unk_3c;
    unsigned int unk_40;
    unsigned char unk_44[0x80 - 0x44];
};

/* UState */
struct state_header {
    struct struct_header record;
    unsigned int unk_80;
    unsigned int unk_84;
};

/* UActorChannel */
struct actor_channel {
    struct object_header object;
    unsigned char unk_28[0x80 - 0x28];
    struct dynamic_array unk_80[3];
};

/* UPalette */
struct palette_header {
    struct object_header object;
    struct dynamic_array colors;
    unsigned int unk_34;
    unsigned int unk_38;
};

#endif
