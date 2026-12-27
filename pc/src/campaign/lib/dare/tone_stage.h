// tone_stage.h -- the stage that makes a tone that dies away
#ifndef CAMPAIGN_LIB_DARE_TONE_STAGE_H
#define CAMPAIGN_LIB_DARE_TONE_STAGE_H

#include "mix_source.h"

// All names of this header are invented.

class ToneStage : public MixSource {
public:
    ToneStage() { is_playing = 0; amplitude = 0; angular_speed = 0; decay = 0; position = 0; }

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~ToneStage();

    void Start(float volume, float frequency);
    void Stop();

private:
    int is_playing;
    float amplitude;
    float angular_speed;
    float decay;
    unsigned long position;
};

int CreateToneStage(ToneStage **stage, MixFormat *format);
void DestroyToneStage(ToneStage **stage);

#endif
