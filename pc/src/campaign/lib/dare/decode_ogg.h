// decode_ogg.h -- the decoder of samples in the Ogg Vorbis format
#ifndef CAMPAIGN_LIB_DARE_DECODE_OGG_H
#define CAMPAIGN_LIB_DARE_DECODE_OGG_H

#include "decoder.h"

extern "C" {
#include "../vorbis/codec.h"
}

// All names of this header are invented.

class OggDecoder : public TDecoder {
public:
    OggDecoder();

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
    virtual ~OggDecoder();

    int CheckProcessor();

private:
    enum { READ_SIZE = 512 };
    enum EndState { END_NONE = 0, END_REACHED = 1, END_TOLD = 2 };

    int ReadHeaders();
    void FreeStream();

    MixSource *source;
    int is_open;
    int is_opening;
    int part_end;                   // an EndState
    int stream_end;                 // an EndState
    MixBlock block;
    unsigned long decoded_samples;  // wait in the library
    long played_samples;
    unsigned long read_size;
    int packet_result;
    ogg_sync_state sync;
    ogg_stream_state stream;
    ogg_page page;
    ogg_packet packet;
    vorbis_info info;
    vorbis_comment comment;
    vorbis_dsp_state dsp;
    vorbis_block decoder_block;
};

// Whether the processor has the SSE instructions.
extern int GHasSse;

// Used by the SSE code. Every element of a vector is the same.
extern const float GSampleMaximum[4];
extern const float GSampleMinimum[4];
extern const float GSampleScale[4];

int CreateOggDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);

#endif
