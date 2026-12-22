// versus_sound_package_sound_open.cpp -- giving a streamed sound a reader
#include "versus_sound_package_files.h"

unsigned int __cdecl ReadVorbisSource(void *Ptr, unsigned int Size, unsigned int Count,
    void *Source);
extern ov_callbacks VorbisCallbacks;

// Retail keeps these texts in writable data.
extern const TCHAR SoundFolder[];       // L"..\\packages\\sounds\\"
extern const TCHAR WaveExtension[];     // L".wav"

// FSoundPackageFiles::Open: returns the reader of a packaged sound, or opens its own .wav file.
INT FSoundPackageFiles::Open(USound *Sound)
{
    INT Index;
    for (Index = 0; Index < Sounds.Num(); Index++) {
        if (Sounds(Index).Sound == Sound)
            break;
    }
    if (Index == Sounds.Num()) {
        FString Filename(SoundFolder);
        Filename = Filename + Sound->GetName() + WaveExtension;
        HANDLE File = TCHAR_CALL_OS(CreateFileW(*Filename, GENERIC_READ, FILE_SHARE_READ, 0,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0), CreateFileA(TCHAR_TO_ANSI(*Filename),
            GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0));
        if (File != INVALID_HANDLE_VALUE)
            return (INT)File + FIRST_FILE_ID;
        return 0;
    }
    INT i = FindFreeReader();
    if (i < 0)
        return 0;
    Readers[i].SoundIndex = Index;
    Readers[i].bFree = 0;
    Readers[i].Position = Sounds(Index).DataStart;
    if (Sounds(Index).Format == SOUNDFORMAT_Vorbis) {
        Readers[i].Decoder = new OggVorbis_File;
        Readers[i].Source = new FVorbisSource;
        Readers[i].Source->File = SoundFile;
        Readers[i].Source->Start = Readers[i].Position;
        Readers[i].Source->End = Sounds(Readers[i].SoundIndex).DataEnd;
        Readers[i].Source->Position = Readers[i].Position;
        ov_open_callbacks(Readers[i].Source, Readers[i].Decoder, 0, 0, VorbisCallbacks);
    }
    return i + 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
INT Driver_Open(FSoundPackageFiles *Files, USound *A, USound *B)
{
    Escape(&GMalloc);
    return Files->Open(A) + Files->Open(B);
}
