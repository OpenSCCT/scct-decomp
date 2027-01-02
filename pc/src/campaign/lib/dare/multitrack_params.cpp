// multitrack_params.cpp -- takes the pitch, the volume and the position of a sound with several tracks
#include "multitrack_source.h"
#include "sound_manager.h"

// MultiTrackSource::SetFirstParam: takes the pitch, the volume and the position before anything plays
void MultiTrackSource::SetFirstParam(const VoiceParam *new_param)
{
    SND_fn_vBestConvertionForSndParToPrivSndPar(*new_param, &sound_param,
                                                SndManager::GetInstance()->GetPositionFormat(), resource);
    if (sound_param.pitch > 1 << 16) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                               "Pitch factor cannot be greater than 1.0 for MultiTrack resources.\n"
                               "Pitch ratio will be clamp to 1.0)", 3);
        sound_param.pitch = 1 << 16;
    }
    SetVolume(0);
}

// MultiTrackSource::SetParam: passes the pitch, the volume and the position to the stages
void MultiTrackSource::SetParam(const VoiceParam *param)
{
    SND_fn_vBestConvertionForSndParToPrivSndPar(*param, &sound_param, SndManager::GetInstance()->GetPositionFormat(),
                                                resource);
    if (sound_param.pitch > 1 << 16) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                               "Pitch factor cannot be greater than 1.0 for MultiTrack resources.\n"
                               "Pitch ratio will be clamp to 1.0)", 3);
        sound_param.pitch = 1 << 16;
    }
    if (converter) {
        converter->SetPitch(sound_param.pitch);
    }
    UpdateVolumes();
}
