// looped_source_param.cpp -- passes new parameters to a looped sound
#include <stdio.h>

#include "looped_source.h"

// LoopedSource::SetParam: passes the pitch, the volume and the position to the source
void LoopedSource::SetParam(const VoiceParam *new_param)
{
    SND_fn_vMemCopySnd(&param, new_param, sizeof(param));
    if (((SampleResource *)resource)->source.is_external && param.Freq > 1 << 16) {
        char message[1024];
        sprintf(message,
                "Pitch factor cannot be greater than 1.0 for streamed resources 0x%x.\n"
                "Pitch ratio will be clamp to 1.0)",
                resource->Id);
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, message, 3);
        param.Freq = 1 << 16;
    }
    if (source) {
        source->SetParam(&param);
    }
}
