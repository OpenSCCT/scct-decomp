// sample_buffer_loader.cpp -- creates the DirectSound buffers of a sample and fills them, step by step

#include "sample_loader.h"
#include "direct_sound_error.h"

// SampleBufferLoader::SampleBufferLoader
SampleBufferLoader::SampleBufferLoader(IDirectSound8 *device, Sample *new_sample)
    : is_3d(0), m_lpDSObject8(device)
{
    attack_size = 0;
    loop_size = 0;
    attack = 0;
    loop = 0;
    sample = new_sample;
    data = sample->data;
    write = (AsyncBufferWrite *)-1;
    state = STATE_INIT;
}

// SampleBufferLoader::GetResult
SampleBufferLoader::Result SampleBufferLoader::GetResult()
{
    switch (state) {
    case STATE_FAILED:
        return RESULT_FAILED;
    case STATE_DONE:
        return RESULT_DONE;
    }
    return RESULT_PENDING;
}

// SampleBufferLoader::Init
void SampleBufferLoader::Init()
{
    SND_fn_vMemsetSnd(&format, 0, sizeof(format));
    format.wFormatTag = 1;
    format.nChannels = (WORD)sample->channels;
    format.nSamplesPerSec = sample->rate;
    format.wBitsPerSample = (WORD)sample->bits;
    format.nBlockAlign = format.wBitsPerSample / 8 * format.nChannels;
    format.nAvgBytesPerSec = format.nBlockAlign * format.nSamplesPerSec;
    format.cbSize = 0;
    memset(&m_dsBufferDesc, 0, sizeof(m_dsBufferDesc));
    m_dsBufferDesc.dwSize = sizeof(m_dsBufferDesc);
    if (sample->channels == 1 && sample->is_3d) {
        m_dsBufferDesc.dwFlags = DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRL3D;
        m_dsBufferDesc.guid3DAlgorithm = RDSound3D::Get3DAlgorithm();
        is_3d = 1;
    } else {
        m_dsBufferDesc.dwFlags = DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
        is_3d = 0;
    }
    m_dsBufferDesc.lpwfxFormat = &format;
    m_dsBufferDesc.dwFlags |= DSBCAPS_GLOBALFOCUS;
    if (sample->looped) {
        loop_size = sample->size - sample->attack_size;
        attack_size = sample->attack_size;
    } else {
        loop_size = 0;
        attack_size = sample->size;
    }
    state = STATE_CREATE_ATTACK;
}

// SampleBufferLoader::CreateAttackBuffer
void SampleBufferLoader::CreateAttackBuffer()
{
    IDirectSoundBuffer *lpAttackDSBuffer = 0;
    int writing = 0;

    if (attack_size != 0) {
        attack = new DSBufferEx;
        if (attack) {
            if (loop_size == 0) {
                m_dsBufferDesc.dwBufferBytes = attack_size;
            } else {
                m_dsBufferDesc.dwBufferBytes = attack_size - (long)(sample->bytes_per_second * -0.2f);
            }
            if (m_dsBufferDesc.dwBufferBytes > attack_size + loop_size) {
                m_dsBufferDesc.dwBufferBytes = attack_size + loop_size;
            }
            if (CHECK_DS(m_lpDSObject8->CreateSoundBuffer(&m_dsBufferDesc, &lpAttackDSBuffer, NULL))
                && attack->SetBuffer(lpAttackDSBuffer, is_3d, RDSound3D::IsEAXSupported())) {
                SAFE_RELEASE(lpAttackDSBuffer);
                if (is_3d) {
                    attack->has_room_effect = sample->has_room_effect;
                }
                write = attack->BeginWrite(data, m_dsBufferDesc.dwBufferBytes);
                if (write != (AsyncBufferWrite *)-1) {
                    writing = 1;
                }
            }
            if (!writing) {
                SAFE_RELEASE(lpAttackDSBuffer);
                state = STATE_FAILED;
            } else {
                state = STATE_WRITE_ATTACK;
                Step();
            }
        } else {
            state = STATE_FAILED;
        }
    } else {
        state = STATE_CREATE_LOOP;
        Step();
    }
}

// SampleBufferLoader::WriteAttackBuffer
void SampleBufferLoader::WriteAttackBuffer()
{
    switch (attack->ContinueWrite(write)) {
    case AsyncBufferWrite::RESULT_NONE:
    case AsyncBufferWrite::RESULT_FAILED:
        state = STATE_FAILED;
        break;
    case AsyncBufferWrite::RESULT_PENDING:
        break;
    case AsyncBufferWrite::RESULT_DONE:
        write = (AsyncBufferWrite *)-1;
        state = STATE_CREATE_LOOP;
        break;
    default:
        state = STATE_FAILED;
        break;
    }
}

// SampleBufferLoader::WriteLoopBuffer
void SampleBufferLoader::WriteLoopBuffer()
{
    switch (loop->ContinueWrite(write)) {
    case AsyncBufferWrite::RESULT_NONE:
    case AsyncBufferWrite::RESULT_FAILED:
        state = STATE_FAILED;
        break;
    case AsyncBufferWrite::RESULT_PENDING:
        break;
    case AsyncBufferWrite::RESULT_DONE:
        write = (AsyncBufferWrite *)-1;
        state = STATE_DONE;
        break;
    default:
        state = STATE_FAILED;
        break;
    }
}

// SampleBufferLoader::Step
void SampleBufferLoader::Step()
{
    switch (state) {
    case STATE_INIT:
        Init();
        break;
    case STATE_CREATE_ATTACK:
        CreateAttackBuffer();
        break;
    case STATE_WRITE_ATTACK:
        WriteAttackBuffer();
        break;
    case STATE_CREATE_LOOP:
        CreateLoopBuffer();
        break;
    case STATE_WRITE_LOOP:
        WriteLoopBuffer();
        break;
    case STATE_UNUSED:
        break;
    case STATE_FAILED:
    case STATE_DONE:
        return;
    }
    if (state == STATE_FAILED) {
        Release();
    }
}

// SampleBufferLoader::CreateLoopBuffer
void SampleBufferLoader::CreateLoopBuffer()
{
    IDirectSoundBuffer *lpLoopDSBuffer = 0;
    int writing = 0;

    if (loop_size != 0) {
        loop = new DSBufferEx;
        m_dsBufferDesc.dwBufferBytes = loop_size;
        if (CHECK_DS(m_lpDSObject8->CreateSoundBuffer(&m_dsBufferDesc, &lpLoopDSBuffer, NULL))
            && loop->SetBuffer(lpLoopDSBuffer, is_3d, RDSound3D::IsEAXSupported())) {
            SAFE_RELEASE(lpLoopDSBuffer);
            if (is_3d) {
                loop->has_room_effect = sample->has_room_effect;
            }
            data += attack_size;
            write = loop->BeginWrite(data, m_dsBufferDesc.dwBufferBytes);
            if (write != (AsyncBufferWrite *)-1) {
                writing = 1;
            }
        }
        if (!writing) {
            SAFE_RELEASE(lpLoopDSBuffer);
            state = STATE_FAILED;
        } else {
            state = STATE_WRITE_LOOP;
            Step();
        }
    } else {
        state = STATE_DONE;
    }
}

// SampleBufferLoader::Cancel
void SampleBufferLoader::Cancel()
{
    state = STATE_FAILED;
    Release();
}
