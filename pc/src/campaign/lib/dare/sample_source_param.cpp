// sample_source_param.cpp -- passes new parameters to a sample
#include <stdio.h>

#include "sample_source.h"
#include "sound_manager.h"

// SampleSource::SetParam: passes the pitch, the volume and the position to the stages
void SampleSource::SetParam(const VoiceParam *param)
{
    PrivateSoundParam converted;
    char message[1024];
    SND_fn_vBestConvertionForSndParToPrivSndPar(*param, &converted, SndManager::GetInstance()->GetPositionFormat(),
                                                resource);
    if (((SampleResource *)resource)->source.is_external && converted.pitch > 1 << 16) {
        sprintf(message,
                "Pitch factor cannot be greater than 1.0 for streamed resource 0x%x.\n"
                "Pitch ratio will be clamp to 1.0)",
                resource->Id);
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, message, 3);
        converted.pitch = 1 << 16;
    }
    converted.volume += ((SampleResource *)resource)->volume;
    if (converted.volume < SILENCE_VOLUME) {
        converted.volume = SILENCE_VOLUME;
    }
    chain->SetParam(&converted);
}
