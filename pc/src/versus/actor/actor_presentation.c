/* actor_presentation.c -- small questions about an actor: whether it is being deleted, how its
   mesh collides, a mover's base */

struct vector3 { float x, y, z; };
struct rotator { int pitch, yaw, roll; };

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct actor_fields {
    unsigned char prefix[0x80];
    struct vector3 location;
    unsigned char before_rotation[0x54];
    struct rotator rotation;
    unsigned char before_light_radius[0x10];
    float light_radius;
    unsigned char before_collision[0x168];
    float collision_radius, collision_height;
    unsigned char before_flags[0x78];
    unsigned int flags;
    unsigned int flags_2ec;
    unsigned int collision_flags;
};
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct mover_fields {
    struct actor_fields actor;
    unsigned char before_base_position[0x88];
    struct vector3 base_position;
    unsigned char before_base_rotation[0x84];
    struct rotator base_rotation;
};
struct static_mesh;

/* Stock Steam 252084 pooled floats. */

int __fastcall AActor_IsDeleted(const struct actor_fields *self)
{
    return (self->flags >> 15) & 1u;
}

int __fastcall UStaticMesh_UsesCollisionCylinder(const struct static_mesh *self, void *unused,
                                                   const struct actor_fields *owner)
{
    return (owner->collision_flags >> 21) & 1u;
}

void __fastcall AMover_SetBaseTransform(struct mover_fields *self)
{
    self->base_position = self->actor.location;
    self->base_rotation = self->actor.rotation;
}
