// hw_stream_tool.cpp -- a stream that is mixed into a DirectSound buffer of its own

#include "hw_stream_tool.h"
#include "direct_sound_error.h"

#define REAL(value) ((value) / 65536.0f)

// The manager of the sound resources, which knows the room effects by their number. The names are invented.
class ResourceManager {
public:
    static int IsRoomEffect(long id);
};

ResourceManager *GetResourceManager();

// CHWStreamToolPC::CHWStreamToolPC
CHWStreamToolPC::CHWStreamToolPC()
{
}

// CHWStreamToolPC::~CHWStreamToolPC
CHWStreamToolPC::~CHWStreamToolPC()
{
}

// CHWStreamToolPC::Play
int CHWStreamToolPC::Play()
{
    unsigned long dwFlags = 0;
    unsigned long dwStatus;

    if (!m_pDSBufferEx->Is3D() || RDSound3D::IsSoftwareOnly()) {
        dwFlags = DSBPLAY_LOCSOFTWARE;
    }
    m_pDSBufferEx->AcquireResources(dwFlags, 0, 0);
    CHECK_DS(m_pDSBufferEx->GetStatus(&dwStatus));
    if (RDSound3D::IsEAXSupported() && (dwStatus & DSBSTATUS_LOCHARDWARE) && m_pDSBufferEx->Is3D()) {
        m_pDSBufferEx->SetRoom();
        m_pDSBufferEx->ApplyOcclusion(1);
    }
    dwFlags |= DSBPLAY_LOOPING;
    return CHECK_DS(m_pDSBufferEx->Play(0, m_lPrio, dwFlags)) ? 1 : 0;
}

// CHWStreamToolPC::ClearBuffer
int CHWStreamToolPC::ClearBuffer()
{
    if (m_pDSBufferEx->m_lpDSBuffer8->Lock(0, buffer_size, &data1, &size1, &data2, &size2, 0) >= 0) {
        SND_fn_vMemsetSnd(data1, 0, buffer_size);
        m_pDSBufferEx->m_lpDSBuffer8->Unlock(data1, size1, data2, size2);
        return 1;
    }
    return 0;
}

// CHWStreamToolPC::LockBlock
int CHWStreamToolPC::LockBlock()
{
    long result = m_pDSBufferEx->m_lpDSBuffer8->Lock(write_position, block_size, &data1, &size1, &data2, &size2, 0);

    if (result == DSERR_BUFFERLOST) {
        m_pDSBufferEx->m_lpDSBuffer8->Restore();
        result = m_pDSBufferEx->m_lpDSBuffer8->Lock(write_position, block_size, &data1, &size1, &data2, &size2, 0);
    }
    if (result >= 0 && size1 == block_size && data2 == 0) {
        return 1;
    }
    UnlockBlock();
    return 0;
}

// CHWStreamToolPC::UnlockBlock
long CHWStreamToolPC::UnlockBlock()
{
    return m_pDSBufferEx->m_lpDSBuffer8->Unlock(data1, size1, data2, size2);
}

// CHWStreamToolPC::GetBlock
void CHWStreamToolPC::GetBlock(MixBlock *block)
{
    block->data = data1;
    block->samples = block_size / block_align;
}

// CHWStreamToolPC::PrepareBufferParam
int CHWStreamToolPC::PrepareBufferParam(const VoiceParam *param)
{
    if (m_pDSBufferEx && &m_pDSBufferEx->m_lpDSBuffer8 && RDSound3D::instance) {
        m_pDSBufferEx->SetVolume(DSBVOLUME_MIN);
        m_pDSBufferEx->SetVolume(DSBVOLUME_MAX);
        if (m_pDSBufferEx->Is3D()) {
            if (param->iFlags & 4) {
                float near_distance = REAL(param->xExtra.stRollOff.rDistSatur);
                float far_distance;
                if (param->xExtra.stRollOff.rDistTransitLinear != -1) {
                    far_distance = REAL(param->xExtra.stRollOff.rDistInaudible);
                } else {
                    far_distance = DS3D_DEFAULTMAXDISTANCE;
                }
                m_pDSBufferEx->m_lpDSBuffer3D8->SetMinDistance(near_distance, DS3D_DEFERRED);
                m_pDSBufferEx->m_lpDSBuffer3D8->SetMaxDistance(far_distance, DS3D_DEFERRED);
            } else {
                m_pDSBufferEx->m_lpDSBuffer3D8->SetMinDistance(RDSound3D::instance->min_distance, DS3D_DEFERRED);
                m_pDSBufferEx->m_lpDSBuffer3D8->SetMaxDistance(RDSound3D::instance->max_distance, DS3D_DEFERRED);
            }
        } else {
            SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, "CHWStreamToolPC::PrepareBufferParam() : Resource should be using 3D rendering",
                                   3);
        }
        prepared = 1;
        return 1;
    }
    return 0;
}

// CHWStreamToolPC::CreateBuffer
int CHWStreamToolPC::CreateBuffer()
{
    float milliseconds_per_byte = 1.0f / bytes_per_millisecond;
    IDirectSoundBuffer *lpDSBuffer = 0;
    WAVEFORMATEX wave_format;
    DSBUFFERDESC dsBufferDesc;
    int created = 0;

    block_size = block_align * format.rate * 40 / 1000;
    block_time = block_size * milliseconds_per_byte;
    buffer_size = block_size * 5;
    buffer_time = buffer_size * milliseconds_per_byte;
    m_pDSBufferEx = new DSBufferEx;
    if (m_pDSBufferEx) {
        SND_fn_vMemsetSnd(&wave_format, 0, sizeof(wave_format));
        wave_format.wFormatTag = 1;
        wave_format.nChannels = (WORD)format.channels;
        wave_format.nSamplesPerSec = format.rate;
        wave_format.wBitsPerSample = (WORD)format.bits;
        wave_format.nBlockAlign = wave_format.wBitsPerSample / 8 * wave_format.nChannels;
        wave_format.nAvgBytesPerSec = wave_format.nBlockAlign * wave_format.nSamplesPerSec;
        wave_format.cbSize = 0;
        memset(&dsBufferDesc, 0, sizeof(dsBufferDesc));
        dsBufferDesc.dwSize = sizeof(dsBufferDesc);
        dsBufferDesc.dwFlags = DSBCAPS_LOCDEFER | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRL3D;
        dsBufferDesc.guid3DAlgorithm = RDSound3D::Get3DAlgorithm();
        dsBufferDesc.dwFlags |= DSBCAPS_GLOBALFOCUS;
        dsBufferDesc.lpwfxFormat = &wave_format;
        dsBufferDesc.dwBufferBytes = buffer_size;
        if (CHECK_DS(RDSound3D::GetDSObject()->CreateSoundBuffer(&dsBufferDesc, &lpDSBuffer, NULL))
            && m_pDSBufferEx->SetBuffer(lpDSBuffer, 1, RDSound3D::IsEAXSupported())) {
            SAFE_RELEASE(lpDSBuffer);
            m_pDSBufferEx->has_room_effect = GetResourceManager()->IsRoomEffect(room_effect);
            if (ClearBuffer()) {
                created = 1;
            }
        }
    }
    if (!created) {
        if (m_pDSBufferEx) {
            delete m_pDSBufferEx;
            m_pDSBufferEx = 0;
        }
        return 0;
    }
    return 1;
}
