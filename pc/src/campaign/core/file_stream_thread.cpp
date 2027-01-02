// file_stream_thread.cpp -- the thread that reads the files of the streams
#include "file_stream.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(DWORD ExitCode);

// FileStreamThread (0x3d27d0): reads the pieces that were asked for until the program ends. Then it closes all files.
// The name is invented.
DWORD __stdcall FileStreamThread(void *)
{
    while (!FFileStream::Destroyed) {
        for (INT i = 0; i < FFileStream::MaxStreams; i++) {
            FFileStream::Instance->Enter(i);
            if (FFileStream::Streams[i].Used && FFileStream::Streams[i].ChunksRequested) {
                FFileStream::Instance->Read(i, FFileStream::Streams[i].ChunkSize);
                FFileStream::Streams[i].ChunksRequested--;
                FFileStream::Streams[i].Data += FFileStream::Streams[i].ChunkSize;
            }
            FFileStream::Instance->Leave(i);
        }
        Sleep(1);
    }
    for (INT i = 0; i < FFileStream::MaxStreams; i++) {
        FFileStream::Instance->Enter(i);
        if (FFileStream::Streams[i].Handle && FFileStream::Streams[i].Type == ST_Regular) {
            CloseHandle(FFileStream::Streams[i].Handle);
            FFileStream::Streams[i].Owner = 0;
            FFileStream::Streams[i].Handle = 0;
            FFileStream::Streams[i].Used = 0;
        }
        FFileStream::Instance->Leave(i);
    }
    FFileStream::Destroyed = 2;
    ExitThread(0);
}
