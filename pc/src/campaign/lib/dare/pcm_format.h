// pcm_format.h -- the part of a MixFormat behind its type: what a source hands on to its mixer. The names are invented.
#ifndef CAMPAIGN_LIB_DARE_PCM_FORMAT_H
#define CAMPAIGN_LIB_DARE_PCM_FORMAT_H

struct PcmFormat {
    unsigned long bits;
    unsigned long channels;
    unsigned long rate;
};

#endif
