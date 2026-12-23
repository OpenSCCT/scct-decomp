struct vector3 { float x, y, z; };
struct rotator { int pitch, yaw, roll; };
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct camera {
    unsigned char prefix[0x18c8];
    int debug_mode;
    unsigned char before_debug_transform[0xc];
    struct vector3 debug_position;
    struct rotator debug_rotation;
};
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct pawn {
    unsigned char prefix[0x4a8];
    unsigned int movement_flags;
};
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct class_record {
    unsigned char prefix[0x28];
    const struct class_record *super;
};
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct player {
    unsigned char prefix[0x24];
    const struct class_record *type;
};
/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct player_controller {
    unsigned char prefix[0x2fc];
    const struct pawn *pawn;
    unsigned char before_player[0x1a4];
    const struct player *player;
    unsigned char before_transform[0x184];
    struct vector3 camera_position;
    struct rotator camera_rotation;
    unsigned char before_camera[0x154];
    const struct camera *camera;
};

int __fastcall player_uses_viewport(const struct player_controller *self)
{
    const struct class_record *type;
    if (self->player) {
        for (type = self->player->type; type; type = type->super)
            if (type == (const struct class_record *)0x10cbc930u)
                return 1;
    }
    return 0;
}
