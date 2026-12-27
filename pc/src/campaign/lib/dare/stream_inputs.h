// stream_inputs.h -- the stages that take the samples the game delivers itself
#ifndef CAMPAIGN_LIB_DARE_STREAM_INPUTS_H
#define CAMPAIGN_LIB_DARE_STREAM_INPUTS_H

#include "linked_list.h"
#include "mix_source.h"

// All names of this header are invented.

// Where the samples of a stream come from. The functions are called with the user pointer first.
enum StreamInputKind { STREAM_INPUT_EMPTY = 0, STREAM_INPUT_CALLBACK = 1, STREAM_INPUT_QUEUE = 2 };

struct StreamSetup {
    long input_kind;
    void *input_callback;           // fills a block or takes back a block that has been played
    void(__stdcall *ended)(void *user);
    void *ended_user;
};

class SampleInput : public MixSource {
public:
    typedef void (*DestroyFunction)(SampleInput **input);

    SampleInput();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual long GetPosByte();
    virtual ~SampleInput();
    virtual int PushBuffer(const MixBlock *block, void *owner, int is_last);
    virtual int PushReset();
    virtual void Clear();
    virtual void Restart();

    void Pause();
    void Resume();
    int IsStereo();

    DestroyFunction destroy;

protected:
    void *user;
    long position;
};

int CreateSampleInput(SampleInput **input, MixFormat *format, const StreamSetup *setup, long id);
void DestroySampleInput(SampleInput **input);

// Asks a function of the game for samples.
class CallbackInput : public SampleInput {
public:
    typedef void(__stdcall *FillFunction)(void *user, unsigned long size, void *data);

    CallbackInput();

    virtual int ReadBytes(MixBlock *block, unsigned long *written, void *owner);
    virtual ~CallbackInput();

private:
    FillFunction fill;
};

// Has no samples.
class EmptyInput : public SampleInput {
public:
    EmptyInput();

    virtual int ReadBytes(MixBlock *block, unsigned long *written, void *owner);
    virtual ~EmptyInput();
};

// Keeps the blocks of the game in a queue until they have been played.
class QueuedInput : public SampleInput {
public:
    typedef void(__stdcall *ReleaseFunction)(void *user, long number, void *owner);

    QueuedInput();

    virtual int ReadBytes(MixBlock *block, unsigned long *written, void *owner);
    virtual ~QueuedInput();
    virtual int PushBuffer(const MixBlock *block, void *owner, int is_last);
    virtual int PushReset();
    virtual void Clear();
    virtual void Restart();

private:
    struct Buffer {
        int is_reset;
        unsigned long size;
        char *data;
        unsigned long position;
        void *owner;
        long number;
        Buffer *next;
        Buffer *previous;
        LinkedList<Buffer> *list;
    };

    // guess: what the queue tells the stages behind it next
    enum Phase { PHASE_FILLING = 0, PHASE_ENDING = 1, PHASE_ENDED = 2 };

    void Append(Buffer *buffer);
    void Drop(Buffer *buffer);

    LinkedList<Buffer> buffers;
    ReleaseFunction release;
    long next_number;
    long unk_40;
    long buffer_count;
    int is_reset_pending;
    int was_reset_last;
    int is_empty;
    Phase phase;
    long full_reads;
};

#endif
