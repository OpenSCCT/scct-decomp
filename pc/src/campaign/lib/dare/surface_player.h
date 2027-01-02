// surface_player.h -- the stage that plays the noise of a surface that something rolls or scrapes on
#ifndef CAMPAIGN_LIB_DARE_SURFACE_PLAYER_H
#define CAMPAIGN_LIB_DARE_SURFACE_PLAYER_H

#include "looped_source.h"

// All names of this header are invented.

#define NO_SURFACE (-2)

// How two objects touch.
struct ContactParam {
    long body;
    long surface;
    float force;
    float speed;
};

class SurfacePlayer : public MixSource {
public:
    SurfacePlayer(float new_max_speed, float new_pitch, long new_surface);

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~SurfacePlayer();
    virtual void Pause();
    virtual void Resume();

    void Stop();
    void InitVoiceParam(VoiceParam *param, long volume, long pitch);
    int SetLoop(tdstBlockResourceMem *resource, const VoiceParam *param);
    void FreeLoop();
    void Update(float volume, const ContactParam *contact);
    void Start(float volume, const ContactParam *contact);

private:
    int is_silent;
    int is_playing;
    unsigned long position;
    SoundSource *source;
    MixSource *output;
    long surface;
    float pitch;
    float max_speed;
};

int CreateSurfacePlayer(SurfacePlayer **player, MixFormat *format, long surface, float max_speed);
void DestroySurfacePlayer(SurfacePlayer **player);

#endif
