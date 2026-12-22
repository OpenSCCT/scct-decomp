// versus_sound_stream_thread.cpp -- the thread that keeps the buffers of the streamed sounds full
#include "versus_uniaudio_subsystem.h"

extern "C" {
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
}
#pragma intrinsic(memset)

// The files the streams read; versus_sound_package_files.h has the whole class.
class FSoundPackageFiles {
public:
    DWORD Seek(INT Id, DWORD Offset);
    DWORD Read(INT Id, BYTE *Buffer, DWORD Count, BYTE Part, BYTE Parts);
};
extern FSoundPackageFiles GSoundPackageFiles;

extern UBOOL GStopStreamThread;                         // RVA 0x391d18, invented name
bool FillSoundBuffer(IDirectSoundBuffer *Buffer, DWORD Offset, const BYTE *Data, DWORD Bytes);

// A stream's buffer holds four parts of this size, and one part is read ahead at a time.
enum { STREAM_PART_BITS = 14, STREAM_PART_SIZE = 1 << STREAM_PART_BITS, STREAM_PARTS = 4 };

// What a stream does now. A source may only ask for the states of ESourceState.
enum EStreamStage {
    STREAM_Stopped = 0,
    STREAM_Filling = 1,
    STREAM_Playing = 2,
    STREAM_Paused = 3,
    STREAM_Ending = 4
};

// FSoundStream as this thread uses it: 0x28 bytes. The names of the stages and parts are invented.
struct FStreamProgress {
    IDirectSoundBuffer *Buffer;
    INT FileIndex;
    DWORD Flags;
    INT Stage;
    INT WantedState;
    INT NextPart;
    INT LastPart;
    INT bReserved;
    BYTE *Data;
    INT Frequency;
};

// UnkFunc_10b0d270: reads the next part of each stream once the last one plays, and starts, pauses
// and stops the streams. It runs until the device shuts down.
DWORD __stdcall UnkFunc_10b0d270(void *Parameter)
{
    TSArray<FStreamProgress> &Streams = *(TSArray<FStreamProgress> *)Parameter;
    while (!GStopStreamThread) {
        for (INT i = 0; i < Streams.Num(); i++) {
            FStreamProgress &Stream = Streams(i);
            if (Stream.Stage != STREAM_Stopped) {
                DWORD Position;
                Stream.Buffer->GetCurrentPosition(&Position, 0);
                INT PlayedPart = Position >> STREAM_PART_BITS;
                if (PlayedPart != Stream.NextPart || Stream.Stage == STREAM_Filling) {
                    DWORD BytesRead = GSoundPackageFiles.Read(Stream.FileIndex, Stream.Data,
                        STREAM_PART_SIZE, 1, 1);
                    if (BytesRead < STREAM_PART_SIZE) {
                        if (Stream.Flags & SOURCE_Loop) {
                            GSoundPackageFiles.Seek(Stream.FileIndex, 0);
                            GSoundPackageFiles.Read(Stream.FileIndex, Stream.Data + BytesRead,
                                STREAM_PART_SIZE - BytesRead, 1, 1);
                        } else {
                            memset(Stream.Data + BytesRead, 0, STREAM_PART_SIZE - BytesRead);
                            if (Stream.Stage != STREAM_Ending && !BytesRead && !Stream.NextPart) {
                                Stream.Stage = STREAM_Ending;
                                Stream.LastPart = Stream.NextPart;
                            }
                        }
                    }
                    FillSoundBuffer(Stream.Buffer, Stream.NextPart << STREAM_PART_BITS,
                        Stream.Data, STREAM_PART_SIZE);
                    Stream.NextPart = (Stream.NextPart + 1) % STREAM_PARTS;
                    if (Stream.Stage == STREAM_Filling && !Stream.NextPart) {
                        Stream.Buffer->SetCurrentPosition(0);
                        Stream.Stage = STREAM_Paused;
                    }
                }
                if (Stream.Stage != Stream.WantedState) {
                    if (Stream.Stage == STREAM_Ending && PlayedPart == Stream.LastPart)
                        Stream.WantedState = SOURCESTATE_Stopped;
                    if (Stream.WantedState == SOURCESTATE_Playing) {
                        if (Stream.Stage == STREAM_Paused) {
                            Stream.Buffer->Play(0, 0, 1);
                            Stream.Stage = STREAM_Playing;
                        }
                    } else if (Stream.WantedState == SOURCESTATE_Paused) {
                        if (Stream.Stage == STREAM_Playing) {
                            Stream.Buffer->Stop();
                            Stream.Stage = STREAM_Paused;
                        }
                    } else if (Stream.WantedState == SOURCESTATE_Stopped) {
                        if (Stream.Stage == STREAM_Playing || Stream.Stage == STREAM_Ending)
                            Stream.Buffer->Stop();
                        Stream.Stage = STREAM_Stopped;
                    }
                }
            }
        }
        Sleep(5);
    }
    return 0;
}
