// rdsound3d_driver.cpp -- the DirectSound renderer of the sound library

#include "rdsound3d.h"
#include "direct_sound_error.h"
#include "eax_reverb.h"
#include "hw_stream_tool.h"
#include "sample_loader.h"
#include <stdlib.h>

#define MIX_BLOCK_SIZE 0x400
#define REAL(value) ((value) / 65536.0f)
#define THREAD_PRIORITY_ABOVE_NORMAL 1
#define SOURCE_FILE \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private\\engine\\common\\src\\" \
    "toolarch\\renderers\\rdsound3d\\rdsound3d.cpp"
#define FAILED(result) ((long)(result) < 0)

extern "C" {
typedef void(__stdcall *LPTIMECALLBACK)(UINT timer, UINT message, DWORD user, DWORD unused1, DWORD unused2);
typedef DWORD(__stdcall *LPTHREAD_START_ROUTINE)(LPVOID parameter);

struct MSG {
    HWND hwnd;
    UINT message;
    UINT wParam;
    LONG lParam;
    DWORD time;
    LONG x;
    LONG y;
};

__declspec(dllimport) void __stdcall DebugBreak();
__declspec(dllimport) void __stdcall OutputDebugStringA(LPCSTR text);
__declspec(dllimport) HANDLE __stdcall CreateThread(void *attributes, DWORD stack_size, LPTHREAD_START_ROUTINE start,
                                                    LPVOID parameter, DWORD flags, LPDWORD id);
__declspec(dllimport) HANDLE __stdcall GetCurrentThread();
__declspec(dllimport) BOOL __stdcall SetThreadPriority(HANDLE thread, int priority);
__declspec(dllimport) UINT __stdcall RegisterWindowMessageA(LPCSTR name);
__declspec(dllimport) BOOL __stdcall PeekMessageA(MSG *message, HWND window, UINT first, UINT last, UINT remove);
__declspec(dllimport) BOOL __stdcall GetMessageA(MSG *message, HWND window, UINT first, UINT last);
__declspec(dllimport) BOOL __stdcall PostThreadMessageA(DWORD thread, UINT message, UINT wParam, LONG lParam);
__declspec(dllimport) UINT __stdcall timeSetEvent(UINT delay, UINT resolution, LPTIMECALLBACK callback, DWORD user,
                                                  UINT flags);
long __stdcall DirectSoundCreate8(const GUID *device, IDirectSound8 **object, IUnknown *outer);
__declspec(dllimport) long __stdcall EAXDirectSoundCreate8(const GUID *device, IDirectSound8 **object, IUnknown *outer);
}

// The state of the renderer that is not kept in the object.
static const EAXVECTOR GNoPan = { 0.0f, 0.0f, 0.0f };
__declspec(selectany) D3DVECTOR GListenerVelocity = { 0.0f, 0.0f, 0.0f };
__declspec(selectany) MicroParam GListener = { 0 };
static long GVoiceCount = 0;
static long GVoiceCountEntries = 1;
__declspec(selectany) int GTimerRunning = 0;
__declspec(selectany) long GReverbTimer = SND_TIMER_NONE;
__declspec(selectany) long GReverbStart = 0;
__declspec(selectany) long GReverbStepTime = 0x1999;
__declspec(selectany) long GReverbStep = 1 << 16;
__declspec(selectany) RDSound3D *RDSound3D::instance = 0;
__declspec(selectany) IDirectSound8 *RDSound3D::m_lpDSObject8 = 0;
__declspec(selectany) int RDSound3D::eax_supported = 0;
__declspec(selectany) int RDSound3D::created = 0;
__declspec(selectany) int RDSound3D::software_only = 0;
static GUID G3DAlgorithm = { 0 };
__declspec(selectany) LinkedList<Voice> RDSound3D::voices = { 0 };
__declspec(selectany) SoundList<CHWStreamTool *> RDSound3D::streams;
extern const long GPanToMillibels[129];
extern const VoicePoolCallbacks GVoicePoolCallbacks;

ReverbEffect *GetReverbEffect(long id);
void RunMixerCallbacks();
void SetOcclusionState(unsigned long *state, VoiceParam *param);

// RaiseTo: raises the value to the minimum if it is lower
static __forceinline void RaiseTo(long &value, float minimum)
{
    if (value < minimum) {
        value = (long)minimum;
    }
}

static inline int IsValid(DSBufferEx *lpDSBufferEx)
{
    return lpDSBufferEx != 0 && &lpDSBufferEx->m_lpDSBuffer8 != 0;
}

// RDSound3D::SetOutputMode
int RDSound3D::SetOutputMode(long mode)
{
    switch (mode) {
    case 1:
    case 3:
        output_mode = mode;
        return 1;
    }
    return 0;
}

// RDSound3D::SupportsOutputMode
int RDSound3D::SupportsOutputMode(long mode)
{
    if (mode == 1 || mode == 3) {
        return 1;
    }
    return 0;
}

// RDSound3D::GetOutputMode
long RDSound3D::GetOutputMode()
{
    return output_mode;
}

// RDSound3D::GetVoiceCounts
void RDSound3D::GetVoiceCounts(long **counts, long *count)
{
    GVoiceCountEntries = 1;
    GVoiceCount = GetVoiceCount();
    *counts = &GVoiceCount;
    *count = GVoiceCountEntries;
}

// RDSound3D::IsSoftwareVoice
int RDSound3D::IsSoftwareVoice(Voice *voice)
{
    DSBufferEx *attack = voice->buffers->GetAttackBuffer();
    DSBufferEx *loop = voice->buffers->GetLoopBuffer();
    DSBufferEx *pDSBufferEx = attack ? attack : loop;

    if (pDSBufferEx && voice->sample->is_3d && voice->sample->channels == 1) {
        unsigned long dwStatus;
        CHECK_DS(pDSBufferEx->GetStatus(&dwStatus));
        if (!eax_supported || !(dwStatus & DSBSTATUS_LOCHARDWARE)) {
            return 1;
        }
    }
    return 0;
}

// RDSound3D::AdjustParam
void RDSound3D::AdjustParam(Voice *voice, VoiceParam *param)
{
    int positioned = !(param->iFlags & 1);

    PrivateSoundParam renderer;
    if (positioned && SND_fn_ulGetResourceNbChannel(voice->sample) > 1) {
        SND_fn_vSndParToPrivSndPar(*param, &renderer, 0);
        unsigned char pan;
        if (!voice->sample->has_pan) {
            pan = 64;
        } else {
            pan = renderer.position.channels.pan;
        }
        param->rVol_dB = renderer.volume;
        param->ucPan = pan;
        param->Freq = renderer.pitch;
    }
    if (positioned && IsSoftwareVoice(voice)) {
        SetOcclusionState(voice->occlusion_state, param);
    }
    param->rVol_dB += voice->sample->volume;
    if (param->rVol_dB < SND_VOLUME_MIN_DB) {
        param->rVol_dB = SND_VOLUME_MIN_DB;
    }
}

// RDSound3D::SetFormat
int RDSound3D::SetFormat(const MixFormat *new_format)
{
    int result = SoundRenderer::SetFormat(new_format);
    float rate = (float)(unsigned long)format.rate;
    float channels = (float)(unsigned long)format.channels;
    float bits = (float)(unsigned long)format.bits;

    float size = rate * 0.1f;
    size *= channels;
    size *= bits;
    size /= 8.0f;
    size /= 1024.0f;
    size *= 1024.0f;
    tool_size = (long)size;

    float speed = bits / 8.0f;
    speed *= channels;
    speed *= rate;
    bytes_per_second = speed;
    return result;
}

// RDSound3D::Open
int RDSound3D::Open(MixSource *new_source)
{
    if (open_count != 0) {
        return -1;
    }
    MixFormat source_format;
    new_source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return -1;
    }
    source = new_source;
    open_count++;
    return 0;
}

// RDSound3D::Close
int RDSound3D::Close(int force)
{
    if (open_count != 0 && force == 0) {
        open_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// RDSound3D::Reopen
int RDSound3D::Reopen(MixSource *new_source, int force)
{
    MixSource *old_source = source;

    if (!Close(force)) {
        return 0;
    }
    if (Open(new_source) == -1) {
        Open(old_source);
        return 0;
    }
    return 1;
}

// RDSound3D::SupportsFormat
int RDSound3D::SupportsFormat(const MixFormat *other)
{
    if (other->type == format.type && other->bits == format.bits && other->channels == format.channels
        && other->rate == format.rate) {
        return 1;
    }
    return 0;
}

// RDSound3D::GetLatency
long RDSound3D::GetLatency()
{
    return (long)(latency / bytes_per_second * 65536.0f);
}

// RDSound3D::GetPeriod
long RDSound3D::GetPeriod()
{
    return SND_fn_rDivRealRealSnd(400 << 16, 1000 << 16);
}

// RDSound3D::Mix
void RDSound3D::Mix(int block_count)
{
    unsigned long written = 0;

    for (int i = 0; i < block_count; i++) {
        MixBlock block;
        block.data = tool_buffer + tool_read;
        block.samples = MIX_BLOCK_SIZE / block_align;
        switch (source->Read(&block, &written, this)) {
        case 1:
        case 2:
        case 4:
        case 6:
            if (written != 0) {
                unsigned long bytes = written * block_align;
                memset((unsigned char *)block.data + bytes, 0, MIX_BLOCK_SIZE - bytes);
                break;
            }
        case 3:
            memset(block.data, 0, MIX_BLOCK_SIZE);
            break;
        }
        tool_read = (tool_read + MIX_BLOCK_SIZE) % m_lDSSecondBufferDesc.dwBufferBytes;
        if (tool_read > tool_write) {
            tool_filled = tool_read - tool_write;
        } else if (tool_read == tool_write) {
            tool_filled = m_lDSSecondBufferDesc.dwBufferBytes;
        } else {
            tool_filled = tool_read - tool_write + m_lDSSecondBufferDesc.dwBufferBytes;
        }
    }
}

// RDSound3D::UpdateToolBuffer
int RDSound3D::UpdateToolBuffer()
{
    unsigned long dwPlayPos;
    unsigned long dwWritePos;
    void *data1;
    unsigned long size1;
    void *data2;
    unsigned long size2;

    if (CHECK_DS(m_lpDSSecondBuff8->GetCurrentPosition(&dwPlayPos, &dwWritePos))) {
        long safe = dwWritePos - dwPlayPos;
        if (safe < 0) {
            safe += m_lDSSecondBufferDesc.dwBufferBytes;
        }
        if (dwWritePos != last_play_position) {
            elapsed = dwWritePos - last_play_position;
            elapsed_wrapped = elapsed;
            if (elapsed < 0) {
                elapsed_wrapped = elapsed + m_lDSSecondBufferDesc.dwBufferBytes;
            }
            if (average_elapsed == 0.0f) {
                average_elapsed = (float)elapsed_wrapped;
            } else {
                average_elapsed = elapsed_wrapped * 0.02f + average_elapsed * 0.98f;
            }
            float deviation = (float)abs(elapsed_wrapped - (long)average_elapsed);
            if (average_deviation == 0.0f) {
                average_deviation = deviation;
            } else {
                average_deviation = deviation * 0.02f + average_deviation * 0.98f;
            }
            updates_since_lag++;
            int lagging = write_position > last_play_position && write_position <= dwWritePos;
            last_play_position = dwWritePos;

            float wanted = 3.0f * average_elapsed + 5.0f * average_deviation;
            RaiseTo(lead, wanted);
            if (lead < elapsed_wrapped) {
                lead = elapsed_wrapped;
                updates_since_lag = 0;
            }
            long minimum = (long)(bytes_per_second * 0.075f);
            if (lead < minimum) {
                lead = minimum;
            }
            if (lead > (long)(m_lDSSecondBufferDesc.dwBufferBytes - safe)) {
                lead = m_lDSSecondBufferDesc.dwBufferBytes - safe;
            }
            if (updates_since_lag > 1000) {
                if (lead > wanted) {
                    lead = (long)wanted;
                }
                updates_since_lag = 0;
            }

            long available;
            if (lagging) {
                char text[256];
                sprintf(text, "Lag in RDSound3D tool buffer Driver:%d, Renderer:%d\n", elapsed_wrapped, lead);
                OutputDebugStringA(text);
                write_position = dwWritePos;
                tool_read = write_position;
                tool_read = (tool_read - tool_read % MIX_BLOCK_SIZE) % m_lDSSecondBufferDesc.dwBufferBytes;
                tool_write = tool_read;
                write_position = tool_write;
                last_play_position = write_position;
                available = 0;
            } else {
                available = tool_write - dwWritePos;
                if (available < 0) {
                    available += m_lDSSecondBufferDesc.dwBufferBytes;
                }
            }

            long missing = lead - available;
            if (missing < 0) {
                return 1;
            }
            long blocks = missing / MIX_BLOCK_SIZE;
            if (blocks == 0) {
                blocks = 1;
            }
            long bytes = blocks * MIX_BLOCK_SIZE;
            long room = m_lDSSecondBufferDesc.dwBufferBytes - available - safe;
            if (bytes > room) {
                blocks = room / MIX_BLOCK_SIZE;
                bytes = blocks * MIX_BLOCK_SIZE;
            }
            if (blocks == 0) {
                return 1;
            }
            Mix(blocks);
            long result = m_lpDSSecondBuff8->Lock(write_position, bytes, &data1, &size1, &data2, &size2, 0);
            if (result == DSERR_BUFFERLOST) {
                m_lpDSSecondBuff8->Restore();
                result = m_lpDSSecondBuff8->Lock(write_position, bytes, &data1, &size1, &data2, &size2, 0);
            }
            if (!FAILED(result)) {
                SND_fn_vMemCopySnd(data1, tool_buffer + write_position, size1);
                if (data2) {
                    SND_fn_vMemCopySnd(data2, tool_buffer, size2);
                }
                write_position = (write_position + bytes) % m_lDSSecondBufferDesc.dwBufferBytes;
                tool_write = write_position;
                if (tool_write > tool_read) {
                    tool_filled = tool_read - tool_write + m_lDSSecondBufferDesc.dwBufferBytes;
                } else if (tool_write == tool_read) {
                    tool_filled = 0;
                } else {
                    tool_filled = tool_read - tool_write;
                }
                latency = tool_read - dwPlayPos;
                if (latency < 0) {
                    latency += m_lDSSecondBufferDesc.dwBufferBytes;
                }
                if (!FAILED(m_lpDSSecondBuff8->Unlock(data1, size1, data2, size2))) {
                    return 1;
                }
            } else {
                DebugBreak();
            }
        }
    }
    return 0;
}

// RDSound3D::ClearToolBuffer
int RDSound3D::ClearToolBuffer()
{
    void *data1;
    unsigned long size1;
    void *data2;
    unsigned long size2;

    long result = m_lpDSSecondBuff8->Lock(0, m_lDSSecondBufferDesc.dwBufferBytes, &data1, &size1, &data2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        m_lpDSSecondBuff8->Restore();
        result = m_lpDSSecondBuff8->Lock(0, m_lDSSecondBufferDesc.dwBufferBytes, &data1, &size1, &data2, &size2, 0);
    }
    if (!FAILED(result)) {
        memset(data1, 0, size1);
        if (data2) {
            memset(data2, 0, size2);
        }
        if (!FAILED(m_lpDSSecondBuff8->Unlock(data1, size1, data2, size2))) {
            return 1;
        }
    } else {
        DebugBreak();
    }
    return 0;
}

// RDSound3D::Release
void RDSound3D::Release()
{
    if (reverb_timer != SND_TIMER_NONE) {
        SND_fn_vDestroyTimer(reverb_timer);
        reverb_timer = SND_TIMER_NONE;
    }
    if (GReverbTimer != SND_TIMER_NONE) {
        SND_fn_vDestroyTimer(GReverbTimer);
        GReverbTimer = SND_TIMER_NONE;
    }
    SAFE_RELEASE(m_pDummy3DBuffer);
    SAFE_RELEASE(m_lpEAXListener);
    SAFE_RELEASE(m_pDummyListenerSecondaryBuffer);
    if (m_lpDSSecondBuff8) {
        CHECK_DS(m_lpDSSecondBuff8->Stop());
    }
    SAFE_RELEASE(m_lpDSSecondBuff8);
    SAFE_RELEASE(m_lpDSSecondBuff);
    SAFE_RELEASE(m_lpListener3D);
    SAFE_RELEASE(m_lpDSPrimBuff);
    SAFE_RELEASE(m_lpDSObject8);
}

// RDSound3D::PlayBuffers
int RDSound3D::PlayBuffers(DSBufferEx *attack, DSBufferEx *loop, long lPrio, unsigned long rate)
{
    if (attack == 0 && loop == 0) {
        return 0;
    }
    if (attack != 0 && &attack->m_lpDSBuffer8 == 0) {
        return 0;
    }
    if (loop != 0 && &loop->m_lpDSBuffer8 == 0) {
        return 0;
    }
    DSBufferEx *lpDSBufferEx = loop;
    if (attack) {
        lpDSBufferEx = attack;
    }
    unsigned long dwFlags = 0;
    if (!lpDSBufferEx->Is3D() || software_only) {
        dwFlags = DSBPLAY_LOCSOFTWARE;
    }
    lpDSBufferEx->AcquireResources(dwFlags, 0, 0);
    unsigned long dwStatus;
    CHECK_DS(lpDSBufferEx->GetStatus(&dwStatus));
    if (eax_supported && (dwStatus & DSBSTATUS_LOCHARDWARE) && lpDSBufferEx->Is3D()) {
        lpDSBufferEx->SetRoom();
        lpDSBufferEx->ApplyOcclusion(1);
    }
    if (attack == 0) {
        dwFlags |= DSBPLAY_LOOPING;
    }
    if (!CHECK_DS(lpDSBufferEx->Play(0, lPrio, dwFlags))) {
        return 0;
    }
    return 1;
}

// RDSound3D::StopBuffer
int RDSound3D::StopBuffer(DSBufferEx *lpDSBufferEx)
{
    if (IsValid(lpDSBufferEx) && CHECK_DS(lpDSBufferEx->Stop()) && CHECK_DS(lpDSBufferEx->SetCurrentPosition(0))) {
        return 1;
    }
    return 0;
}

// RDSound3D::GetBufferPosition
unsigned long RDSound3D::GetBufferPosition(DSBufferEx *lpDSBufferEx)
{
    unsigned long dwCurPos = 0;
    unsigned long dwWriteCurPos = 0;

    if (lpDSBufferEx == 0) {
        return 0;
    }
    if (&lpDSBufferEx->m_lpDSBuffer8 == 0) {
        return 0;
    }
    if (!CHECK_DS(lpDSBufferEx->GetCurrentPosition(&dwCurPos, &dwWriteCurPos))) {
        return 0;
    }
    return dwCurPos;
}

// RDSound3D::SetBufferPosition
int RDSound3D::SetBufferPosition(DSBufferEx *lpDSBufferEx, unsigned long ulPos)
{
    if (lpDSBufferEx == 0) {
        return 0;
    }
    if (&lpDSBufferEx->m_lpDSBuffer8 == 0) {
        return 0;
    }
    if (!CHECK_DS(lpDSBufferEx->SetCurrentPosition((DWORD)ulPos))) {
        return 0;
    }
    return 1;
}

// SetBufferFrequency
void SetBufferFrequency(DSBufferEx *lpDSBufferEx, const VoiceParam *param, unsigned long rate)
{
    char text[256];

    if (IsValid(lpDSBufferEx) && param) {
        unsigned long frequency = (unsigned long)(REAL(param->Freq) * rate);
        if (frequency > 200000 || frequency < 100) {
            sprintf(text, "frequency: %.0f out of range for Direct Sound", (float)frequency);
            SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, text, 3);
        }
        lpDSBufferEx->SetFrequency(frequency);
    }
}

// SetBufferParam
void SetBufferParam(DSBufferEx *lpDSBufferEx, const VoiceParam *param, unsigned long rate)
{
    if (IsValid(lpDSBufferEx)) {
        if (param) {
            if (lpDSBufferEx->Is3D()) {
                SetBufferFrequency(lpDSBufferEx, param, rate);
                long volume = (long)(REAL(param->rVol_dB) * 100.0f);
                SndVector offset;
                offset.x = param->Pos.x - GListener.pos.x;
                offset.y = param->Pos.y - GListener.pos.y;
                offset.z = param->Pos.z - GListener.pos.z;
                long distance = SND_fn_rPseudoNormeVectorSnd(&offset);
                long wanted = SND_fn_rDistanceToVolumeEx(distance, &param->xExtra.stRollOff);
                RollOffParam rolloff;
                SND_fn_vMemCopySnd(&rolloff, &param->xExtra.stRollOff, sizeof(rolloff));
                rolloff.rDistTransitLinear = rolloff.rDistInaudible = -1;
                long given = SND_fn_rDistanceToVolumeEx(distance, &rolloff);
                if (wanted - given < 0) {
                    volume += (long)(REAL((float)wanted - given) * 100.0f);
                }
                if (volume < DSBVOLUME_MIN) {
                    volume = DSBVOLUME_MIN;
                }
                lpDSBufferEx->SetVolume(volume);
                if (param->iFlags & 1) {
                    SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, "\nSetParam : No position specified for a 3D buffer.  "
                                               "Position requested for 3D buffers.\n)", 3);
                } else {
                    lpDSBufferEx->m_lpDSBuffer3D8->SetPosition(REAL(param->Pos.x), REAL(param->Pos.y),
                                                              -REAL(param->Pos.z), DS3D_DEFERRED);
                    if (param->iFlags & 2) {
                        lpDSBufferEx->m_lpDSBuffer3D8->SetVelocity(GListenerVelocity.x, GListenerVelocity.y,
                                                                  -GListenerVelocity.z, DS3D_DEFERRED);
                    } else {
                        lpDSBufferEx->m_lpDSBuffer3D8->SetVelocity(REAL(param->Vit.x), REAL(param->Vit.y),
                                                                  -REAL(param->Vit.z), DS3D_DEFERRED);
                    }
                }
                unsigned long dwStatus;
                CHECK_DS(lpDSBufferEx->GetStatus(&dwStatus));
                lpDSBufferEx->SetOcclusion(&param->occlusion);
                if (RDSound3D::eax_supported && (dwStatus & DSBSTATUS_LOCHARDWARE)) {
                    lpDSBufferEx->ApplyOcclusion(0);
                }
            } else {
                PrivateSoundParam renderer;
                SND_fn_vSndParToPrivSndPar(*param, &renderer, 0);
                SetBufferFrequency(lpDSBufferEx, param, rate);
                if (!lpDSBufferEx->has_3d) {
                    lpDSBufferEx->SetPan(GPanToMillibels[renderer.position.channels.pan]);
                }
                long volume = (long)(REAL(renderer.volume) * 100.0f);
                if (volume < DSBVOLUME_MIN) {
                    volume = DSBVOLUME_MIN;
                }
                lpDSBufferEx->SetVolume(volume);
            }
        }
    }
}

// RDSound3D::IsBufferPlaying
int RDSound3D::IsBufferPlaying(DSBufferEx *lpDSBufferEx)
{
    unsigned long dwStatus = 0;

    if (IsValid(lpDSBufferEx) && CHECK_DS(lpDSBufferEx->GetStatus(&dwStatus)) && !(dwStatus & DSBSTATUS_TERMINATED)
        && (dwStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING))) {
        return 1;
    }
    return 0;
}

// RDSound3D::Enable3D
void RDSound3D::Enable3D(DSBufferEx *lpDSBufferEx, const VoiceParam *param)
{
    if (lpDSBufferEx->has_3d) {
        if (param->iFlags & 1) {
            lpDSBufferEx->Enable3D(0);
        } else {
            lpDSBufferEx->Enable3D(1);
        }
    }
}

// RDSound3D::Is3DVoice
int RDSound3D::Is3DVoice(const Sample *sample, const VoiceParam *param)
{
    if (sample != 0 && !(param->iFlags & 1) && sample->channels == 1 && sample->is_3d) {
        return 1;
    }
    return 0;
}

// RDSound3D::IsAttackDone
int RDSound3D::IsAttackDone(DSBufferEx *lpDSBufferEx, const Sample *sample)
{
    unsigned long dwCurPos = 0;
    unsigned long dwWriteCurPos = 0;

    if (!IsValid(lpDSBufferEx)) {
        return 0;
    }
    if (lpDSBufferEx->was_played && !IsBufferPlaying(lpDSBufferEx)) {
        return 1;
    }
    unsigned long attack_size = sample->attack_size;
    if (CHECK_DS(lpDSBufferEx->GetCurrentPosition(&dwCurPos, &dwWriteCurPos))) {
        return dwCurPos >= attack_size;
    }
    return 0;
}

// RDSound3D::StartListener
void RDSound3D::StartListener(const MicroParam *listener)
{
    if (m_lpListener3D && listener_state == -1) {
        listener_state = 1;
        UpdateListener(listener);
    }
}

// RDSound3D::StopListener
void RDSound3D::StopListener()
{
    listener_state = -1;
}

// RDSound3D::UpdateListener
void RDSound3D::UpdateListener(const MicroParam *listener)
{
    if (m_lpListener3D && listener_state != -1) {
        DS3DLISTENER parameters;
        parameters.dwSize = sizeof(parameters);
        if (listener) {
            SndVector top;
            SND_fn_vMemCopySnd(&GListener, listener, sizeof(GListener));
            top.x = SND_fn_rMulRealRealSnd(listener->dirtan.y, listener->dirnor.z);
            top.x -= SND_fn_rMulRealRealSnd(listener->dirnor.y, listener->dirtan.z);
            top.y = SND_fn_rMulRealRealSnd(listener->dirnor.x, listener->dirtan.z);
            top.y -= SND_fn_rMulRealRealSnd(listener->dirtan.x, listener->dirnor.z);
            top.z = SND_fn_rMulRealRealSnd(listener->dirtan.x, listener->dirnor.y);
            top.z -= SND_fn_rMulRealRealSnd(listener->dirnor.x, listener->dirtan.y);
            parameters.vPosition.x = REAL(listener->pos.x);
            parameters.vPosition.y = REAL(listener->pos.y);
            parameters.vPosition.z = -REAL(listener->pos.z);
            parameters.vVelocity.x = REAL(listener->vit.x);
            parameters.vVelocity.y = REAL(listener->vit.y);
            parameters.vVelocity.z = -REAL(listener->vit.z);
            parameters.vOrientFront.x = REAL(listener->dirnor.x);
            parameters.vOrientFront.y = REAL(listener->dirnor.y);
            parameters.vOrientFront.z = -REAL(listener->dirnor.z);
            parameters.vOrientTop.x = REAL(top.x);
            parameters.vOrientTop.y = REAL(top.y);
            parameters.vOrientTop.z = -REAL(top.z);
            GListenerVelocity.x = REAL(listener->vit.x);
            GListenerVelocity.y = REAL(listener->vit.y);
            GListenerVelocity.z = -REAL(listener->vit.z);
        } else {
            SND_fn_vMemsetSnd(&GListener, 0, sizeof(GListener));
            memset(&parameters.vPosition, 0, sizeof(parameters.vPosition));
            memset(&parameters.vVelocity, 0, sizeof(parameters.vVelocity));
            memset(&parameters.vOrientFront, 0, sizeof(parameters.vOrientFront));
            parameters.vOrientFront.x = 1.0f;
            memset(&parameters.vOrientTop, 0, sizeof(parameters.vOrientTop));
            parameters.vOrientTop.z = 1.0f;
            GListenerVelocity.x = 0.0f;
            GListenerVelocity.y = 0.0f;
            GListenerVelocity.z = 0.0f;
        }
        parameters.flDistanceFactor = 1.0f;
        parameters.flRolloffFactor = 1.0f;
        parameters.flDopplerFactor = 1.0f;
        m_lpListener3D->SetAllParameters(&parameters, DS3D_DEFERRED);
    }
}

// RDSound3D::SetDopplerFactor
void RDSound3D::SetDopplerFactor(long factor)
{
    if (m_lpListener3D) {
        float value = REAL(factor);
        if (value < DS3D_MINDOPPLERFACTOR) {
            value = DS3D_MINDOPPLERFACTOR;
        } else if (value > DS3D_MAXDOPPLERFACTOR) {
            value = DS3D_MAXDOPPLERFACTOR;
        }
        m_lpListener3D->SetDopplerFactor(value, DS3D_DEFERRED);
    }
}

// RDSound3D::SetRollOff
void RDSound3D::SetRollOff(const RollOffParam *rolloff)
{
    min_distance = REAL(rolloff->rDistSatur);
    if (rolloff->rDistTransitLinear != -1) {
        max_distance = REAL(rolloff->rDistInaudible);
    } else {
        max_distance = DS3D_DEFAULTMAXDISTANCE;
    }
}

// RDSound3D::GetVoiceCount
long RDSound3D::GetVoiceCount()
{
    char text[256];
    long count;

    if (SND_fn_bGetOptions("Sound Manager Options", "NB_AUDIBLE_VOICES", text, sizeof(text))) {
        count = atol(text);
    } else {
        count = 20;
        SND_fn_vMemsetSnd(text, 0, sizeof(text));
        _itoa(count, text, 10);
        SND_fn_vSetOptions("Sound Manager Options", "NB_AUDIBLE_VOICES", text);
    }
    return count;
}

// RDSound3D::SetVoiceCount
void RDSound3D::SetVoiceCount(long count)
{
    char text[256];

    SND_fn_vMemsetSnd(text, 0, sizeof(text));
    _itoa(count, text, 10);
    SND_fn_vSetOptions("Sound Manager Options", "NB_AUDIBLE_VOICES", text);
}

// RDSound3D::IsAvailable
int RDSound3D::IsAvailable()
{
    return 1;
}

// RDSound3D::Slot19
void RDSound3D::Slot19()
{
}

// RDSound3D::Slot21
int RDSound3D::Slot21(int value)
{
    return 1;
}

// RDSound3D::Slot22
int RDSound3D::Slot22(int first, int second)
{
    return 0;
}

// RDSound3D::BeginLoad
SampleLoader *RDSound3D::BeginLoad(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream)
{
    SampleLoader *loader = new SampleLoader(m_lpDSObject8, desc, sample, data, stream);

    if (loader == 0) {
        return (SampleLoader *)-1;
    }
    return loader;
}

// RDSound3D::CreateEAXListener
int RDSound3D::CreateEAXListener()
{
    DSBUFFERDESC dsbdsecondary;
    WAVEFORMATEX wave_format;

    memset(&dsbdsecondary, 0, sizeof(dsbdsecondary));
    memset(&wave_format, 0, sizeof(wave_format));
    wave_format.wFormatTag = 1;
    wave_format.nChannels = 1;
    wave_format.nSamplesPerSec = 11025;
    wave_format.nAvgBytesPerSec = 22050;
    wave_format.nBlockAlign = 2;
    wave_format.wBitsPerSample = 16;
    wave_format.cbSize = 0;
    dsbdsecondary.dwSize = sizeof(dsbdsecondary);
    dsbdsecondary.dwFlags = DSBCAPS_CTRL3D;
    dsbdsecondary.dwBufferBytes = 1024;
    dsbdsecondary.lpwfxFormat = &wave_format;
    if (!CHECK_DS(m_lpDSObject8->CreateSoundBuffer( &dsbdsecondary, &m_pDummyListenerSecondaryBuffer, NULL ))) {
        return 0;
    }
    if (!CHECK_DS(m_pDummyListenerSecondaryBuffer->QueryInterface(IID_IDirectSound3DBuffer, (LPVOID *)&m_pDummy3DBuffer))) {
        return 0;
    }
    if (!CHECK_DS(m_pDummyListenerSecondaryBuffer->QueryInterface( IID_IKsPropertySet, (void**)&m_lpEAXListener))) {
        return 0;
    }
    return 1;
}

// RDSound3D::SetReverbTarget
void RDSound3D::SetReverbTarget(const ReverbEffect *effect)
{
    if (eax_supported) {
        if (effect == 0) {
            SND_fn_vMemCopySnd(&target_reverb, &m_EAXDisabledPreset, sizeof(EAXLISTENERPROPERTIES));
            if (reverb_is_default) {
                SND_fn_vMemCopySnd(&m_lCurrentEAXReverb, &m_EAXDisabledPreset, sizeof(EAXLISTENERPROPERTIES));
            }
        } else {
            target_reverb.lRoom = effect->room;
            target_reverb.lRoomHF = effect->room_hf;
            target_reverb.lRoomLF = effect->room_lf;
            target_reverb.flRoomRolloffFactor = effect->room_rolloff;
            target_reverb.flDecayTime = effect->decay_time;
            target_reverb.flDecayHFRatio = effect->decay_hf_ratio;
            target_reverb.flDecayLFRatio = effect->decay_lf_ratio;
            target_reverb.lReflections = effect->reflections;
            target_reverb.flReflectionsDelay = effect->reflections_delay;
            target_reverb.vReflectionsPan.x = effect->reflections_pan.x;
            target_reverb.vReflectionsPan.y = effect->reflections_pan.y;
            target_reverb.vReflectionsPan.z = effect->reflections_pan.z;
            target_reverb.lReverb = effect->reverb;
            target_reverb.flReverbDelay = effect->reverb_delay;
            target_reverb.vReverbPan.x = effect->reverb_pan.x;
            target_reverb.vReverbPan.y = effect->reverb_pan.y;
            target_reverb.vReverbPan.z = effect->reverb_pan.z;
            target_reverb.ulEnvironment = 26;
            target_reverb.flEnvironmentSize = effect->environment_size;
            target_reverb.flEnvironmentDiffusion = effect->environment_diffusion;
            target_reverb.flAirAbsorptionHF = effect->air_absorption;
            target_reverb.flHFReference = effect->hf_reference;
            target_reverb.flLFReference = effect->lf_reference;
            target_reverb.flEchoDepth = effect->echo_depth;
            target_reverb.flEchoTime = effect->echo_time;
            target_reverb.flModulationDepth = effect->modulation_time;
            target_reverb.flModulationTime = effect->modulation_depth;
            target_reverb.ulFlags = effect->flags;
        }
        if (!eax_enabled && !reverb_is_default) {
            SND_fn_vMemCopySnd(&m_lCurrentEAXReverb, &target_reverb, sizeof(EAXLISTENERPROPERTIES));
        } else {
            reverb_changed = 1;
            reverb_transiting = 1;
        }
    }
}

// RDSound3D::UpdateReverb
void RDSound3D::UpdateReverb()
{
    if (eax_supported && reverb_transiting) {
        if (reverb_changed) {
            long now = SND_fn_rGetCurrentTime(reverb_timer);
            reverb_changed = 0;
            GReverbStart = now;
            GReverbStep = 1 << 16;
        } else {
            long now = SND_fn_rGetCurrentTime(reverb_timer);
            long passed = now - GReverbStart;
            if (passed > SND_fn_rMulRealRealSnd(GReverbStepTime, GReverbStep)) {
                if (passed < 1000 << 16 && (long)(GReverbStep & 0xffff0000) <= 10 << 16) {
                    float part = REAL(SND_fn_rDivRealRealSnd(GReverbStep, 10 << 16));
                    InterpolateReverb(&m_lCurrentEAXReverb, &target_reverb, part, &m_lTransitingEAXReverb, false);
                    CHECK_DS(m_lpEAXListener->Set(DSPROPSETID_EAX_ListenerProperties, DSPROPERTY_EAXLISTENER_ALLPARAMETERS|DSPROPERTY_EAXLISTENER_IMMEDIATE, NULL,0,&m_lTransitingEAXReverb,sizeof(EAXLISTENERPROPERTIES)));
                    GReverbStep += 1 << 16;
                } else {
                    SND_fn_vMemCopySnd(&m_lCurrentEAXReverb, &target_reverb, sizeof(EAXLISTENERPROPERTIES));
                    CHECK_DS(m_lpEAXListener->Set(DSPROPSETID_EAX_ListenerProperties, DSPROPERTY_EAXLISTENER_ALLPARAMETERS|DSPROPERTY_EAXLISTENER_IMMEDIATE, NULL,0,&m_lCurrentEAXReverb,sizeof(EAXLISTENERPROPERTIES)));
                    reverb_transiting = 0;
                }
            }
        }
    }
}

// RDSound3D::InitDisabledReverb
void RDSound3D::InitDisabledReverb()
{
    m_EAXDisabledPreset.lRoom = -10000;
    m_EAXDisabledPreset.lRoomHF = -10000;
    m_EAXDisabledPreset.lRoomLF = -10000;
    m_EAXDisabledPreset.flRoomRolloffFactor = 0.0f;
    m_EAXDisabledPreset.flDecayTime = 0.1f;
    m_EAXDisabledPreset.flDecayHFRatio = 0.1f;
    m_EAXDisabledPreset.flDecayLFRatio = 0.1f;
    m_EAXDisabledPreset.lReflections = -10000;
    m_EAXDisabledPreset.flReflectionsDelay = 0.0f;
    m_EAXDisabledPreset.vReflectionsPan = GNoPan;
    m_EAXDisabledPreset.lReverb = -10000;
    m_EAXDisabledPreset.flReverbDelay = 0.0f;
    m_EAXDisabledPreset.vReverbPan = GNoPan;
    m_EAXDisabledPreset.ulEnvironment = 0;
    m_EAXDisabledPreset.flEnvironmentSize = 100.0f;
    m_EAXDisabledPreset.flEnvironmentDiffusion = 0.0f;
    m_EAXDisabledPreset.flAirAbsorptionHF = -30.0f;
    m_EAXDisabledPreset.flHFReference = 4000.0f;
    m_EAXDisabledPreset.flLFReference = 250.0f;
    m_EAXDisabledPreset.flEchoDepth = 0.0f;
    m_EAXDisabledPreset.flEchoTime = 0.075f;
    m_EAXDisabledPreset.flModulationDepth = 0.0f;
    m_EAXDisabledPreset.flModulationTime = 0.04f;
    m_EAXDisabledPreset.ulFlags = 0x3f;
}

// RDSound3D::CheckEAX
int RDSound3D::CheckEAX()
{
    unsigned long support;

    if (m_lpEAXListener
        && !FAILED(m_lpEAXListener->QuerySupport(DSPROPSETID_EAX_ListenerProperties, DSPROPERTY_EAXLISTENER_ALLPARAMETERS, &support))
        && (support & KSPROPERTY_SUPPORT_GET) && (support & KSPROPERTY_SUPPORT_SET)
        && !FAILED(m_lpEAXListener->QuerySupport(DSPROPSETID_EAX_BufferProperties, DSPROPERTY_EAXBUFFER_ALLPARAMETERS, &support))
        && (support & KSPROPERTY_SUPPORT_GET) && (support & KSPROPERTY_SUPPORT_SET)) {
        return 1;
    }
    return 0;
}

// RDSound3D::IsEAXSupported
int RDSound3D::IsEAXSupported()
{
    if (created) {
        return eax_supported;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Cannot check if EAX is compatible, DirectSound object is not created yet");
    return 0;
}

// RDSound3D::EnableEAX
int RDSound3D::EnableEAX(int enable)
{
    if (created) {
        if (enable) {
            if (eax_supported) {
                if (!eax_enabled) {
                    CHECK_DS(m_lpEAXListener->Set(DSPROPSETID_EAX_ListenerProperties, DSPROPERTY_EAXLISTENER_ALLPARAMETERS | DSPROPERTY_EAXLISTENER_IMMEDIATE, NULL,0,&m_lCurrentEAXReverb,sizeof(EAXLISTENERPROPERTIES)));
                    eax_enabled = 1;
                }
                return 1;
            }
            SND_fn_vDisplayError(E_uwSndFatalErr, "Cannot enable EAX, EAX is not supported on this sound card");
            return 0;
        }
        if (eax_supported && eax_enabled) {
            CHECK_DS(m_lpEAXListener->Set(DSPROPSETID_EAX_ListenerProperties, DSPROPERTY_EAXLISTENER_ALLPARAMETERS | DSPROPERTY_EAXLISTENER_IMMEDIATE, NULL,0,&m_EAXDisabledPreset,sizeof(EAXLISTENERPROPERTIES)));
            eax_enabled = 0;
            return 0;
        }
        return 1;
    }
    SND_fn_vDisplayError(E_uwSndFatalErr, "Cannot enable EAX, DirectSound object is not created yet");
    return 0;
}

// RDSound3D::Get3DAlgorithm
GUID RDSound3D::Get3DAlgorithm()
{
    return G3DAlgorithm;
}

// RDSound3D::SetSoftwareOnly
void RDSound3D::SetSoftwareOnly(int software)
{
    software_only = software;
}

// RDSound3D::IsSoftwareOnly
int RDSound3D::IsSoftwareOnly()
{
    return software_only;
}

// RDSound3D::Set3DAlgorithm
void RDSound3D::Set3DAlgorithm(int quality)
{
    switch (quality) {
    case 0:
        G3DAlgorithm = DS3DALG_HRTF_FULL;
        break;
    case 1:
        G3DAlgorithm = DS3DALG_HRTF_LIGHT;
        break;
    case 2:
        G3DAlgorithm = DS3DALG_NO_VIRTUALIZATION;
        break;
    }
}

// RDSound3D::GetOpenDevice
IDirectSound8 *RDSound3D::GetOpenDevice()
{
    return instance ? m_lpDSObject8 : 0;
}

// RDSound3D::IsVoiceActive
int RDSound3D::IsVoiceActive(Voice *voice)
{
    int active = 0;

    if (voice->stopped) {
        return 1;
    }
    switch (voice->state) {
    case Voice::STATE_CREATED:
        if (voice->buffers) {
            ReturnBuffers(voice->buffers);
            voice->buffers = 0;
        }
        break;
    case Voice::STATE_READY:
        return 1;
    case Voice::STATE_PLAYING:
        if (voice->paused) {
            return 1;
        }
        if (voice->buffers) {
            DSBufferEx *attack = voice->buffers->GetAttackBuffer();
            if (voice->buffers->GetLoopBuffer()) {
                active = 1;
            } else {
                active = IsBufferPlaying(attack);
            }
            if (!active) {
                ReturnBuffers(voice->buffers);
                voice->buffers = 0;
            }
        }
        break;
    }
    if (!active) {
        FreeVoice(voice);
    }
    return active;
}

// RDSound3D::StopVoice
void RDSound3D::StopVoice(Voice *voice)
{
    if (voice->state == Voice::STATE_PLAYING) {
        if (voice->in_loop) {
            StopBuffer(voice->buffers->GetLoopBuffer());
        } else {
            StopBuffer(voice->buffers->GetAttackBuffer());
        }
    }
    if (voice->buffers) {
        ReturnBuffers(voice->buffers);
        voice->buffers = 0;
    }
    FreeVoice(voice);
}

// RDSound3D::GetVoiceTime
long RDSound3D::GetVoiceTime(Voice *voice)
{
    unsigned long position = 0;

    if (voice->stopped) {
        position = voice->stopped_position;
    } else if (voice->paused) {
        return voice->paused_time;
    } else if (voice->state == Voice::STATE_PLAYING) {
        DSBufferEx *attack = voice->buffers->GetAttackBuffer();
        if (voice->in_loop) {
            DSBufferEx *loop = voice->buffers->GetLoopBuffer();
            position = GetBufferPosition(loop);
            if (attack && loop) {
                position += voice->sample->attack_size;
            }
        } else {
            position = GetBufferPosition(attack);
        }
    }
    return (long)((float)position / voice->sample->bytes_per_second * 65536.0f);
}

// RDSound3D::PrepareSample
int RDSound3D::PrepareSample(SampleDesc *desc, Sample *sample, unsigned char *data)
{
    if (!desc->external) {
        sample->data = data;
        sample->voice_count = desc->voice_count;
        sample->buffer_count = desc->buffer_count;
        if (sample->buffer_count != 0) {
            sample->buffers = (CachedBuffers **)SND_fn_pvMallocSnd(sample->buffer_count * sizeof(CachedBuffers *));
        } else {
            sample->buffers = 0;
        }
        for (unsigned long i = 0; i < sample->buffer_count; i++) {
            sample->buffers[i] = CreateBuffers(sample, 1);
        }
        if (sample->voice_count != -1) {
            sample->voices = new VoicePool;
            if (sample->voices) {
                sample->voices->Init(&GVoicePoolCallbacks, sample->voice_count);
            }
        } else {
            sample->voices = 0;
        }
    } else {
        sample->stream_data = data;
    }
    return 1;
}

// RDSound3D::UnloadSample
void RDSound3D::UnloadSample(Sample *sample, int force)
{
    if (sample->loaded && !sample->external) {
        if (sample->voices) {
            delete sample->voices;
            sample->voices = 0;
        }
        if (sample->buffers) {
            for (unsigned long i = 0; i < sample->buffer_count; i++) {
                delete sample->buffers[i];
            }
            SND_fn_vFreeSnd(sample->buffers);
            sample->buffers = 0;
        }
        if (sample->data && force) {
            SND_fn_vFreeSnd(sample->data);
            sample->data = 0;
        }
        for (CachedBuffers *buffers = TakeBuffers(sample); buffers; buffers = TakeBuffers(sample)) {
            delete buffers;
        }
    }
}

// RDSound3D::CreateDevice
int RDSound3D::CreateDevice(const MixFormat *output, HWND hwnd)
{
    int has_eax;

    if (EAXDirectSoundCreate8(0, &m_lpDSObject8, 0) != DS_OK) {
        has_eax = 0;
        if (DirectSoundCreate8(0, &m_lpDSObject8, 0) != DS_OK) {
            return -1;
        }
    } else {
        has_eax = 1;
    }
    if (!CHECK_DS(m_lpDSObject8->SetCooperativeLevel(hwnd, DSSCL_PRIORITY))) {
        goto failed;
    }
    memset(&m_lDSPrimBufferDesc, 0, sizeof(m_lDSPrimBufferDesc));
    m_lDSPrimBufferDesc.dwSize = sizeof(m_lDSPrimBufferDesc);
    m_lDSPrimBufferDesc.dwFlags = DSBCAPS_CTRL3D | DSBCAPS_PRIMARYBUFFER;
    if (!CHECK_DS(m_lpDSObject8->CreateSoundBuffer(&m_lDSPrimBufferDesc, &m_lpDSPrimBuff, NULL))) {
        goto failed;
    }
    if (!CHECK_DS(m_lpDSPrimBuff->QueryInterface(IID_IDirectSound3DListener8, (LPVOID*)&m_lpListener3D))) {
        goto failed;
    }
    WAVEFORMATEX wave_format;
    SND_fn_vMemsetSnd(&wave_format, 0, sizeof(wave_format));
    switch (output->type) {
    case 1:
        wave_format.wFormatTag = 1;
        wave_format.nChannels = (unsigned short)output->channels;
        wave_format.nSamplesPerSec = output->rate;
        wave_format.wBitsPerSample = (unsigned short)output->bits;
        wave_format.nBlockAlign = wave_format.wBitsPerSample / 8 * wave_format.nChannels;
        wave_format.nAvgBytesPerSec = wave_format.nBlockAlign * wave_format.nSamplesPerSec;
        wave_format.cbSize = 0;
        break;
    }
    m_lpDSPrimBuff->SetFormat(&wave_format);

    memset(&m_lDSSecondBufferDesc, 0, sizeof(m_lDSSecondBufferDesc));
    m_lDSSecondBufferDesc.dwSize = sizeof(m_lDSSecondBufferDesc);
    m_lDSSecondBufferDesc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY
                                    | DSBCAPS_LOCSOFTWARE;
    m_lDSSecondBufferDesc.lpwfxFormat = &wave_format;
    unsigned long size;
    size = wave_format.nAvgBytesPerSec * 400 / 1000 / MIX_BLOCK_SIZE * MIX_BLOCK_SIZE;
    if (size % wave_format.nBlockAlign != 0) {
        size += wave_format.nBlockAlign - size % wave_format.nBlockAlign;
    }
    m_lDSSecondBufferDesc.dwBufferBytes = size;
    if (!CHECK_DS(m_lpDSObject8->CreateSoundBuffer(&m_lDSSecondBufferDesc, &m_lpDSSecondBuff, NULL))) {
        goto failed;
    }
    unsigned long speakers;
    m_lpDSObject8->GetSpeakerConfig(&speakers);
    if (!CHECK_DS(m_lpDSSecondBuff->QueryInterface(IID_IDirectSoundBuffer8, (LPVOID*)&m_lpDSSecondBuff8))) {
        goto failed;
    }
    if (!ClearToolBuffer()) {
        goto failed;
    }
    if (!CHECK_DS(m_lpDSSecondBuff8->Play(0, 0, DSBPLAY_LOOPING))) {
        goto failed;
    }
    CHECK_DS(m_lpDSSecondBuff8->SetVolume(0));
    CHECK_DS(m_lpDSSecondBuff8->SetPan(0));
    eax_supported = 0;
    if (has_eax && CreateEAXListener() && CheckEAX()) {
        eax_supported = 1;
        SetReverbTarget(0);
        reverb_is_default = 0;
    }
    created = 1;
    return 0;

failed:
    if (m_lpDSSecondBuff8) {
        CHECK_DS(m_lpDSSecondBuff8->Stop());
    }
    SAFE_RELEASE(m_lpDSSecondBuff8);
    SAFE_RELEASE(m_lpDSSecondBuff);
    SAFE_RELEASE(m_lpListener3D);
    SAFE_RELEASE(m_lpDSPrimBuff);
    SAFE_RELEASE(m_lpDSObject8);
    SAFE_RELEASE(m_lpEAXListener);
    return -1;
}

static inline void SetBufferDistances(RDSound3D *renderer, DSBufferEx *lpDSBufferEx, const VoiceParam *param)
{
    if (param->iFlags & 4) {
        float near_distance = REAL(param->xExtra.stRollOff.rDistSatur);
        float far_distance;
        if (param->xExtra.stRollOff.rDistTransitLinear != -1) {
            far_distance = REAL(param->xExtra.stRollOff.rDistInaudible);
        } else {
            far_distance = DS3D_DEFAULTMAXDISTANCE;
        }
        lpDSBufferEx->m_lpDSBuffer3D8->SetMinDistance(near_distance, DS3D_DEFERRED);
        lpDSBufferEx->m_lpDSBuffer3D8->SetMaxDistance(far_distance, DS3D_DEFERRED);
    } else {
        lpDSBufferEx->m_lpDSBuffer3D8->SetMinDistance(renderer->min_distance, DS3D_DEFERRED);
        lpDSBufferEx->m_lpDSBuffer3D8->SetMaxDistance(renderer->max_distance, DS3D_DEFERRED);
    }
}

// RDSound3D::PrepareVoice
int RDSound3D::PrepareVoice(DSBufferEx *attack, DSBufferEx *loop, const VoiceParam *param, long priority,
                            unsigned long rate)
{
    if ((attack == 0 && loop == 0) || (&attack->m_lpDSBuffer8 == 0 && &loop->m_lpDSBuffer8 == 0)) {
        return 0;
    }
    if (attack) {
        attack->SetVolume(DSBVOLUME_MIN);
        attack->SetVolume(0);
        SetBufferParam(attack, param, rate);
    }
    if (loop) {
        loop->SetVolume(DSBVOLUME_MIN);
        loop->SetVolume(0);
        SetBufferParam(loop, param, rate);
    }
    if ((attack ? attack : loop)->Is3D()) {
        if (param->iFlags & 4) {
            float near_distance = REAL(param->xExtra.stRollOff.rDistSatur);
            float far_distance;
            if (param->xExtra.stRollOff.rDistTransitLinear != -1) {
                far_distance = REAL(param->xExtra.stRollOff.rDistInaudible);
            } else {
                far_distance = DS3D_DEFAULTMAXDISTANCE;
            }
            if (attack) {
                attack->m_lpDSBuffer3D8->SetMinDistance(near_distance, DS3D_DEFERRED);
                attack->m_lpDSBuffer3D8->SetMaxDistance(far_distance, DS3D_DEFERRED);
            }
            if (loop) {
                loop->m_lpDSBuffer3D8->SetMinDistance(near_distance, DS3D_DEFERRED);
                loop->m_lpDSBuffer3D8->SetMaxDistance(far_distance, DS3D_DEFERRED);
            }
        } else {
            if (attack) {
                attack->m_lpDSBuffer3D8->SetMinDistance(min_distance, DS3D_DEFERRED);
                attack->m_lpDSBuffer3D8->SetMaxDistance(max_distance, DS3D_DEFERRED);
            }
            if (loop) {
                loop->m_lpDSBuffer3D8->SetMinDistance(min_distance, DS3D_DEFERRED);
                loop->m_lpDSBuffer3D8->SetMaxDistance(max_distance, DS3D_DEFERRED);
            }
        }
    }
    return 1;
}

// RDSound3D::StartLoop
void RDSound3D::StartLoop(Voice *voice)
{
    DSBufferEx *lpDSAttackBufferEx = 0;
    DSBufferEx *lpDSLoopBufferEx;
    unsigned long dwCurPos = 0;
    unsigned long dwWriteCurPos = 0;
    VoiceParam param;

    lpDSAttackBufferEx = voice->buffers->GetAttackBuffer();
    lpDSLoopBufferEx = voice->buffers->GetLoopBuffer();
    CHECK_DS(lpDSAttackBufferEx->GetCurrentPosition(&dwCurPos, &dwWriteCurPos));
    unsigned long attack_size = voice->sample->attack_size;
    unsigned long dwPos = dwCurPos - (long)(voice->sample->bytes_per_second * 0.0f);
    if (dwPos < attack_size) {
        dwPos = 0;
    } else {
        dwPos -= attack_size;
    }
    SND_fn_vMemCopySnd(&param, &voice->param, sizeof(param));
    AdjustParam(voice, &param);
    voice->state = Voice::STATE_CREATED;
    voice->in_loop = 1;
    CHECK_DS(lpDSLoopBufferEx->SetCurrentPosition(dwPos));
    if (PrepareVoice(0, lpDSLoopBufferEx, &param, voice->priority, voice->sample->rate)
        && PlayBuffers(0, lpDSLoopBufferEx, voice->priority, voice->sample->rate)) {
        voice->state = Voice::STATE_PLAYING;
    }
    CHECK_DS(lpDSAttackBufferEx->Stop());
    CHECK_DS(lpDSAttackBufferEx->SetCurrentPosition(0));
}

// RDSound3D::SetReverb
void RDSound3D::SetReverb(long id)
{
    if (id == 0) {
        SetReverbTarget(0);
        return;
    }
    ReverbEffect *effect = GetReverbEffect(id);
    if (effect) {
        SetReverbTarget(effect);
    } else {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid reverb effect Id.");
    }
}

// RDSound3D::ContinueLoad
int RDSound3D::ContinueLoad(SampleLoader *loader)
{
    if (loader == 0 || loader == (SampleLoader *)-1) {
        return 0;
    }
    loader->Step();
    int result = loader->GetResult();
    if (result != 2) {
        delete loader;
    }
    switch (result) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    return 0;
}

// RDSound3D::LoadSample
void RDSound3D::LoadSample(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream)
{
    sample->id = desc->id;
    sample->unk_4 = desc->unk_4;
    sample->volume = desc->volume;
    if (desc->external) {
        sample->sample_format = desc->sample_format;
    } else {
        sample->sample_format = 0;
    }
    sample->external = desc->external;
    sample->has_pan = desc->has_pan;
    sample->is_3d = desc->has_room_effect;
    sample->has_room_effect = desc->is_3d;
    sample->rate = desc->rate;
    sample->bits = desc->bits;
    unsigned long shift = desc->channels;
    sample->channels = shift;
    sample->looped = desc->looped;
    sample->attack_size = desc->attack_size;
    if (sample->looped) {
        sample->size = desc->loop_size + desc->attack_size;
    } else {
        sample->size = desc->attack_size;
    }
    if (sample->sample_format == 1) {
        sample->attack_samples = sample->attack_size >> shift;
        sample->sample_count = sample->size >> shift;
    } else {
        sample->attack_samples = desc->loop_samples;
        sample->sample_count = sample->looped ? desc->loop_sample_count + desc->loop_samples : desc->loop_samples;
    }
    sample->streamed = desc->streamed;
    sample->bytes_per_second = desc->unk_40;
    if (desc->streamed) {
        sample->external = 1;
        desc->external = 1;
        sample->stream_data = stream + desc->stream_offset;
        sample->stream_size = desc->data_offset;
    } else {
        PrepareSample(desc, sample, data);
    }
}

// RDSound3D::Slot23
int RDSound3D::Slot23(int first, int second, int third, int fourth)
{
    return 0;
}

// RDSound3D::UpdateLoops
void RDSound3D::UpdateLoops()
{
    Voice *voice = voices.first;

    while (voice) {
        DSBufferEx *attack = voice->buffers->GetAttackBuffer();
        DSBufferEx *loop = voice->buffers->GetLoopBuffer();
        if (attack && loop && !voice->in_loop && IsAttackDone(attack, voice->sample)) {
            StartLoop(voice);
        }
        voice = voice->next;
    }
}

// RDSound3D::PauseVoice
void RDSound3D::PauseVoice(Voice *voice)
{
    if (voice->state == Voice::STATE_PLAYING) {
        voice->paused_time = instance->GetVoiceTime(voice);
        DSBufferEx *lpDSBufferEx = voice->in_loop ? voice->buffers->GetLoopBuffer() : voice->buffers->GetAttackBuffer();
        CHECK_DS(lpDSBufferEx->Stop());
    }
    voice->paused = 1;
}

// RDSound3D::ResumeVoice
void RDSound3D::ResumeVoice(Voice *voice)
{
    voice->paused = 0;
    if (voice->state == Voice::STATE_PLAYING) {
        VoiceParam param;
        SND_fn_vMemCopySnd(&param, &voice->param, sizeof(param));
        AdjustParam(voice, &param);
        DSBufferEx *attack = voice->in_loop ? 0 : voice->buffers->GetAttackBuffer();
        DSBufferEx *loop = voice->buffers->GetLoopBuffer();
        voice->state = Voice::STATE_CREATED;
        if (PrepareVoice(attack, loop, &param, voice->priority, voice->sample->rate)
            && PlayBuffers(attack, loop, voice->priority, voice->sample->rate)) {
            voice->state = Voice::STATE_PLAYING;
        }
    }
}

// RDSound3D::UpdateVoice
int RDSound3D::UpdateVoice(Voice *voice, const VoiceParam *new_param)
{
    if (!voice->stopped) {
        if (IsVoiceActive(voice)) {
            DSBufferEx *attack = voice->buffers->GetAttackBuffer();
            DSBufferEx *loop = voice->buffers->GetLoopBuffer();
            VoiceParam param;
            SND_fn_vMemCopySnd(&voice->param, new_param, sizeof(voice->param));
            SND_fn_vMemCopySnd(&param, &voice->param, sizeof(param));
            AdjustParam(voice, &param);
            if (attack) {
                SetBufferParam(attack, &param, voice->sample->rate);
            }
            if (loop) {
                SetBufferParam(loop, &param, voice->sample->rate);
            }
        } else {
            return 0;
        }
    }
    return 1;
}

// RDSound3D::Update
void RDSound3D::Update()
{
    if (m_lpListener3D) {
        m_lpListener3D->CommitDeferredSettings();
    }
    UpdateReverb();
    for (Voice *voice = voices.first; voice; voice = voice->next) {
        if (voice->state == Voice::STATE_READY && !voice->paused) {
            voice->state = PlayBuffers(voice->buffers->GetAttackBuffer(), voice->buffers->GetLoopBuffer(), voice->priority,
                                       voice->sample->rate) ? Voice::STATE_PLAYING : Voice::STATE_CREATED;
        }
    }
    UpdateStreams(3);
    update_count++;
}

// CloseStream: marks the hardware stream for closing if it is in the list
int CloseStream(CHWStreamTool *stream)
{
    SoundList<CHWStreamTool *>::Node *position = RDSound3D::streams.GetFirst();

    while (position) {
        CHWStreamTool *found = RDSound3D::streams.GetNext(position);
        if (found == stream) {
            found->state = CHWStreamTool::STATE_ENDING;
            return 1;
        }
    }
    return 0;
}

// RDSound3D::RDSound3D
RDSound3D::RDSound3D()
{
    char text[256];
    unsigned long cache_size;

    source = 0;
    thread = 0;
    m_lpDSObject8 = 0;
    m_lpDSPrimBuff = 0;
    m_lpDSSecondBuff = 0;
    m_lpDSSecondBuff8 = 0;
    m_pDummyListenerSecondaryBuffer = 0;
    m_pDummy3DBuffer = 0;
    update_count = 0;
    output_mode = 1;
    cache_size = 0x200000;
    if (SND_fn_bGetOptions("Renderer DS3D Options", "DS3D_CACHE_SIZE", text, sizeof(text))) {
        cache_size = atol(text);
    } else {
        SND_fn_vMemsetSnd(text, 0, sizeof(text));
        _itoa(cache_size, text, 10);
        SND_fn_vSetOptions("Renderer DS3D Options", "DS3D_CACHE_SIZE", text);
    }
    cache = new BufferCache(cache_size);
    SND_fn_vMemsetSnd(&GListener, 0, sizeof(GListener));
    tool_read = 0;
    tool_write = 0;
    tool_filled = 0;
    window = 0;
    mutex = 0;
    tool_size = 0;
    m_lpListener3D = 0;
    listener_state = -1;
    min_distance = 1.0f;
    max_distance = DS3D_DEFAULTMAXDISTANCE;
    created = 0;
    reverb_timer = GReverbTimer = SND_TIMER_NONE;
    eax_supported = 0;
    eax_enabled = 0;
    m_lpEAXListener = 0;
    reverb_is_default = 1;
    reverb_transiting = 0;
    reverb_changed = 0;
    InitDisabledReverb();
    average_deviation = 0.0f;
    average_elapsed = 0.0f;
    lead = 0;
    elapsed = 0;
    elapsed_wrapped = 0;
    updates_since_lag = 0;
    last_play_position = 0;
    latency = 0;
    streams.Clear();
}

// RDSound3D::CreateVoice
Voice *RDSound3D::CreateVoice(Sample *sample, const VoiceParam *new_param, long priority)
{
    Voice *voice = (Voice *)SND_fn_pvMallocSnd(sizeof(Voice));

    if (voice == 0) {
        SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Out of Memory!");
    } else {
        voice->previous = 0;
        voice->list = 0;
        voice->next = 0;
        APPEND_TO_LIST(voices, voice);
        voice->state = Voice::STATE_CREATED;
        voice->paused = 0;
        voice->stopped = 0;
        voice->paused_time = 0;
        voice->stopped_position = 0;
        voice->priority = priority;
        voice->buffers = AcquireBuffers(sample, new_param);
        SND_fn_vMemsetSnd(voice->occlusion_state, 0, sizeof(voice->occlusion_state));
        if (voice->buffers) {
            DSBufferEx *attack = voice->buffers->GetAttackBuffer();
            DSBufferEx *loop = voice->buffers->GetLoopBuffer();
            VoiceParam param;
            SND_fn_vMemCopySnd(&voice->param, new_param, sizeof(voice->param));
            voice->sample = sample;
            voice->in_loop = attack == 0;
            SND_fn_vMemCopySnd(&param, &voice->param, sizeof(param));
            AdjustParam(voice, &param);
            if (PrepareVoice(attack, loop, &param, priority, voice->sample->rate)) {
                voice->state = Voice::STATE_READY;
                return voice;
            }
            ReturnBuffers(voice->buffers);
            voice->buffers = 0;
        }
    }
    FreeVoice(voice);
    return (Voice *)-1;
}

// RDSound3D::OpenDevice
int RDSound3D::OpenDevice(const MixFormat *output, HWND hwnd)
{
    if (CreateDevice(output, hwnd) == 0) {
        return 0;
    }
    for (;;) {
        switch (SND_fn_iSoundDriverBusy(46)) {
        case 2:
            if (CreateDevice(output, hwnd) == 0) {
                return 0;
            }
            break;
        case 3:
        case 4:
            return -1;
        default:
            SND_fn_vDisplayError(E_uwSndResourceMissing, "");
            break;
        }
    }
}

// RDSound3D::UpdateStreams
int RDSound3D::UpdateStreams(int state)
{
    SoundList<CHWStreamTool *>::Node *position = streams.GetFirst();

    while (position) {
        SoundList<CHWStreamTool *>::Node *node = position;
        CHWStreamToolPC *stream = (CHWStreamToolPC *)streams.GetNext(position);
        if (stream->state == state || stream->state == CHWStreamTool::STATE_ENDING) {
            if (!stream->Update()) {
                return 0;
            }
        } else if (stream->state == CHWStreamTool::STATE_CREATED) {
            streams.Remove(node);
            delete stream;
        }
    }
    return 1;
}

// RDSound3D::DeleteStreams
void RDSound3D::DeleteStreams()
{
    while (!streams.IsEmpty()) {
        delete (CHWStreamToolPC *)streams.RemoveFirst();
    }
}

// UpdateRenderer: the multimedia timer calls it, and it sets the timer for the next call
static void __stdcall UpdateRenderer(UINT timer, UINT message, DWORD user, DWORD unused1, DWORD unused2)
{
    RDSound3D *renderer = (RDSound3D *)user;

    if (renderer) {
        EnterCriticalSectionTool_();
        MouchardThreadTool(SOURCE_FILE, 234);
        if (GTimerRunning) {
            WaitForSingleObject(renderer->mutex, INFINITE);
            renderer->UpdateLoops();
            renderer->UpdateStreams(4);
            renderer->UpdateToolBuffer();
            ReleaseMutex(renderer->mutex);
            if (GTimerRunning) {
                RunMixerCallbacks();
            }
        }
        QuitCriticalSectionTool();
        if (GTimerRunning) {
            renderer->timer_event = timeSetEvent(10, 0, UpdateRenderer, (DWORD)renderer, 0);
        }
    }
}

// RendererThread: owns the timer and waits for the message that ends it
static DWORD __stdcall RendererThread(LPVOID parameter)
{
    RDSound3D *renderer = (RDSound3D *)parameter;
    MSG message;

    if (renderer) {
        PeekMessageA(&message, 0, 0, 0, 0);
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
        GTimerRunning = 1;
        renderer->timer_event = timeSetEvent(10, 0, UpdateRenderer, (DWORD)renderer, 0);
        if (renderer->timer_event) {
            while (GetMessageA(&message, 0, 0, 0)) {
                if (message.message == renderer->quit_message) {
                    break;
                }
            }
        }
        GTimerRunning = 0;
    }
    return 0;
}

// RDSound3D::~RDSound3D
RDSound3D::~RDSound3D()
{
    if (cache) {
        while (cache->GetUsage() > 0) {
            CachedBuffers *buffers = cache->PopLast();
            delete buffers;
        }
        delete cache;
    }
    DeleteStreams();
    Release();
    instance = 0;
}

// A voice as the library hands it out: it comes from the pool of its sample or directly from the renderer.
struct VoiceHandle {
    int pooled;
    union {
        Voice *voice;
        PooledVoice *pooled_voice;
    };
    Sample *sample;
};

// CreateVoiceHandle
VoiceHandle *CreateVoiceHandle(Sample *sample, const VoiceParam *param, long priority, long unknown)
{
    VoiceHandle *handle = (VoiceHandle *)SND_fn_pvMallocSnd(sizeof(VoiceHandle));

    if (handle == 0) {
        return (VoiceHandle *)-1;
    }
    handle->pooled = sample->voice_count != -1;
    handle->sample = sample;
    if (handle->pooled) {
        handle->pooled_voice = sample->voices->CreateVoice(sample, handle, param, priority, unknown);
    } else {
        handle->voice = RDSound3D::instance->CreateVoice(sample, param, priority);
    }
    if (handle->voice == (Voice *)-1) {
        SND_fn_vFreeSnd(handle);
        return (VoiceHandle *)-1;
    }
    return handle;
}

// UpdateVoiceHandle
int UpdateVoiceHandle(VoiceHandle *handle, const VoiceParam *param)
{
    int active;

    if (handle->pooled) {
        active = handle->sample->voices->UpdateVoice(handle->pooled_voice, param);
    } else {
        active = RDSound3D::instance->UpdateVoice(handle->voice, param);
    }
    if (!active) {
        SND_fn_vFreeSnd(handle);
    }
    return active;
}

// PauseVoiceHandle
void PauseVoiceHandle(VoiceHandle *handle)
{
    if (handle->pooled) {
        handle->sample->voices->PauseVoice(handle->pooled_voice);
    } else {
        RDSound3D::instance->PauseVoice(handle->voice);
    }
}

// ResumeVoiceHandle
void ResumeVoiceHandle(VoiceHandle *handle)
{
    if (handle->pooled) {
        handle->sample->voices->ResumeVoice(handle->pooled_voice);
    } else {
        RDSound3D::instance->ResumeVoice(handle->voice);
    }
}

// CreatePoolVoice: the voice pools call this and the next functions
Voice *CreatePoolVoice(void *owner, Sample **sample, const VoiceParam *param, long priority, long unknown)
{
    return RDSound3D::instance->CreateVoice(*sample, param, priority);
}

// UpdatePoolVoice
int UpdatePoolVoice(Voice *voice, void *owner, const VoiceParam *param)
{
    return RDSound3D::instance->UpdateVoice(voice, param);
}

// PausePoolVoice
void PausePoolVoice(Voice *voice, void *owner)
{
    RDSound3D::instance->PauseVoice(voice);
}

// ResumePoolVoice
void ResumePoolVoice(Voice *voice, void *owner)
{
    RDSound3D::instance->ResumeVoice(voice);
}

// RDSound3D::Start
int RDSound3D::Start(const MixFormat *output, HWND hwnd)
{
    block_align = (unsigned long)(format.channels * format.bits) / 8;
    write_position = 0;
    tool_read = 0;
    tool_write = 0;
    tool_filled = 0;
    window = hwnd;
    quit_message = RegisterWindowMessageA("Exit_Thread");
    mutex = CreateMutexA(0, 0, 0);
    if (mutex == 0) {
        return -1;
    }
    if (OpenDevice(output, hwnd) == -1) {
        CloseHandle(mutex);
        return -1;
    }
    tool_buffer = (unsigned char *)SND_fn_pvMallocSnd(m_lDSSecondBufferDesc.dwBufferBytes);
    thread = CreateThread(0, 128000, RendererThread, this, 0, &thread_id);
    if (thread == 0) {
        Release();
        CloseHandle(mutex);
        if (tool_buffer) {
            SND_fn_vFreeSnd(tool_buffer);
        }
        tool_buffer = 0;
        return -1;
    }
    reverb_timer = SND_fn_lCreateTimer();
    GReverbTimer = SND_fn_lCreateTimer();
    return 0;
}

// CloseRenderer
void CloseRenderer(RDSound3D **holder)
{
    RDSound3D *renderer = *holder;

    if (GTimerRunning == 1) {
        GTimerRunning = 0;
        PostThreadMessageA(renderer->thread_id, renderer->quit_message, 0, 0);
        WaitForSingleObject(renderer->thread, INFINITE);
        CloseHandle(renderer->thread);
        renderer->thread = 0;
    }
    if (renderer) {
        if (renderer->tool_buffer) {
            SND_fn_vFreeSnd(renderer->tool_buffer);
        }
        CloseHandle(renderer->mutex);
        delete renderer;
        *holder = 0;
    }
}

// What the program gives the renderer to start with.
struct RendererSettings {
    long unk_0;
    HWND window;
};

// OpenRenderer
int OpenRenderer(RDSound3D **holder, const MixFormat *format, const RendererSettings *settings)
{
    RDSound3D::software_only = 0;
    RDSound3D *renderer = new RDSound3D;
    if (renderer == 0) {
        return -1;
    }
    if (!renderer->SetFormat(format)) {
        delete renderer;
        return -1;
    }
    if (renderer->Start(format, settings->window) != 0) {
        delete renderer;
        return -1;
    }
    *holder = renderer;
    RDSound3D::instance = renderer;
    return 0;
}
