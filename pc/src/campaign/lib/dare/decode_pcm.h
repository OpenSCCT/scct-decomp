// decode_pcm.h -- the decoder of samples that are not compressed
#ifndef CAMPAIGN_LIB_DARE_DECODE_PCM_H
#define CAMPAIGN_LIB_DARE_DECODE_PCM_H

#include "decoder.h"

// All names of this header are invented.

class PcmDecoder : public TDecoder {
public:
    PcmDecoder();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual int Read(MixBlock *target, unsigned long *written, void *owner);
    virtual ~PcmDecoder();

private:
    MixSource *source;
    MixBlock block;
    long shift;                     // turns a number of samples into one of bytes
};

int CreatePcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);

#endif
