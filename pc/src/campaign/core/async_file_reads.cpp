// async_file_reads.cpp -- FFileStream, files that are read in pieces
#include "file_stream.h"
#include "memory_allocator.h"
#include "platform_windows.h"

// FFileStream::Init: makes the one object of the class on the first call. The name is invented.
FFileStream *FFileStream::Init(INT InMaxStreams)
{
    if (!Instance) {
        Instance = new(L"FFileStream") FFileStream;
        Streams = new(L"FStream[]") FStream[InMaxStreams];
        MaxStreams = InMaxStreams;
        appMemzero(Streams, InMaxStreams * sizeof(FStream));
    }
    return Instance;
}

// FFileStream::Enter: waits until nobody else works on a stream. The name is invented.
void FFileStream::Enter(INT Id)
{
    while (Streams[Id].Locked)
        appSleep(0.0f);
    Streams[Id].Locked = 1;
}

// FFileStream::Leave: lets others work on a stream. The name is invented.
void FFileStream::Leave(INT Id)
{
    Streams[Id].Locked = 0;
}

// FFileStream::CreateStream: opens a file, reads its first pieces and returns its number or -1. The name is invented.
INT FFileStream::CreateStream(const TCHAR *Filename, INT ChunkSize, INT InitialChunks, BYTE *Data, INT Type,
                              void *Owner)
{
    Enter(StreamIndex);
    Streams[StreamIndex].Type = Type;
    Streams[StreamIndex].Owner = Owner;
    if (!Create(StreamIndex, Filename)) {
        appMemzero(&Streams[StreamIndex], sizeof(FStream));
        return -1;
    }
    Streams[StreamIndex].Data = Data;
    Streams[StreamIndex].ChunkSize = ChunkSize;
    Streams[StreamIndex].ChunksRequested = 0;
    Streams[StreamIndex].EndOfFile = 0;
    Streams[StreamIndex].Used = 1;
    Read(StreamIndex, ChunkSize * InitialChunks);
    Leave(StreamIndex);
    INT Id = StreamIndex;
    StreamIndex = (StreamIndex + 1) % MaxStreams;
    return Id;
}

// FFileStream::DestroyStream: closes a stream, on demand after the pieces that are asked for. The name is invented.
void FFileStream::DestroyStream(INT Id, UBOOL bReadRest)
{
    Enter(Id);
    if (Streams[Id].Used) {
        if (bReadRest)
            Read(Id, Streams[Id].ChunkSize * Streams[Id].ChunksRequested);
        Destroy(Id);
    }
    Leave(Id);
}

// FFileStream::RequestChunks: asks for further pieces. The name is invented.
void FFileStream::RequestChunks(INT Id, INT Count, BYTE *Data)
{
    Enter(Id);
    Streams[Id].ChunksRequested += Count;
    Streams[Id].Data = Data;
    Leave(Id);
}

// FFileStream::QueryStream: how many pieces are still to come, and whether the stream goes on. The name is invented.
UBOOL FFileStream::QueryStream(INT Id, INT &ChunksRequested)
{
    Enter(Id);
    ChunksRequested = Streams[Id].ChunksRequested;
    UBOOL Result = !Streams[Id].EndOfFile && Streams[Id].Used;
    Leave(Id);
    return Result;
}

// FFileStream::Exit: ends the thread and frees everything. The name is invented.
void FFileStream::Exit()
{
    if (Instance) {
        Destroyed = 1;
        do
            appSleep(1.0f);
        while (Destroyed == 1);
        if (Streams) {
            delete[] Streams;
            Streams = 0;
        }
        delete Instance;
        Instance = 0;
    }
}

// FFileStream::Read: reads the next Size bytes of a file. The name is invented.
UBOOL FFileStream::Read(INT Id, DWORD Size)
{
    if (!Streams[Id].Handle || !Streams[Id].Data || Streams[Id].Type != ST_Regular)
        return 0;
    DWORD Count = 0;
    UBOOL Result = ReadFile(Streams[Id].Handle, Streams[Id].Data, Size, &Count, 0);
    if (Result)
        Streams[Id].Data += Count;
    if (Count != Size)
        Streams[Id].EndOfFile = 1;
    return Result;
}

// FFileStream::Create: opens the file of a stream. The name is invented.
UBOOL FFileStream::Create(INT Id, const TCHAR *Filename)
{
    if (Streams[Id].Type != ST_Regular)
        return 0;
    HANDLE Handle = GUnicodeOS
        ? CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0)
        : CreateFileA(TCHAR_TO_ANSI(Filename), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                      FILE_ATTRIBUTE_NORMAL, 0);
    if (Handle == INVALID_HANDLE_VALUE) {
        Streams[Id].Handle = 0;
        return 0;
    }
    Streams[Id].Handle = Handle;
    return 1;
}

// FFileStream::Destroy: closes the file of a stream. The name is invented.
UBOOL FFileStream::Destroy(INT Id)
{
    if (Streams[Id].Type != ST_Regular)
        return 0;
    if (Streams[Id].Handle)
        CloseHandle(Streams[Id].Handle);
    Streams[Id].Owner = 0;
    Streams[Id].Handle = 0;
    Streams[Id].Used = 0;
    return 1;
}
