// pan_filter.h -- the stage that sets the volume of the left and the right speaker
#ifndef CAMPAIGN_LIB_DARE_PAN_FILTER_H
#define CAMPAIGN_LIB_DARE_PAN_FILTER_H

#include "mix_source.h"

// All names of this header are invented. Volumes are 16.16 numbers, gains have 14 bits after the point.

#define VOLUME_ONE (1 << 16)
#define GAIN_ONE (1 << 14)
#define GAIN_SHIFT 14

class PanFilter : public MixSource {
public:
    PanFilter();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetVolume(long volume);
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner) = 0;
    virtual ~PanFilter();
    virtual void SetVolumes(long left, long right);
    virtual void GetWantedVolumes(long *left, long *right);
    virtual void GetVolumes(long *left, long *right);

protected:
    void ScaleMono(const short *samples, short *target, unsigned long count);

    MixSource *source;
    long source_block_size;
    long block_size;
    long source_channels;
    long base_volume;
    long left_volume;
    long right_volume;
    long left_gain;
    long right_gain;
    long wanted_left_volume;
    long wanted_right_volume;
};

// The stage in the form that uses the MMX instructions.
class MmxPanFilter : public PanFilter {
public:
    MmxPanFilter();

    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~MmxPanFilter();

private:
    void ClearBuffer();
    void FreeBuffer();

    MixBlock input;
    unsigned long buffer_size;
};

int CreateMmxPanFilter(MmxPanFilter **filter);
int CreatePanFilter(PanFilter **filter, MixFormat *format);
void DestroyPanFilter(PanFilter **filter);

#endif
