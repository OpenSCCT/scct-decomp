// primitive_bounds.c -- mesh_owner_location

struct vector3 { float x, y, z; };

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct actor_placement {
    unsigned char prefix[0x80];
    struct vector3 location;
};
struct mesh;

struct vector3 *__fastcall mesh_owner_location(const struct mesh *self, void *unused,
                                               struct vector3 *result, const struct actor_placement *owner)
{
    result->x = owner->location.x;
    result->y = owner->location.y;
    result->z = owner->location.z;
    return result;
}
