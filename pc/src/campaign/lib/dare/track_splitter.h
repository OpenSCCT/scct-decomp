// track_splitter.h -- takes the bytes of several tracks apart, which lie in one file
#ifndef CAMPAIGN_LIB_DARE_TRACK_SPLITTER_H
#define CAMPAIGN_LIB_DARE_TRACK_SPLITTER_H

#include "mix_source.h"

// All names of this header are invented.

// The file starts with a header and the lead, which holds the first bytes of every track behind the list of their
// sizes. Chunks follow, all of one size. A chunk holds a part of every track.
class TrackSplitter : public MixSource {
public:
    enum { MAX_TRACKS = 8, MULTITRACK_VERSION = 7, CHUNK_KIND = 3 };

    TrackSplitter(unsigned long new_track_count);

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual long GetPosByte();
    virtual int ReadBytes(MixBlock *target, unsigned long *written, void *owner);
    virtual ~TrackSplitter();

    int AddReader(void *reader, unsigned long track);
    int RemoveReader(void *reader);
    int SetTrackCount(unsigned long count);

private:
    struct FileHeader {
        unsigned long version;
        unsigned long unk_04;
        unsigned long track_count;
        unsigned long unk_0c;       // guess: larger than the header itself
        unsigned long last_number;
        unsigned long chunk_header_size;
        unsigned long chunk_size;
        unsigned long track_sizes[MAX_TRACKS];
        unsigned long lead_size;
    };

    struct ChunkHeader {
        unsigned long number;
        unsigned long unk_04;
        long kind;
        unsigned long sizes[MAX_TRACKS];
    };

    struct Chunk {
        char *data;
        ChunkHeader *header;
    };

    // Where a track is read in a chunk.
    struct Position {
        unsigned long read;
        unsigned long start;
    };

    struct Reader {
        void *owner;
        char *target;
    };

    // The part of the lead that belongs to a track.
    struct Lead {
        unsigned long size;
        char *data;
        unsigned long position;
        int is_read;
    };

    void Clear();
    int IsHeaderValid();
    void FreeLeads();
    unsigned long CopyTrack(unsigned long size);
    void FindLeads();
    void GrowChunks(unsigned long old_count);
    void ClearChunks(unsigned long first);
    void FindPositions(unsigned long chunk);
    void Unk_1(long unk_0);
    long FindReader(void *owner);
    int HasReader(long track);
    void GrowTracks(unsigned long old_count);
    int ReadLead(MixBlock *target, unsigned long *written);
    int ReadHeader();
    int ReadChunks(unsigned long count);
    unsigned long GetMissingChunks(unsigned long size);
    void GrowFor(unsigned long size);

    MixSource *source;
    char *buffer;
    MixBlock block;
    Reader *readers;
    Chunk *chunks;
    Position **positions;
    char *read_data;
    unsigned long read_size;
    unsigned long *current_chunks;
    int has_source_ended;
    int *has_track_ended;
    int is_ready;
    int is_header_read;
    int has_failed;
    int is_lead_last;
    long current_track;
    unsigned long chunk_count;
    unsigned long last_read_number;
    unsigned long last_read_chunk;
    unsigned long buffer_size;
    unsigned long track_count;
    unsigned long unk_78;
    unsigned long wanted_size;      // what the current track has been asked for
    long position;                  // counts the bytes of the first track
    long reset_track;
    int is_reset_pending;
    FileHeader header;
    char *lead_data;
    Lead *leads;
};

int CreateTrackSplitter(TrackSplitter **splitter, unsigned long track_count);
void DestroyTrackSplitter(TrackSplitter **splitter);

#endif
