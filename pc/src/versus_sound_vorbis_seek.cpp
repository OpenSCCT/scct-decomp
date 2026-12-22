// versus_sound_vorbis_seek.cpp -- how the Vorbis library moves within a packaged sound
#include "versus_sound_package_files.h"

enum { SEEK_SET = 0, SEEK_CUR = 1, SEEK_END = 2 };

// Moves the reading position within the sound and returns it, counted from the sound's start.
int __cdecl SeekVorbisSource(void *Source, __int64 Offset, int Whence)
{
    FVorbisSource *Vorbis = (FVorbisSource *)Source;
    switch (Whence) {
    case SEEK_SET:
        Vorbis->Position = Vorbis->Start + (DWORD)Offset;
        break;
    case SEEK_CUR:
        Vorbis->Position += (DWORD)Offset;
        break;
    case SEEK_END:
        Vorbis->Position = Vorbis->End + (DWORD)Offset;
        break;
    }
    return Vorbis->Position - Vorbis->Start;
}
