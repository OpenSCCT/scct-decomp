// versus_sound_vorbis_source.cpp -- how the Vorbis library reads a packaged sound
#include "versus_sound_package_files.h"

// Reads the next part of the sound, up to its end.
unsigned int __cdecl ReadVorbisSource(void *Ptr, unsigned int Size, unsigned int Count,
    void *Source)
{
    FVorbisSource *Vorbis = (FVorbisSource *)Source;
    DWORD Bytes = Size * Count;
    SetFilePointer(Vorbis->File, Vorbis->Position, 0, FILE_BEGIN);
    if (Vorbis->Position + Bytes > Vorbis->End)
        Bytes = Vorbis->End - Vorbis->Position;
    DWORD BytesRead;
    ReadFile(Vorbis->File, Ptr, Bytes, &BytesRead, 0);
    Vorbis->Position += BytesRead;
    return BytesRead;
}
