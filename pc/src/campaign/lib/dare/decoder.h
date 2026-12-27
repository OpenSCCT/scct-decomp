// decoder.h -- the first stage behind a source, which turns its bytes into samples
#ifndef CAMPAIGN_LIB_DARE_DECODER_H
#define CAMPAIGN_LIB_DARE_DECODER_H

#include "mix_source.h"

// Create_TDecoder is named in an error text. All other names of this header are invented.

class TDecoder : public MixSource {
public:
    typedef void (*DestroyFunction)(TDecoder **decoder);

    TDecoder();
    virtual ~TDecoder();

    DestroyFunction destroy;
};

// guess: the compression of a source
enum DecoderType { DECODER_PCM = 1, DECODER_UBI_ADPCM = 2, DECODER_IMA_ADPCM = 3, DECODER_OGG = 4 };

int Create_TDecoder(TDecoder **decoder, MixFormat *format, int type, tdstBlockResourceMem *resource);
void DestroyDecoder(TDecoder **decoder);

#endif
