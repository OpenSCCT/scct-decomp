// hw_stream_tool.h -- a stream that is mixed into a DirectSound buffer of its own
#ifndef CAMPAIGN_LIB_DARE_HW_STREAM_TOOL_H
#define CAMPAIGN_LIB_DARE_HW_STREAM_TOOL_H

#include "pcm_format.h"
#include "rdsound3d.h"

// CHWStreamToolPC and the members that start with m_ are named in the program's error texts. The other names are
// invented, that of the base class after its one derived class.
class CHWStreamTool {
public:
    enum State { STATE_CLOSED = 1, STATE_ENDING = 2, STATE_READY = 3, STATE_PLAYING = 4 };

    CHWStreamTool();
    ~CHWStreamTool();

    virtual int PrepareBufferParam(const VoiceParam *param) = 0;
    virtual int CreateBuffer() = 0;
    virtual int Play() = 0;
    virtual void GetBlock(MixBlock *block) = 0;
    virtual int LockBlock();
    virtual long UnlockBlock();

    int SupportsFormat(const MixFormat *format);
    int Open(MixSource *new_source, long new_room_effect, unsigned long priority);
    unsigned long GetMissingBlocks();
    int Update();
    State GetState();

    DSBufferEx *m_pDSBufferEx;
    PcmFormat format;
    MixSource *source;
    long room_effect;
    int prepared;
    unsigned long write_position;
    unsigned long last_position;
    unsigned long unk_28;
    float step_time;
    unsigned long buffer_size;
    float buffer_time;
    unsigned long block_size;
    float block_time;
    unsigned long filled;
    unsigned long block_align;
    float bytes_per_millisecond;
    State state;
    unsigned long m_lPrio;
};

class CHWStreamToolPC : public CHWStreamTool {
public:
    CHWStreamToolPC();
    ~CHWStreamToolPC();

    virtual int PrepareBufferParam(const VoiceParam *param);
    virtual int CreateBuffer();
    virtual int Play();
    virtual void GetBlock(MixBlock *block);
    virtual int LockBlock();
    virtual long UnlockBlock();

private:
    int ClearBuffer();

    void *data2;
    unsigned long size1;
    unsigned long size2;
    void *data1;
};

#endif
