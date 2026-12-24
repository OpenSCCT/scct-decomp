// ds_buffer_ex.cpp -- a DirectSound buffer with its 3D and EAX interfaces

#include "ds_buffer_ex.h"
#include "direct_sound_error.h"
#include "sound_library.h"
#include <math.h>

// A timer number that stands for none.
#define NO_TIMER -2

#define INVALID_WRITE ((AsyncBufferWrite *)-1)

float GetObstructionLFRatio();
OcclusionValues *GetOcclusionMaterial(long id);

template <class T> void Clamp(T *value, T low, T high)
{
    if (*value < low) {
        *value = low;
    } else if (*value > high) {
        *value = high;
    }
}

// DSBufferEx::BeginWrite
AsyncBufferWrite *DSBufferEx::BeginWrite(const unsigned char *data, unsigned long size)
{
    AsyncBufferWrite *write = new AsyncBufferWrite(m_lpDSBuffer8, data, size);

    if (write == 0) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", 3);
        return INVALID_WRITE;
    }
    return write;
}

// DSBufferEx::SetBuffer
int DSBufferEx::SetBuffer(IDirectSoundBuffer *pDSBuffer, int is3d, int useEAX)
{
    if (!CHECK_DS(pDSBuffer->QueryInterface(IID_IDirectSoundBuffer8, (LPVOID*)&m_lpDSBuffer8))) {
        goto failed;
    }
    if (is3d) {
        if (!CHECK_DS(pDSBuffer->QueryInterface(IID_IDirectSound3DBuffer8, (LPVOID*)&m_lpDSBuffer3D8))) {
            goto failed;
        }
        if (!CHECK_DS(m_lpDSBuffer3D8->SetMode(DS3DMODE_NORMAL, DS3D_DEFERRED))) {
            goto failed;
        }
        if (useEAX) {
            if (!CHECK_DS(m_lpDSBuffer8->QueryInterface( IID_IKsPropertySet,(void **)&m_lpEAXBuffer))) {
                goto failed;
            }
        }
    }
    has_3d = is3d;
    is_3d = is3d;
    return 1;

failed:
    SAFE_RELEASE(m_lpDSBuffer8);
    SAFE_RELEASE(m_lpDSBuffer3D8);
    SAFE_RELEASE(m_lpEAXBuffer);
    return 0;
}

// DSBufferEx::SetRoom
int DSBufferEx::SetRoom()
{
    if (m_lpEAXBuffer) {
        long lRoom = has_room_effect ? 0 : -10000;
        if (!CHECK_DS(m_lpEAXBuffer->Set(DSPROPSETID_EAX_BufferProperties, DSPROPERTY_EAXBUFFER_ROOM|DSPROPERTY_EAXBUFFER_IMMEDIATE, NULL,0,&lRoom,sizeof(long)))) {
            return 0;
        }
    }
    return 1;
}

// DSBufferEx::ApplyOcclusion
int DSBufferEx::ApplyOcclusion(int always)
{
    if (m_lpEAXBuffer && (always || occlusion_changed || obstruction_changed)) {
        EAXOBSTRUCTIONPROPERTIES ObstructionPropreties;
        EAXOCCLUSIONPROPERTIES OcclusionPropreties;

        ObstructionPropreties.lObstruction = (long)(obstruction * -6500.0f);
        ObstructionPropreties.flObstructionLFRatio = GetObstructionLFRatio();
        if (!CHECK_DS(m_lpEAXBuffer->Set(DSPROPSETID_EAX_BufferProperties, DSPROPERTY_EAXBUFFER_OBSTRUCTIONPARAMETERS|DSPROPERTY_EAXBUFFER_IMMEDIATE, NULL,0,&ObstructionPropreties,sizeof(EAXOBSTRUCTIONPROPERTIES)))) {
            return 0;
        }
        OcclusionPropreties.lOcclusion = occlusion.occlusion;
        OcclusionPropreties.flOcclusionLFRatio = occlusion.lf_ratio;
        OcclusionPropreties.flOcclusionRoomRatio = occlusion.room_ratio;
        OcclusionPropreties.flOcclusionDirectRatio = occlusion.direct_ratio;
        if (!CHECK_DS(m_lpEAXBuffer->Set(DSPROPSETID_EAX_BufferProperties, DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS|DSPROPERTY_EAXBUFFER_IMMEDIATE, NULL,0,&OcclusionPropreties,sizeof(EAXOCCLUSIONPROPERTIES)))) {
            return 0;
        }
        occlusion_changed = 0;
        obstruction_changed = 0;
    }
    return 1;
}

// DSBufferEx::ContinueWrite
AsyncBufferWrite::Result DSBufferEx::ContinueWrite(AsyncBufferWrite *write)
{
    if (write == 0 || write == INVALID_WRITE) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid async DirectSound buffer write data handle.");
        return AsyncBufferWrite::RESULT_NONE;
    }
    write->Step();
    AsyncBufferWrite::Result result = write->GetResult();
    if (result != AsyncBufferWrite::RESULT_PENDING) {
        delete write;
    }
    return result;
}

// DSBufferEx::SetOcclusion
void DSBufferEx::SetOcclusion(const OcclusionParam *param)
{
    float new_thickness = 0.0f;
    unsigned long new_count = 0;
    OcclusionValues total;
    OcclusionValues paths[2];

    if (param) {
        SND_fn_vMemsetSnd(&total, 0, sizeof(total));
        for (unsigned long i = 0; i < param->path_count; i++) {
            SND_fn_vMemsetSnd(&paths[i], 0, sizeof(paths[i]));
            new_count += param->paths[i].material_count;
            for (unsigned long j = 0; j < param->paths[i].material_count; j++) {
                if (param->paths[i].materials[j].id) {
                    OcclusionValues *material = GetOcclusionMaterial(param->paths[i].materials[j].id);
                    if (material == 0) {
                        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid occlusion material Id.");
                        return;
                    }
                    new_thickness += param->paths[i].materials[j].thickness;
                    paths[i].occlusion += (long)(material->occlusion * param->paths[i].materials[j].thickness);
                    paths[i].lf_ratio += material->lf_ratio * param->paths[i].materials[j].thickness;
                    paths[i].room_ratio += material->room_ratio * param->paths[i].materials[j].thickness;
                    paths[i].direct_ratio += material->direct_ratio * param->paths[i].materials[j].thickness;
                }
            }
            Clamp(&paths[i].occlusion, -10000L, 0L);
            Clamp(&paths[i].lf_ratio, 0.0f, 1.0f);
            Clamp(&paths[i].room_ratio, 0.0f, 10.0f);
            Clamp(&paths[i].direct_ratio, 0.0f, 10.0f);
            paths[i].occlusion = (long)(paths[i].occlusion * param->paths[i].weight);
            paths[i].lf_ratio *= param->paths[i].weight;
            paths[i].room_ratio *= param->paths[i].weight;
            paths[i].direct_ratio *= param->paths[i].weight;
            total.occlusion += paths[i].occlusion;
            total.lf_ratio += paths[i].lf_ratio;
            total.room_ratio += paths[i].room_ratio;
            total.direct_ratio += paths[i].direct_ratio;
        }
        Clamp(&total.occlusion, -10000L, 0L);
        Clamp(&total.lf_ratio, 0.0f, 1.0f);
        Clamp(&total.room_ratio, 0.0f, 10.0f);
        Clamp(&total.direct_ratio, 0.0f, 10.0f);

        if (occlusion.occlusion != total.occlusion || occlusion.lf_ratio != total.lf_ratio
            || occlusion.room_ratio != total.room_ratio || occlusion.direct_ratio != total.direct_ratio) {
            occlusion_changed = 1;
        } else {
            occlusion_changed = 0;
        }
        if (obstruction != param->obstruction) {
            obstruction = param->obstruction;
            obstruction_changed = 1;
        } else {
            obstruction_changed = 0;
        }

        float change = fabsf(new_thickness - thickness);
        if (new_count != 0) {
            change /= new_count;
        }
        if (material_count != new_count || change > 0.3f) {
            if (timer == NO_TIMER) {
                timer = SND_fn_lCreateTimer();
            } else {
                SND_fn_vResetTimer(timer);
            }
            previous_occlusion = occlusion;
        }
        if (timer != NO_TIMER) {
            float part = SND_fn_rGetCurrentTime(timer) * (1.0f / 65536.0f) * 4.0f;
            if (part > 1.0f) {
                SND_fn_vDestroyTimer(timer);
                timer = NO_TIMER;
                part = 1.0f;
            }
            occlusion.occlusion = (long)(previous_occlusion.occlusion * (1.0f - part) + total.occlusion * part);
            occlusion.lf_ratio = previous_occlusion.lf_ratio * (1.0f - part) + total.lf_ratio * part;
            occlusion.room_ratio = previous_occlusion.room_ratio * (1.0f - part) + total.room_ratio * part;
            occlusion.direct_ratio = previous_occlusion.direct_ratio * (1.0f - part) + total.direct_ratio * part;
            occlusion_changed = 1;
        } else if (occlusion_changed) {
            occlusion.occlusion = total.occlusion;
            occlusion.lf_ratio = total.lf_ratio;
            occlusion.room_ratio = total.room_ratio;
            occlusion.direct_ratio = total.direct_ratio;
        }
        material_count = new_count;
        thickness = new_thickness;
    }
}

// DSBufferEx::Write
int DSBufferEx::Write(const unsigned char *data, unsigned long size)
{
    AsyncBufferWrite *write = BeginWrite(data, size);

    if (write != INVALID_WRITE) {
        AsyncBufferWrite::Result result;
        do {
            result = ContinueWrite(write);
        } while (result == AsyncBufferWrite::RESULT_PENDING);
        if (result == AsyncBufferWrite::RESULT_DONE) {
            return 1;
        }
    }
    return 0;
}
