/* sound_stream.h -- the files that the sound library reads beside the game */
#ifndef CAMPAIGN_LIB_DARE_SOUND_STREAM_H
#define CAMPAIGN_LIB_DARE_SOUND_STREAM_H

/* The function names are exports. The other names are invented. */

struct SoundStreamRequest;

#define SOUND_STREAM_INVALID ((struct SoundStreamRequest *)-1)

/* What SND_fn_eSynchStreamAsyncSnd says about a read. */
enum StreamReadState {
    STREAM_READ_PART = 0,           /* some of the data arrived */
    STREAM_READ_END = 1,            /* guess: the file ended */
    STREAM_READ_WAIT = 2,           /* guess: there will be more of it later */
    STREAM_READ_UNKNOWN = 3,
    STREAM_READ_NOTHING = 4
};

struct SoundStreamRequest *__stdcall SND_fn_hCreateStreamAsyncSnd(const char *name, long unk);
void __stdcall SND_fn_vStartStreamAsyncSnd(struct SoundStreamRequest *stream, unsigned long start,
                                           unsigned long size);
int __stdcall SND_fn_eSynchStreamAsyncSnd(struct SoundStreamRequest *stream, unsigned long size,
                                          void *target, unsigned long *read);
void __stdcall SND_fn_vAbortLastStreamAsyncSnd(struct SoundStreamRequest *stream);
void __stdcall SND_fn_vDestroyStreamAsyncSnd(struct SoundStreamRequest *stream);

#endif
