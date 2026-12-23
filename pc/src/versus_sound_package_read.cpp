// versus_sound_package_read.cpp -- reading a streamed sound through its reader
#include "versus_sound_package_files.h"

// FSoundPackageFiles::Seek: moves a reader within its sound; returns the new offset.
DWORD FSoundPackageFiles::Seek(INT Id, DWORD Offset)
{
    // A .wav file has a header of 0x2c bytes before its samples.
    if (Id > NUM_READERS)
        return SetFilePointer((HANDLE)(Id - FIRST_FILE_ID), Offset + 0x2c, 0, FILE_BEGIN);
    if (Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis)
        ov_raw_seek(Readers[Id - 1].Decoder, Offset);
    Readers[Id - 1].Position = Sounds(Readers[Id - 1].SoundIndex).DataStart + Offset;
    if (Readers[Id - 1].Position > Sounds(Readers[Id - 1].SoundIndex).DataEnd)
        Readers[Id - 1].Position = Sounds(Readers[Id - 1].SoundIndex).DataEnd;
    return Readers[Id - 1].Position - Sounds(Readers[Id - 1].SoundIndex).DataStart;
}

// FSoundPackageFiles::ReadHeader: appends the sound's wave header to an array.
DWORD FSoundPackageFiles::ReadHeader(INT Id, TArray<BYTE> &Data)
{
    DWORD BytesRead;
    if (Id > NUM_READERS) {
        HANDLE File = (HANDLE)(Id - FIRST_FILE_ID);
        SetFilePointer(File, 0, 0, FILE_BEGIN);
        Data.Add(0x2c);
        ReadFile(File, &Data(0), 0x2c, &BytesRead, 0);
        return BytesRead;
    }
    if (Sounds(Readers[Id - 1].SoundIndex).Format != SOUNDFORMAT_Vorbis
        && SoundFile != INVALID_HANDLE_VALUE) {
        EnterCriticalSection(&Section);
        SetFilePointer(SoundFile, Sounds(Readers[Id - 1].SoundIndex).Start, 0, FILE_BEGIN);
        INT Size = Sounds(Readers[Id - 1].SoundIndex).DataStart
            - Sounds(Readers[Id - 1].SoundIndex).Start;
        Data.Add(Size);
        BOOL bRead = ReadFile(SoundFile, &Data(0), Size, &BytesRead, 0);
        LeaveCriticalSection(&Section);
        if (bRead && Size == BytesRead)
            return Size;
    }
    return 0;
}

// FSoundPackageFiles::GetInfo: describes a Vorbis sound.
void FSoundPackageFiles::GetInfo(INT Id, _WORD *Channels, DWORD *Rate, FLOAT *Duration)
{
    vorbis_info *Info = ov_info(Readers[Id - 1].Decoder, -1);
    *Channels = Info->channels;
    *Rate = Info->rate;
    *Duration = ov_time_total(Readers[Id - 1].Decoder, -1);
}

// FSoundPackageFiles::Read: reads the next samples; returns how many bytes there are.
DWORD FSoundPackageFiles::Read(INT Id, BYTE *Buffer, DWORD Count, BYTE Part, BYTE Parts)
{
    DWORD Bytes = Count / Parts;
    DWORD BytesRead;
    if (Id > NUM_READERS) {
        ReadFile((HANDLE)(Id - FIRST_FILE_ID), Buffer, Count, &BytesRead, 0);
        return BytesRead;
    }
    if (SoundFile == INVALID_HANDLE_VALUE)
        return 0;
    if (Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis) {
        DWORD Total = 0;
        while (Total < Count) {
            INT Bitstream;
            BytesRead = ov_read(Readers[Id - 1].Decoder, (char *)Buffer + Total, Count - Total, 0,
                2, 1, &Bitstream);
            if (!BytesRead)
                break;
            Total += BytesRead;
        }
        return Total;
    }
    if (Readers[Id - 1].Position + (Parts - Part) * Bytes
        > Sounds(Readers[Id - 1].SoundIndex).DataEnd)
        Bytes = (Sounds(Readers[Id - 1].SoundIndex).DataEnd - Readers[Id - 1].Position)
            / (Parts - Part);
    EnterCriticalSection(&Section);
    if (SoundFile == INVALID_HANDLE_VALUE)
        return 0;
    SetFilePointer(SoundFile, Readers[Id - 1].Position, 0, FILE_BEGIN);
    if (!ReadFile(SoundFile, Buffer, Bytes, &BytesRead, 0) || Bytes != BytesRead) {
        memset(Buffer, 0, Bytes);
        BytesRead = Bytes;
    }
    Readers[Id - 1].Position += BytesRead;
    LeaveCriticalSection(&Section);
    return BytesRead;
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
DWORD Driver_Read(FSoundPackageFiles *Files, INT Id, DWORD Value, BYTE *Buffer, TArray<BYTE> *Data,
    _WORD *Channels, DWORD *Rate, FLOAT *Duration)
{
    Escape(&GMalloc);
    Files->GetInfo(Id, Channels, Rate, Duration);
    Files->GetInfo(Id + 1, Channels, Rate, Duration);
    return Files->Seek(Id, Value) + Files->Seek(Id + 1, Value) + Files->ReadHeader(Id, *Data)
        + Files->ReadHeader(Id + 1, *Data) + Files->Read(Id, Buffer, Value, 1, 2)
        + Files->Read(Id + 1, Buffer, Value, (BYTE)Id, (BYTE)Value);
}
