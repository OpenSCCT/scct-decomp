// stream_files.cpp -- FStreamers: the open files that textures or meshes are streamed from
#include "texture_stream_views.h"

// FStreamers::OpenFile: adds a file, or says that it is not there. The name is invented.
UBOOL FStreamers::OpenFile(const TCHAR *Filename)
{
    FStreamer *Streamer = NewStreamer();
    if (Streamer) {
        if (Streamer->Open(Filename)) {
            Files.AddItem(Streamer);
            return 1;
        }
        delete Streamer;
    }
    return 0;
}

// The functions of FStreamers that the callers have in line, as they stand in the binary as well. The name is invented.
void UseStreamers(FStreamers *Streamers, FStreamRead *Read)
{
    void (FStreamers::*Cancel)() = &FStreamers::Cancel;
    void (FStreamers::*Close)() = &FStreamers::Close;
    void (FStreamers::*EndRead)(FStreamRead *) = &FStreamers::EndRead;
    FStreamer *(*New)() = &NewStreamer;
    UBOOL (FStreamers::*IsDone)(FStreamRead *) = &FStreamers::IsDone;
    New();
    (Streamers->*Cancel)();
    (Streamers->*Close)();
    (Streamers->*EndRead)(Read);
    (Streamers->*IsDone)(Read);
}
