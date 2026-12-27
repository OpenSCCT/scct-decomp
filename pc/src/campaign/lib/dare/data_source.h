// data_source.h -- the stages that take the bytes of a resource from a file or from memory
#ifndef CAMPAIGN_LIB_DARE_DATA_SOURCE_H
#define CAMPAIGN_LIB_DARE_DATA_SOURCE_H

#include "mix_source.h"
#include "resource_layout.h"
#include "sound_stream.h"

extern "C" {
int __stdcall SND_fn_bInitStreamAsyncSnd(unsigned long count, float time);
void __stdcall SND_fn_vDesInitStreamAsyncSnd();
int __stdcall SND_fn_bIsLastStreamAsyncDoneSnd(SoundStreamRequest *stream);
}

// The names SStream, SMemory and SetPosByte are in the error texts. All other names of this header are invented.

class DataSource : public MixSource {
public:
    typedef void (*DestroyFunction)(DataSource **source);

    DataSource();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual ~DataSource();
    virtual int OpenData(const SourceData *data) = 0;
    virtual int SetNextData(const SourceData *data, tdstBlockResourceMem *new_resource) = 0;

    DestroyFunction destroy;
};

// Reads a file while it plays.
class SStream : public DataSource {
public:
    SStream();

    virtual int SupportsFormat(MixFormat *format);
    virtual void SetPosByte(unsigned long position);
    virtual long GetPosByte();
    virtual int ReadBytes(MixBlock *block, unsigned long *read, void *owner);
    virtual ~SStream();
    virtual int OpenData(const SourceData *data);
    virtual int SetNextData(const SourceData *data, tdstBlockResourceMem *new_resource);

private:
    static int HasTooMany();
    void Count();
    void Uncount();

    SoundStreamRequest *next_stream;
    SoundStreamRequest *stream;
    long position;
    int has_ended;
    unsigned long next_size;
    unsigned long size;
    unsigned long next_left;
    unsigned long left;
    int is_counted;
};

// Reads a block of memory.
class SMemory : public DataSource {
public:
    SMemory();

    virtual int SupportsFormat(MixFormat *format);
    virtual void SetPosByte(unsigned long new_position);
    virtual long GetPosByte();
    virtual int ReadBytes(MixBlock *block, unsigned long *read, void *owner);
    virtual ~SMemory();
    virtual int OpenData(const SourceData *new_data);
    virtual int SetNextData(const SourceData *new_data, tdstBlockResourceMem *new_resource);

private:
    unsigned long position;
    SourceData data;
    int was_end_told;
    unsigned long end_size;         // so many bytes before the end, the reader is told of it
};

int InitDataSources();
void EndDataSources();
int CreateDataSource(DataSource **source, const SourceData *data, tdstBlockResourceMem *resource);
void DestroyDataSource(DataSource **source);
int InitStreams();
void EndStreams();
int CreateStream(DataSource **source, const SourceData *data, tdstBlockResourceMem *resource);
void DestroyStream(DataSource **source);
int InitMemorySources();
void EndMemorySources();
int CreateMemorySource(DataSource **source, const SourceData *data, tdstBlockResourceMem *resource);
void DestroyMemorySource(DataSource **source);

extern unsigned long GStreamCount;

#endif
