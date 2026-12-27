// software_mixer.h -- adds up what several stages give
#ifndef CAMPAIGN_LIB_DARE_SOFTWARE_MIXER_H
#define CAMPAIGN_LIB_DARE_SOFTWARE_MIXER_H

#include "linked_list.h"
#include "mix_source.h"

// All names of this header are invented.

class SoftwareMixer : public MixSource {
public:
    SoftwareMixer();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int index);
    virtual int Close(int index);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~SoftwareMixer();

private:
    typedef int (SoftwareMixer::*ReadFunction)(MixBlock *block, unsigned long *written, void *owner);

    struct Input {
        MixSource *source;
        long index;
        MixFormat format;
        Input *next;
        Input *previous;
        LinkedList<Input> *list;
    };

    // Samples in memory that the library allocates in 8-byte alignment.
    int ReadInput(Input *input, MixBlock *block, unsigned long *written, int *result);
    int ReadOne(MixBlock *block, unsigned long *written, void *owner);
    int ReadTwo(MixBlock *block, unsigned long *written, void *owner);
    int ReadMany(MixBlock *block, unsigned long *written, void *owner);
    void ClearBuffers();
    void SelectRead();

    void AddSamples(void *target, const void *source, unsigned long size);
    void AddToSum(void *sum, const void *source, unsigned long size);
    void PackSum(void *target, const void *sum, unsigned long size);
    void CopyToSum(void *sum, const void *source, unsigned long size);

    LinkedList<Input> inputs;
    long channels;
    long block_size;
    long next_index;
    MixBlock input_block;
    MixBlock sum_block;
    unsigned long input_block_size;
    unsigned long sum_block_size;
    ReadFunction read;
};

int CreateSoftwareMixer(SoftwareMixer **mixer, MixFormat *format);
void DestroySoftwareMixer(SoftwareMixer **mixer);

#endif
