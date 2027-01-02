// decode_ima_adpcm.h -- the decoder of samples in the IMA-ADPCM format
#ifndef CAMPAIGN_LIB_DARE_DECODE_IMA_ADPCM_H
#define CAMPAIGN_LIB_DARE_DECODE_IMA_ADPCM_H

#include "decoder.h"

extern "C" {
#include "ima_adpcm.h"
}

// The class name is that of the error texts. All other names of this header are invented.

class TImaAdpcm : public TDecoder {
public:
    TImaAdpcm();

    int AllocateInput();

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
    virtual ~TImaAdpcm();

private:
    enum { IMA_ADPCM_VERSION = 5, LEAD_SAMPLES = 10 };

    struct FileHeader {
        char version;
        char unk_01[11];
        char is_stereo;
        char unk_0d[3];
        ImaAdpcmState states[2];
        char has_last_sample;
        char unk_19;
        short last_sample;
    };

    MixSource *source;
    long shift;                     // turns a number of samples into one of bytes
    long played_samples;
    unsigned long lead_samples;     // are not compressed
    unsigned long input_size;
    char *input;
    ImaAdpcmState states[2];
    int is_stereo;
    FileHeader header;
    short pending_sample;
    int has_pending_sample;
    int is_header_read;
    int is_finishing;
};

int CreateImaAdpcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);

#endif
