/* render_property_placement.c -- constructors the class objects of properties and render
   resources call */

/* Placement callbacks for reflected property records and offline rendering objects. */

#include "../core/global_context.h"
#include "../object/object_records.h"

static __inline void empty_array(struct dynamic_array *array)
{
    array->data = 0;
    array->count = 0;
    array->capacity = 0;
}

#define PLACE_PROPERTY(type) \
    void place_##type(struct property_header *property) \
    { \
        if (property) { \
            property->field.super_field = 0; \
            property->array_dimension = 1; \
            property->constructor_link_next = 0; \
            property->field.object.methods = vtable_##type; \
        } \
    }

#define PLACE_VERTEX_STREAM(type, vertex_stride, format_id) \
    void place_##type(struct vertex_stream *stream) \
    { \
        if (stream) { \
            stream->stride = vertex_stride; \
            stream->unk_30 = 0; \
            stream->format = format_id; \
            stream->object.methods = vtable_##type; \
            empty_array(&stream->vertices); \
        } \
    }

/* The empty box: its lower corner lies one above its upper corner. */
static __inline void initialize_particle_fields(struct particle_emitter *emitter)
{
    emitter->box_minimum.x = 1.0f;
    emitter->box_maximum.x = 0.0f;
}

#define PLACE_PARTICLE(type) \
    void place_##type(struct particle_emitter *emitter) \
    { \
        if (emitter) { \
            initialize_particle_fields(emitter); \
            emitter->object.methods = vtable_##type; \
        } \
    }

void place_UParticleEmitter(struct particle_emitter *emitter)
{
    if (emitter) {
        emitter->object.methods = vtable_UParticleEmitter;
        initialize_particle_fields(emitter);
    }
}

#define PLACE_ARRAY(type, record, base, member) \
    void place_##type(struct record *storage) \
    { \
        if (storage) { \
            storage->base.methods = vtable_##type; \
            empty_array(&storage->member); \
        } \
    }

void place_UMeshAnimation(struct mesh_animation *animation)
{
    if (animation) {
        animation->object.methods = vtable_UMeshAnimation;
        empty_array(&animation->ref_bones);
        empty_array(&animation->moves);
        empty_array(&animation->anim_seqs);
    }
}

void place_UTextBufferFactory(struct text_buffer_factory *factory)
{
    if (factory) {
        empty_array(&factory->description);
        empty_array(&factory->in_context_command);
        empty_array(&factory->out_of_context_command);
        factory->object.methods = vtable_UTextBufferFactory;
    }
}

static __forceinline void copy_vector(struct vector3 *destination, const struct vector3 *value)
{
    destination->x = value->x;
    destination->y = value->y;
    destination->z = value->z;
}

static __forceinline void initialize_primitive(struct primitive *primitive)
{
    primitive->object.methods = vtable_UPrimitive;
    copy_vector(&primitive->minimum, default_minimum);
    copy_vector(&primitive->maximum, default_maximum);
    primitive->sphere_center.x = 0.0f;
    primitive->sphere_center.y = 0.0f;
    primitive->sphere_center.z = 0.0f;
    primitive->sphere_radius = 0.0f;
}

void place_UPrimitive(struct primitive *primitive)
{
    if (primitive)
        initialize_primitive(primitive);
}

#define PLACE_PRIMITIVE(type) \
    void place_##type(struct primitive *primitive) \
    { \
        if (primitive) { \
            initialize_primitive(primitive); \
            primitive->object.methods = vtable_##type; \
        } \
    }

PLACE_PRIMITIVE(UMeshInstance)
PLACE_PRIMITIVE(ULodMeshInstance)
PLACE_PRIMITIVE(UProjectorPrimitive)
PLACE_ARRAY(UEnum, value_record, field.object, value)
PLACE_ARRAY(UConst, value_record, field.object, value)
PLACE_ARRAY(UIndexBuffer, buffer_record, object, buffer)
PLACE_ARRAY(USkinVertexBuffer, buffer_record, object, buffer)
PLACE_VERTEX_STREAM(UVertexStreamVECTOR, 12, 1)
PLACE_VERTEX_STREAM(UVertexStreamUV, 8, 3)
PLACE_VERTEX_STREAM(UVertexStreamPosNormTex, 40, 5)
PLACE_VERTEX_STREAM(UVertexBuffer, 44, 4)

PLACE_PROPERTY(UByteProperty)
PLACE_PROPERTY(UIntProperty)
PLACE_PROPERTY(UDelegateProperty)
PLACE_PROPERTY(UBoolProperty)
PLACE_PROPERTY(UFloatProperty)
PLACE_PROPERTY(UObjectProperty)
PLACE_PROPERTY(UClassProperty)
PLACE_PROPERTY(UNameProperty)
PLACE_PROPERTY(UStrProperty)
PLACE_PROPERTY(UFixedArrayProperty)
PLACE_PROPERTY(UArrayProperty)
PLACE_PROPERTY(UMapProperty)
PLACE_PROPERTY(UStructProperty)
PLACE_PARTICLE(UBeamEmitter)
PLACE_PARTICLE(UMeshEmitter)
PLACE_PARTICLE(USparkEmitter)
PLACE_PARTICLE(USpriteEmitter)
PLACE_PARTICLE(UTrailEmitter)
PLACE_PARTICLE(UFlicFlocEmitter)
