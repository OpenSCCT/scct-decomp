// group_mixer.cpp -- adds up sources that ring in the same body

#include "group_mixer.h"

// MixGroup::Input::operator new: takes the memory of the library
void *MixGroup::Input::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// MixGroup::Input::operator delete: gives the memory back to the library
void MixGroup::Input::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// MixGroup::operator new: takes the memory of the library
void *MixGroup::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// MixGroup::operator delete: gives the memory back to the library
void MixGroup::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// MixGroup::GetFilter: the filter that lets the body ring
ModalFilter *MixGroup::GetFilter()
{
    return filter;
}

// GroupMixer::FreeStages
void GroupMixer::FreeStages()
{
    if (mixer) {
        DestroySoftwareMixer(&mixer);
    }
}

// GroupMixer::Open: a source is opened in a group
int GroupMixer::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// GroupMixer::Reopen: a source is opened in a group
int GroupMixer::Reopen(MixSource *source, int input)
{
    return 0;
}

// GroupMixer::Close: a source is opened in a group
int GroupMixer::Close(int input)
{
    return 0;
}

// GroupMixer::SupportsFormat: one channel of 16 bits
int GroupMixer::SupportsFormat(MixFormat *other)
{
    if (other->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (other->bits != 16) {
        return 0;
    }
    if (other->channels != 1) {
        return 0;
    }
    return 1;
}

// GroupMixer::IsValidFormat: whether a format is that of the stage, apart from the channels
int GroupMixer::IsValidFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// GroupMixer::GetTime: a mix has no time
long GroupMixer::GetTime()
{
    return MIX_NO_TIME;
}

// GroupMixer::Read: reads the sum of the groups
int GroupMixer::Read(MixBlock *block, unsigned long *written, void *owner)
{
    return mixer->Read(block, written, owner);
}

// MixGroup::SetModes: sets how the body rings
void MixGroup::SetModes(float volume, const ModeList *new_modes)
{
    filter->SetModes(volume, new_modes);
}

// MixGroup::Refresh: works out the factors of the body again
void MixGroup::Refresh()
{
    filter->Refresh();
}

// MixGroup::HasEnded: whether the body has stopped to ring
int MixGroup::HasEnded()
{
    return filter->HasEnded();
}

// GroupMixer::Build: makes the mixer that adds up the groups
int GroupMixer::Build(MixFormat *new_format)
{
    if (CreateSoftwareMixer(&mixer, new_format)) {
        if (mixer) {
            DestroySoftwareMixer(&mixer);
        }
        return 0;
    }
    return 1;
}

// GroupMixer::HasEnded: whether no body rings
int GroupMixer::HasEnded()
{
    SoundList<MixGroup *, MixGroup *&>::Node *position = groups.GetFirst();
    while (position) {
        MixGroup *group = groups.GetNext(position);
        if (!group->filter->HasEnded()) {
            return 0;
        }
    }
    return 1;
}

// MixGroup::FindInput: the source with a handle
MixGroup::Input *MixGroup::FindInput(long handle)
{
    SoundList<Input *, Input *&>::Node *position = inputs.GetFirst();
    while (position) {
        Input *input = inputs.GetNext(position);
        if (input->handle == handle) {
            return input;
        }
    }
    return 0;
}

// MixGroup::Open: adds a source to the group
int MixGroup::Open(MixSource *source, long handle)
{
    if (mixer) {
        int input = mixer->Open(source);
        if (input != MIX_NO_INPUT) {
            Input *new_input = new Input(handle, input, source);
            if (!new_input) {
                return MIX_NO_INPUT;
            }
            inputs.AddLast(new_input);
        }
        return input;
    }
    return MIX_NO_INPUT;
}

// MixGroup::Close: takes a source out of the group
int MixGroup::Close(long handle)
{
    SoundList<Input *, Input *&>::Node *position = inputs.GetFirst();
    while (position) {
        SoundList<Input *, Input *&>::Node *node = position;
        Input *input = inputs.GetNext(position);
        if (input->handle == handle) {
            inputs.Remove(node);
            if (inputs.GetCount() == 0) {
                modes = 0;
            }
            mixer->Close(input->input);
            delete input;
            return 1;
        }
    }
    return 0;
}

// GroupMixer::GroupMixer
GroupMixer::GroupMixer()
{
    mixer = 0;
    next_handle = 1;
}

// GroupMixer::SetInputModes: moves a source to the group of another body
void GroupMixer::SetInputModes(long handle, float volume, const ModeList *modes)
{
    SoundList<MixGroup *, MixGroup *&>::Node *position = groups.GetFirst();
    while (position) {
        MixGroup *group = groups.GetNext(position);
        MixGroup::Input *input = group->FindInput(handle);
        if (input) {
            if (group->modes != modes) {
                MixSource *source = input->source;
                long old_handle = input->handle;
                group->Close(handle);
                group = FindGroup(modes);
                group->Open(source, old_handle);
            }
            group->filter->SetModes(volume, modes);
            return;
        }
    }
}

// MixGroup::MixGroup: makes the stages of a body
MixGroup::MixGroup(const ModeList *new_modes, const MixFormat *new_format) : mixer(0), filter(0)
{
    modes = new_modes;
    format = *new_format;
    if (CreateModalFilter(&filter, &format) == -1) {
        filter = 0;
    }
    if (CreateSoftwareMixer(&mixer, &format) == -1) {
        mixer = 0;
    }
    if (filter->Open(mixer) == MIX_NO_INPUT) {
        DestroyModalFilter(&filter);
        DestroySoftwareMixer(&mixer);
    }
}

// MixGroup::~MixGroup
MixGroup::~MixGroup()
{
    if (filter) {
        DestroyModalFilter(&filter);
    }
    if (mixer) {
        DestroySoftwareMixer(&mixer);
    }
    while (!inputs.IsEmpty()) {
        Input *input = inputs.RemoveFirst();
        delete input;
    }
}

// CreateGroupMixer: makes a mixer that gives samples in a format
int CreateGroupMixer(GroupMixer **mixer, MixFormat *format)
{
    GroupMixer *new_mixer = new GroupMixer;
    if (!new_mixer) {
        return -1;
    }
    if (!new_mixer->SetFormat(format)) {
        delete new_mixer;
        return -1;
    }
    if (!new_mixer->Build(format)) {
        delete new_mixer;
        return -1;
    }
    *mixer = new_mixer;
    return 0;
}

// GroupMixer::OpenInGroup: adds a source to the group of a body and returns its handle
long GroupMixer::OpenInGroup(MixSource *source, const ModeList *modes)
{
    MixFormat source_format;
    source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return MIX_NO_INPUT;
    }
    MixGroup *group = FindGroup(modes);
    if (!group) {
        group = new MixGroup(modes, &format);
        if (!group) {
            return MIX_NO_INPUT;
        }
        mixer->Open(group->filter);
        groups.AddLast(group);
    }
    if (group->Open(source, next_handle) == MIX_NO_INPUT) {
        return MIX_NO_INPUT;
    }
    input_count++;
    return next_handle++;
}

// GroupMixer::~GroupMixer
GroupMixer::~GroupMixer()
{
    FreeStages();
    while (!groups.IsEmpty()) {
        MixGroup *group = groups.RemoveFirst();
        delete group;
    }
}
