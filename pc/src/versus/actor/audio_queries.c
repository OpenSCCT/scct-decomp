/* audio_queries.c -- script natives that read volumes and music, and join or leave the voice
   chat */
#include "../script/c_script_frame.h"

struct AudioDevice;
struct Sound;
typedef void (__fastcall *AudioAction)(struct AudioDevice *);
typedef float (__fastcall *ReadVolume)(struct AudioDevice *);
typedef int (__fastcall *ReadAudioInt)(struct AudioDevice *);
typedef unsigned char (__fastcall *ReadAudioByte)(struct AudioDevice *);

struct AudioMethods {
    void *before_current_music[34];
    struct Sound *(__fastcall *current_music)(struct AudioDevice *);
    void *before_enter_chat[2];
    AudioAction enter_chat;
    AudioAction leave_chat;
    void *before_voice_mask[4];
    ReadAudioByte voice_mask;
    void *before_voice_to_speakers;
    ReadAudioInt voice_to_speakers;
    void *before_sound[6];
    ReadVolume sound_volume;
    void *before_music;
    ReadVolume music_volume;
    void *before_ambient;
    ReadVolume ambient_volume;
    void *before_voice;
    ReadVolume voice_volume;
    void *before_eax;
    ReadAudioInt eax_enabled;
};

struct AudioDevice {
    const struct AudioMethods *methods;
};
struct Engine {
    unsigned char before_audio[0x34];
    struct AudioDevice *audio;
};
struct Level {
    unsigned char before_engine[0xf0];
    struct Engine *engine;
};
struct AudioActor {
    unsigned char before_level[0x1a4];
    struct Level *level;
};

void __fastcall AActor_execGetSoundVolume(struct AudioActor *self, unsigned reserved_edx,
                                    struct ScriptFrame *frame, float *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->sound_volume(device);
    } else {
        *result = 0;
    }
}

void __fastcall AActor_execGetMusicVolume(struct AudioActor *self, unsigned reserved_edx,
                                    struct ScriptFrame *frame, float *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->music_volume(device);
    } else {
        *result = 0;
    }
}

void __fastcall AActor_execGetAmbientVolume(struct AudioActor *self, unsigned reserved_edx,
                                      struct ScriptFrame *frame, float *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->ambient_volume(device);
    } else {
        *result = 0;
    }
}

void __fastcall AActor_execGetVoiceChatVolume(struct AudioActor *self, unsigned reserved_edx,
                                    struct ScriptFrame *frame, float *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->voice_volume(device);
    } else {
        *result = 0;
    }
}

void __fastcall AActor_execGetCurrentMusic(struct AudioActor *self, unsigned reserved_edx,
                                     struct ScriptFrame *frame, struct Sound **result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->current_music(device);
    }
}

void __fastcall APlayerController_execEnterVoiceChat(struct AudioActor *self, unsigned reserved_edx,
                                  struct ScriptFrame *frame, void *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        device->methods->enter_chat(device);
    }
}

void __fastcall APlayerController_execLeaveVoiceChat(struct AudioActor *self, unsigned reserved_edx,
                                  struct ScriptFrame *frame, void *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        device->methods->leave_chat(device);
    }
}

void __fastcall APlayerController_execGetVoiceMask(struct AudioActor *self, unsigned reserved_edx,
                                  struct ScriptFrame *frame, unsigned char *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->voice_mask(device);
    } else {
        *result = 0;
    }
}

void __fastcall APlayerController_execGetVoiceToSpeakersState(struct AudioActor *self, unsigned reserved_edx,
                                         struct ScriptFrame *frame, int *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->voice_to_speakers(device);
    } else {
        *result = 0;
    }
}

void __fastcall AActor_execisEAXEnabled(struct AudioActor *self, unsigned reserved_edx,
                                   struct ScriptFrame *frame, int *result) {
    struct AudioDevice *device;
    ++frame->code;
    device = self->level->engine->audio;
    if (device) {
        *result = device->methods->eax_enabled(device);
    }
    *result = 0;
}
