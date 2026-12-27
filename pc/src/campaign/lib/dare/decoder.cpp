// decoder.cpp -- makes the stage that turns the bytes of a source into samples

#include "decoder.h"

int CreatePcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);
int CreateUbiAdpcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);
int CreateImaAdpcmDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);
int CreateOggDecoder(TDecoder **decoder, MixFormat *format, tdstBlockResourceMem *resource);

// Create_TDecoder: makes the decoder of a compression
int Create_TDecoder(TDecoder **decoder, MixFormat *format, int type, tdstBlockResourceMem *resource)
{
    switch (type) {
    case DECODER_UBI_ADPCM:
        return CreateUbiAdpcmDecoder(decoder, format, resource);
    case DECODER_PCM:
        return CreatePcmDecoder(decoder, format, resource);
    case DECODER_IMA_ADPCM:
        return CreateImaAdpcmDecoder(decoder, format, resource);
    case DECODER_OGG:
        return CreateOggDecoder(decoder, format, resource);
    }
    SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "Create_TDecoder : Invalid decoder type");
    return -1;
}

// DestroyDecoder: every decoder knows the function that frees it
void DestroyDecoder(TDecoder **decoder)
{
    (*decoder)->destroy(decoder);
}

// TDecoder::~TDecoder
TDecoder::~TDecoder()
{
}
