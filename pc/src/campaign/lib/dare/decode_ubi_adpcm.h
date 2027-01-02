// decode_ubi_adpcm.h -- the decoder of samples in the publisher's own ADPCM format
#ifndef CAMPAIGN_LIB_DARE_DECODE_UBI_ADPCM_H
#define CAMPAIGN_LIB_DARE_DECODE_UBI_ADPCM_H

#include "decoder.h"
#include "ubi_adpcm.h"

// All names of this header are invented. Members without a name are known by their offsets only.

class UbiAdpcmDecoder : public TDecoder {
public:
    UbiAdpcmDecoder();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual long GetPosition();
    virtual int Read(MixBlock *target, unsigned long *written, void *owner);
    virtual void Reset();
    virtual ~UbiAdpcmDecoder();

    int AllocateKept();

private:
    enum { KEPT_SIZE = 0x68, CODED_BITS = 4 };

    enum { HEADER_VERSION = 8, MAX_CHANNELS = 6, NO_SAMPLE = 1000000000 };

    // guess: what a file starts with
    struct Chunk {
        unsigned long id;
        unsigned long size;
    };

    // What follows it.
    struct FileHeader {
        unsigned long version;
        unsigned long total_samples;
        unsigned long block_count;
        unsigned long last_block_samples;
        unsigned long block_samples;        // of all channels together
        unsigned long blocks_per_state;
        unsigned long unk_18;
        unsigned long unk_1c;
        unsigned long unk_20;
        unsigned long bits;
        unsigned long kind;
        unsigned long channels;
    };

    // How the codes of a block are to be read.
    struct CodeInfo {
        unsigned long version;
        unsigned long kind;
        unsigned long sample_count;
        unsigned long channels;
        unsigned long unk_10;
        unsigned long bits;
        unsigned long block_samples;
        unsigned long blocks_per_state;
    };

    int StartBlocks();
    int DecodeBlock(unsigned long size);

    FileHeader header;
    CodeInfo *code;
    AdpcmState *channels;
    MixSource *source;
    long unk_60;
    MixBlock input;                 // the codes of a block
    unsigned long decoded_samples;
    char *decoded;
    char *unk_74;
    long unk_78;
    char *unk_7c;
    long unk_80;
    unsigned long kept_size;        // of a state that has not been read completely
    char *kept;
    long sample_size;               // of all channels together
    int is_started;
    int has_state;
    unsigned long block_index;
    unsigned long block_in_state;   // the blocks that have been read since the last state
    unsigned long unk_a0[12];
    unsigned long played_samples;
    int is_seeking;
    long skipped_samples;
    long last_result;
};

int CreateUbiAdpcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);

#endif
