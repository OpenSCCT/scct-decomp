// surface_player.cpp -- the stage that plays the noise of a surface that something rolls or scrapes on

#include "project_info.h"
#include "random_number.h"
#include "surface_player.h"
#include "volume_tables.h"

#define SILENCE_VOLUME (-96 << 16)
#define CENTRE_PAN 0x40

// SurfacePlayer::SurfacePlayer
SurfacePlayer::SurfacePlayer(float new_max_speed, float new_pitch, long new_surface)
{
    is_silent = 0;
    is_playing = 0;
    position = 0;
    source = 0;
    output = 0;
    surface = new_surface;
    pitch = new_pitch;
    max_speed = new_max_speed;
}

// SurfacePlayer::Open: the stage has no source
int SurfacePlayer::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// SurfacePlayer::Reopen: the stage has no source
int SurfacePlayer::Reopen(MixSource *source, int input)
{
    return 0;
}

// SurfacePlayer::Close: the stage has no source
int SurfacePlayer::Close(int input)
{
    return 0;
}

// SurfacePlayer::SupportsFormat: one channel of 16 bits
int SurfacePlayer::SupportsFormat(MixFormat *other)
{
    if (other->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (other->bits != 16) {
        return 0;
    }
    if (other->channels != 1) {
        return 0;
    }
    return 1;
}

// SurfacePlayer::IsValidFormat: whether a format is that of the stage, apart from the channels
int SurfacePlayer::IsValidFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// SurfacePlayer::GetTime: how long the sound has been playing
long SurfacePlayer::GetTime()
{
    if (is_playing) {
        return (long)((float)position / (float)(unsigned long)format.rate * 65536.0f);
    }
    return MIX_NO_TIME;
}

// SurfacePlayer::Read: reads the loop unless it cannot be heard
int SurfacePlayer::Read(MixBlock *block, unsigned long *written, void *owner)
{
    switch (state) {
    case STATE_PLAYING:
        break;
    case STATE_PAUSED:
        *written = 0;
        return MIX_PAUSED;
    case STATE_ENDED:
        *written = 0;
        return MIX_ENDED;
    default:
        *written = 0;
        return MIX_ERROR;
    }
    if (is_playing && !is_silent) {
        output->Read(block, written, this);
        return MIX_DATA;
    }
    *written = block->samples;
    return MIX_SILENCE;
}

// SurfacePlayer::InitVoiceParam: a voice in the middle with a volume and a pitch
void SurfacePlayer::InitVoiceParam(VoiceParam *param, long volume, long pitch)
{
    SND_fn_vMemsetSnd(param, 0, sizeof(*param));
    param->rVol_dB = volume;
    param->Freq = pitch;
    param->ucPan = CENTRE_PAN;
    param->iFlags = 1;
}

// FindSurfaceLoop: the sample that a surface plays
tdstBlockResourceMem *FindSurfaceLoop(long id)
{
    NamedResource *surface = GetNamedResource(id);
    if (!surface) {
        return 0;
    }
    if (!surface->resource) {
        return 0;
    }
    return surface->resource->eType == TYPE_SAMPLE ? surface->resource : 0;
}

// FindSurfaceSpeed: the speed that belongs to the sample of a surface
float FindSurfaceSpeed(long id)
{
    NamedResource *surface = GetNamedResource(id);
    if (!surface) {
        return 0;
    }
    return surface->loop_speed;
}

// SurfacePlayer::Stop: ends the noise
void SurfacePlayer::Stop()
{
    surface = NO_SURFACE;
    position = 0;
    is_playing = 0;
}

// SurfacePlayer::SetLoop: opens the sample of a surface
int SurfacePlayer::SetLoop(tdstBlockResourceMem *resource, const VoiceParam *param)
{
    if (!resource) {
        goto failed;
    }
    FreeLoop();
    if (CreateLoopedSource(&source, &format, resource, param)) {
failed:
        Stop();
        return 0;
    }
    output = source->GetOutput();
    return 1;
}

// SurfacePlayer::FreeLoop
void SurfacePlayer::FreeLoop()
{
    if (source) {
        DestroyLoopedSource(&source);
    }
}

// SurfacePlayer::HasEnded: whether the noise has been stopped
int SurfacePlayer::HasEnded()
{
    return is_playing == 0;
}

// SurfacePlayer::Pause: pauses the stage and the loop
void SurfacePlayer::Pause()
{
    MixSource::Pause();
    source->Pause();
}

// SurfacePlayer::Resume: lets the stage and the loop go on
void SurfacePlayer::Resume()
{
    MixSource::Resume();
    source->Resume();
}

// CreateSurfacePlayer: makes the player of a surface. The player that is freed when the surface has no sample was
// never set.
int CreateSurfacePlayer(SurfacePlayer **player, MixFormat *format, long surface, float max_speed)
{
    SurfacePlayer *new_player;
    tdstBlockResourceMem *resource = FindSurfaceLoop(surface);
    float speed = FindSurfaceSpeed(surface);
    if (resource && speed != 0) {
        new_player = new SurfacePlayer(max_speed, 1.0f / speed, surface);
        if (!new_player) {
            return -1;
        }
        if (new_player->SetFormat(format)) {
            VoiceParam param;
            new_player->InitVoiceParam(&param, SILENCE_VOLUME, 1 << 16);
            if (new_player->SetLoop(resource, &param)) {
                *player = new_player;
                return 0;
            }
        }
    }
    if (new_player) {
        delete new_player;
    }
    return -1;
}

// SurfacePlayer::~SurfacePlayer
SurfacePlayer::~SurfacePlayer()
{
    FreeLoop();
}

// SurfacePlayer::Update: takes how the objects touch now
void SurfacePlayer::Update(float volume, const ContactParam *contact)
{
    if (contact->surface != surface) {
        pitch = 1.0f / FindSurfaceSpeed(contact->surface);
    }
    float speed = contact->speed < max_speed ? contact->speed : max_speed;
    float random = RandomUnit();
    float ratio = speed * pitch;
    ratio *= (random + random - 1.0f) * 0.05f + 1.0f;
    ratio = 0.009f > ratio ? 0.009f : ratio;
    long new_pitch = (long)(ratio * 65536.0f);
    long new_volume;
    if (max_speed > 0) {
        float percent = speed / max_speed * 100.0f;
        new_volume = ConvertLinearToDecibel((long)(percent * 65536.0f)) >> 1;
        new_volume -= (long)(volume * -65536.0f);
        if (new_volume < SILENCE_VOLUME) {
            new_volume = SILENCE_VOLUME;
        }
    } else {
        new_volume = SILENCE_VOLUME;
    }
    is_silent = new_volume == SILENCE_VOLUME;
    VoiceParam param;
    InitVoiceParam(&param, new_volume, new_pitch);
    if (contact->surface != surface) {
        if (!SetLoop(FindSurfaceLoop(contact->surface), &param)) {
            return;
        }
        surface = contact->surface;
    }
    source->SetParam(&param);
}

// SurfacePlayer::Start: begins the noise
void SurfacePlayer::Start(float volume, const ContactParam *contact)
{
    is_playing = 1;
    position = 0;
    Update(volume, contact);
}
