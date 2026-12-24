// async_buffer_write.cpp -- a write into a DirectSound buffer in several steps

#include "ds_buffer_ex.h"
#include "direct_sound_error.h"
#include "sound_library.h"

// The most bytes one step copies.
#define COPY_STEP 0x10480

// AsyncBufferWrite::Lock
void AsyncBufferWrite::Lock()
{
    if (CHECK_DS(m_lpDSBuffer8->Lock(0, m_dwNbBytes, &m_lpvPtr1, &m_dwBytes1, &m_lpvPtr2, &m_dwBytes2, 0))) {
        state = STATE_COPY;
        Copy();
    } else {
        state = STATE_FAILED;
    }
}

// AsyncBufferWrite::Unlock
void AsyncBufferWrite::Unlock()
{
    state = CHECK_DS(m_lpDSBuffer8->Unlock(m_lpvPtr1, m_dwBytes1, m_lpvPtr2, m_dwBytes2)) ? STATE_DONE : STATE_FAILED;
}

// AsyncBufferWrite::GetResult
AsyncBufferWrite::Result AsyncBufferWrite::GetResult()
{
    if (state == STATE_FAILED) {
        return RESULT_FAILED;
    }
    return state == STATE_DONE ? RESULT_DONE : RESULT_PENDING;
}

// AsyncBufferWrite::Step
void AsyncBufferWrite::Step()
{
    switch (state) {
    case STATE_LOCK:
        Lock();
        break;
    case STATE_COPY:
        Copy();
        break;
    case STATE_UNLOCK:
        Unlock();
        break;
    }
}

// AsyncBufferWrite::Copy
void AsyncBufferWrite::Copy()
{
    if (copied1 < m_dwBytes1) {
        unsigned long size = m_dwBytes1 - copied1;
        if (size > COPY_STEP) {
            size = COPY_STEP;
        }
        SND_fn_vMemCopySnd((unsigned char *)m_lpvPtr1 + copied1, data + copied1, size);
        copied1 += size;
    } else if (copied2 < m_dwBytes2) {
        unsigned long size = m_dwBytes2 - copied2;
        if (size > COPY_STEP) {
            size = COPY_STEP;
        }
        SND_fn_vMemCopySnd((unsigned char *)m_lpvPtr2 + copied2, data + m_dwBytes1 + copied2, size);
        copied2 += size;
    }
    if (copied1 == m_dwBytes1 && copied2 == m_dwBytes2) {
        state = STATE_UNLOCK;
        Unlock();
    }
}
