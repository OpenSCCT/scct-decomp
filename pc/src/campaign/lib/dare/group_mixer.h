// group_mixer.h -- adds up sources that ring in the same body
#ifndef CAMPAIGN_LIB_DARE_GROUP_MIXER_H
#define CAMPAIGN_LIB_DARE_GROUP_MIXER_H

#include "modal_filter.h"
#include "software_mixer.h"
#include "sound_list.h"

// All names of this header are invented.

// The sources of one body.
class MixGroup {
public:
    struct Input {
        Input(long new_handle, int new_input, MixSource *new_source)
        {
            source = new_source;
            handle = new_handle;
            input = new_input;
        }

        static void *operator new(unsigned int size);
        static void operator delete(void *memory);

        MixSource *source;
        long handle;
        int input;
    };

    MixGroup(const ModeList *new_modes, const MixFormat *new_format);
    ~MixGroup();

    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    ModalFilter *GetFilter();
    void SetModes(float volume, const ModeList *new_modes);
    void Refresh();
    int HasEnded();
    Input *FindInput(long handle);
    int Open(MixSource *source, long handle);
    int Close(long handle);

    SoftwareMixer *mixer;
    MixFormat format;
    ModalFilter *filter;
    SoundList<Input *, Input *&> inputs;
    const ModeList *modes;
};

class GroupMixer : public MixSource {
public:
    GroupMixer();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~GroupMixer();

    int Build(MixFormat *new_format);
    void FreeStages();
    long OpenInGroup(MixSource *source, const ModeList *modes);
    void SetInputModes(long handle, float volume, const ModeList *modes);
    void Refresh();

private:
    MixGroup *FindGroup(const ModeList *modes);

    SoundList<MixGroup *, MixGroup *&> groups;
    SoftwareMixer *mixer;
    long next_handle;
};

int CreateGroupMixer(GroupMixer **mixer, MixFormat *format);
void DestroyGroupMixer(GroupMixer **mixer);

#endif
