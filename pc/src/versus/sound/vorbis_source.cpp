// vorbis_source.cpp -- where the Vorbis library stands within a packaged sound
#include "sound_package_files.h"

enum { SEEK_SET = 0, SEEK_CUR = 1, SEEK_END = 2 };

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

// 0x20d960: the reading position, counted from the sound's start.
long __cdecl TellVorbisSource(void *Source)
{
    FVorbisSource *Vorbis = (FVorbisSource *)Source;
    return Vorbis->Position - Vorbis->Start;
}
