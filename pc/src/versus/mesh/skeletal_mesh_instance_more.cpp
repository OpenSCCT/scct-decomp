// skeletal_mesh_instance_more.cpp -- USkeletalMeshInstance::AnimIsInGroup
// Does a sequence belong to a group? The instance is not used. The layout is that of
// mesh/animation_sequences.c.

struct mesh_instance;
struct sequence_notify;
struct animation_sequence {
    int name;
    const int *groups;
    int group_count, group_capacity;
    int start_frame, frame_count;
    float rate;
    const struct sequence_notify *notifies;
    int notify_count;
};

extern "C" int __fastcall sequence_has_group(const mesh_instance *self, void *unused, const animation_sequence *clip, int group)
{
    if (!clip)
        return 0;
    for (int i = 0; i < clip->group_count; i++) {
        if (clip->groups[i] == group)
            return 1;
    }
    return 0;
}
