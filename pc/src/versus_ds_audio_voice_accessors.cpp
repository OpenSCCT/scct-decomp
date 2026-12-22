// versus_ds_audio_voice_accessors.cpp -- the optimised accessors of the voice chat object
//
// guess: they were inline members of a header. The unoptimised voice file calls them out of line
// and the linker kept a copy that an optimised file emitted.
#include "versus_ds_audio_voice.h"

// FVoiceChat::GetBits
SpeexBits *FVoiceChat::GetBits(INT Channel)
{
    return &Channels[Channel].Bits;
}

// FVoiceChat::GetDecoder
void *FVoiceChat::GetDecoder(INT Channel)
{
    return Channels[Channel].Decoder;
}

// FVoiceChat::IsStarted
UBOOL FVoiceChat::IsStarted()
{
    return bStarted;
}

void DriverUse(void *Value);

// Scaffolding for the link, not part of the unit.
void Driver_Accessors(FVoiceChat *Chat, INT First, INT Second)
{
    DriverUse(Chat->GetBits(First));
    DriverUse(Chat->GetBits(Second));
    DriverUse(Chat->GetDecoder(First));
    DriverUse(Chat->GetDecoder(Second));
    if (Chat->IsStarted())
        DriverUse(0);
    if (Chat->IsStarted())
        DriverUse(0);
}
