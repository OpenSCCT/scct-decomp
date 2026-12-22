// versus_sound_vorbis_tell.cpp -- where the Vorbis library stands within a packaged sound
#include "versus_sound_package_files.h"

// 0x20d960: the reading position, counted from the sound's start.
long __cdecl TellVorbisSource(void *Source)
{
    FVorbisSource *Vorbis = (FVorbisSource *)Source;
    return Vorbis->Position - Vorbis->Start;
}
