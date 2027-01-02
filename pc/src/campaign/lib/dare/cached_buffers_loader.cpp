// cached_buffers_loader.cpp -- fills the DirectSound buffers of a sample for the cache

#include "sample_loader.h"

// CachedBuffersLoader::GetResult: how far the load is
CachedBuffersLoader::Result CachedBuffersLoader::GetResult()
{
    switch (state) {
    case STATE_FAILED:
        return RESULT_FAILED;
    case STATE_DONE:
        return RESULT_DONE;
    default:
        return RESULT_PENDING;
    }
}

// CachedBuffersLoader::Wait: waits until the buffers have been filled
void CachedBuffersLoader::Wait()
{
    if (loader) {
        switch (loader->GetResult()) {
        case SampleBufferLoader::RESULT_NONE:
        case SampleBufferLoader::RESULT_FAILED:
            state = STATE_FAILED;
            break;
        case SampleBufferLoader::RESULT_PENDING:
            break;
        case SampleBufferLoader::RESULT_DONE:
            state = STATE_LOADED;
            break;
        default:
            state = STATE_FAILED;
            break;
        }
    } else {
        state = STATE_FAILED;
    }
}

// CachedBuffersLoader::Finish: makes the entry of the cache
void CachedBuffersLoader::Finish()
{
    DSBufferEx *attack = 0;
    DSBufferEx *loop = 0;
    unsigned long attack_size;
    unsigned long loop_size;

    loader->TakeBuffers(&attack, &loop);
    if (sample->looped) {
        attack_size = sample->attack_size;
        loop_size = sample->size - attack_size;
    } else {
        attack_size = sample->size;
        loop_size = 0;
    }
    buffers = new CachedBuffers(reusable, sample, attack, attack_size, loop, loop_size);
    if (!buffers) {
        loader->Cancel();
        state = STATE_FAILED;
    } else {
        state = STATE_DONE;
    }
    delete loader;
    loader = 0;
}

// CachedBuffersLoader::Step: goes on with the load
void CachedBuffersLoader::Step()
{
    if (loader) {
        loader->Step();
    }
    switch (state) {
    case STATE_LOADING:
        Wait();
        break;
    case STATE_LOADED:
        Finish();
        break;
    case STATE_FAILED:
    case STATE_DONE:
        return;
    }
    if (state == STATE_FAILED && loader) {
        delete loader;
        loader = 0;
    }
}
