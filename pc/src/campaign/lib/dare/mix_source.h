// mix_source.h -- what every stage of the software mixer has in common
#ifndef CAMPAIGN_LIB_DARE_MIX_SOURCE_H
#define CAMPAIGN_LIB_DARE_MIX_SOURCE_H

#include "sound_library.h"
#include "sound_resource.h"

// SetPosByte is named in an error text. All other names of this header are invented, except that of the export.

extern "C" void __stdcall _snd_assert_message(unsigned long unk_0, unsigned long unk_1, unsigned long unk_2,
                                              const char *message);

// A stage reads samples from the stages in front of it.

#define MIX_NO_TIME (-1 << 16)
#define MIX_TIME_ENDED (-2 << 16)
#define MIX_NO_INPUT (-1)

// What a stage takes or gives.
struct MixFormat {
    long type;
    long bits;
    long channels;
    long rate;
};

struct MixBlock {
    unsigned long samples;
    void *data;
};

// What a read tells about the samples it gave. The meaning of 4 to 8 is a guess.
enum MixResult {
    MIX_ERROR = -1,
    MIX_DATA = 0,
    MIX_PAUSED = 1,
    MIX_ENDED = 2,
    MIX_SILENCE = 3,
    MIX_PART_START = 4,
    MIX_PART_END = 5,
    MIX_FINISHED = 6,
    MIX_SILENT_PART_START = 7,
    MIX_SILENT_PART_END = 8
};

// guess: the values of the first slot of a format
enum MixFormatType { MIX_FORMAT_NONE = 0, MIX_FORMAT_PCM = 1, MIX_FORMAT_BYTES = 2 };

class MixSource {
public:
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    MixSource();

    virtual int Open(MixSource *source) = 0;
    virtual int Reopen(MixSource *source, int input) = 0;
    virtual int Close(int input) = 0;
    virtual int SupportsFormat(MixFormat *format) = 0;
    virtual int IsValidFormat(MixFormat *format);
    virtual int SetFormat(MixFormat *format);
    virtual void SetVolume(long volume);
    virtual void SetPosByte(unsigned long position);
    virtual long GetPosByte();
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual long GetPosition();
    virtual int HasEnded();
    virtual int ReadBytes(MixBlock *block, unsigned long *written, void *owner);
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual void Reset();
    virtual ~MixSource();

    void Pause();
    void Resume();
    void GetFormat(MixFormat *result);
    void ReportError(unsigned long unk_0, unsigned long unk_1, unsigned long unk_2, const char *text);

    // guess: what HasEnded, Pause and Resume keep
    enum State { STATE_PLAYING = 0, STATE_PAUSED = 1, STATE_ENDED = 2 };

    tdstBlockResourceMem *resource;
    State state;
    long input_count;
    MixFormat format;
};

#endif
