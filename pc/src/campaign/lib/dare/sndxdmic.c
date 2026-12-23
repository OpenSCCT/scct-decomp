/* sndxdmic.c -- functions at file offsets 0x75c420 to 0x75cb40. */

#include "sndmath.h"
#include "sndxdmic.h"
#include "sndvolume.h"
#include "../../../sound_memory.h"
#include "sndmanager.h"

/* The direction of a position around the first microphone (sndxdmic.c) */

/* The angle of the point (x, y) in turns, from 0 to 1. */
static __forceinline float angle_from_projection(float x, float y)
{
    float angle;
    if (x == 0) {
        if (y == 0) return 0;
        if (y > 0) return 0.25f;
        return 0.75f;
    }
    if (y == 0) {
        if (x > 0) return 0;
        return 0.5f;
    }
    angle = SND_fn_fFastAtan(y / x);
    if (angle < 0) {
        if (y > 0) angle += 0.5f;
        else angle += 1.0f;
    } else if (angle > 0) {
        if (y < 0) angle += 0.5f;
    } else if (y > 0)
        angle += 0.5f;
    return angle;
}

/* fn_fGetObjectAngleWithMicroNor: the angle in turns between the first microphone's normal
   and the direction of pos, measured towards the microphone's tangent */
float __fastcall fn_fGetObjectAngleWithMicroNor(const SndVector *pos)
{
    tdstMicroDescription *pstMicro = gs_stMicrosSxd.pList.hFirstElementDyn;
    SndVector vect;
    float dx, dy, dz, x, y;
    if (!pstMicro)
        return 0.0f;
    vect.x = pos->x - pstMicro->pos.x;
    vect.y = pos->y - pstMicro->pos.y;
    vect.z = pos->z - pstMicro->pos.z;
    dz = vect.z / 65536.0f;
    dy = vect.y / 65536.0f;
    dx = vect.x / 65536.0f;
    x = dx * (pstMicro->dir_nor.x / 65536.0f)
        + (dy * (pstMicro->dir_nor.y / 65536.0f) + dz * (pstMicro->dir_nor.z / 65536.0f));
    y = dx * (pstMicro->dir_tan.x / 65536.0f)
        + (dy * (pstMicro->dir_tan.y / 65536.0f) + dz * (pstMicro->dir_tan.z / 65536.0f));
    return angle_from_projection(x, y);
}

/* A positioned sound's parameters as one microphone hears it (sndxdmic.c) */

/* The parameters of a sound as pstMicro hears it. */
static __forceinline void convert_for_micro(const SoundParam *par3D, PrivateSoundParam *par,
                                            tdstMicroDescription *pstMicro)
{
    int i, angle;
    unsigned char ucPan, ucDolby;
    SndReal rVol_dB, rDoppler;

    ucPan = 64;
    ucDolby = 0;
    rVol_dB = 0;
    rDoppler = 65536;
    angle = 0;

    if (!pstMicro->bJustCreated) {
        for (i = 0; i < par3D->iNbLinks; ++i)
            if (par3D->astMicro[i].lId == (long)pstMicro)
                break;
        if (i < par3D->iNbLinks && par3D->astMicro[i].bLinked) {
            SndVector vect;
            SndReal rDist;
            vect.x = par3D->Pos.x - pstMicro->pos.x;
            vect.y = par3D->Pos.y - pstMicro->pos.y;
            vect.z = par3D->Pos.z - pstMicro->pos.z;
            rDist = SND_fn_rPseudoNormeVectorSnd(&vect);
            if (par3D->iFlags & 4)
                rVol_dB = SND_fn_rDistanceToVolumeEx(rDist, &par3D->xExtra.stRollOff);
            else
                rVol_dB = SND_fn_rDistanceToVolume(rDist);
            switch (par->format) {
            case 0:
                ucPan = SND_fn_ucPositionToPan(&par3D->Pos, &pstMicro->pos, &pstMicro->dir_nor,
                                               &pstMicro->dir_tan);
                break;
            case 1:
                ucPan = SND_fn_ucPositionToPan(&par3D->Pos, &pstMicro->pos, &pstMicro->dir_nor,
                                               &pstMicro->dir_tan);
                ucDolby = SND_fn_ucPositionToDolby(&par3D->Pos, &pstMicro->pos, &pstMicro->dir_nor);
                break;
            case 2:
                angle = (int)(360.0f * fn_fGetObjectAngleWithMicroNor(&par3D->Pos));
                break;
            }
            if (!(par3D->iFlags & 2))
                rDoppler = SND_fn_rDopplerPitch(&par3D->Pos, &par3D->Vit, &pstMicro->pos, &pstMicro->vit);
        }
    }
    par->pitch = SND_fn_rMulRealRealSnd(rDoppler, par3D->Freq);
    par->volume = par3D->rVol_dB + rVol_dB;
    if (par->volume < SND_VOLUME_MIN_DB)
        par->volume = SND_VOLUME_MIN_DB;
    switch (par->format) {
    case 0:
        par->position.channels.pan = ucPan;
        break;
    case 1:
        par->position.channels.pan = ucPan;
        par->position.channels.dolby = ucDolby;
        break;
    case 2:
        par->position.angle = angle;
        break;
    }
}

/* Snd_ParConv_ConvertWithOneMicro: converts for the first microphone of the list */
void __cdecl Snd_ParConv_ConvertWithOneMicro(const SoundParam *par3D, PrivateSoundParam *par)
{
    convert_for_micro(par3D, par, gs_stMicrosSxd.pList.hFirstElementDyn);
}

/* The loudest a sound is heard by any microphone (sndxdmic.c) */

/* SND_fn_rGetNormeSxd */
SndReal __stdcall SND_fn_rGetNormeSxd(const SoundParam *par3D)
{
    SndReal rRetVol_dB = SND_VOLUME_MIN_DB;
    tdstMicroDescription *pstMicro;
    SndVector vect;

    if (par3D->iFlags & 1)
        return 0;
    if (g_iNbMicrosSxd) {
        for (pstMicro = gs_stMicrosSxd.pList.hFirstElementDyn; pstMicro; pstMicro = pstMicro->hNextBrotherDyn) {
            SndReal rVol_dB = SND_VOLUME_MIN_DB;
            if (!pstMicro->bJustCreated) {
                int j;
                for (j = 0; j < par3D->iNbLinks; ++j)
                    if (par3D->astMicro[j].lId == (long)pstMicro)
                        break;
                if (j < par3D->iNbLinks && par3D->astMicro[j].bLinked) {
                    SndReal rDist;
                    vect.x = par3D->Pos.x - pstMicro->pos.x;
                    vect.y = par3D->Pos.y - pstMicro->pos.y;
                    vect.z = par3D->Pos.z - pstMicro->pos.z;
                    rDist = SND_fn_rPseudoNormeVectorSnd(&vect);
                    if (par3D->iFlags & 4)
                        rVol_dB = SND_fn_rDistanceToVolumeEx(rDist, &par3D->xExtra.stRollOff);
                    else
                        rVol_dB = SND_fn_rDistanceToVolume(rDist);
                }
            }
            if (rRetVol_dB < rVol_dB)
                rRetVol_dB = rVol_dB;
        }
    }
    return rRetVol_dB;
}

/* The list of microphones (sndxdmic.c) */

/* reset_sound_receivers: empties the microphone list.
   guess: SND_fn_eInitSxdMic of the sibling builds, which takes the library's init structure */
int __cdecl reset_sound_receivers(const void *unused)
{
    g_iNbMicrosSxd = 0;
    gs_stMicrosSxd.pList.hFirstElementDyn = 0;
    gs_stMicrosSxd.pList.hLastElementDyn = 0;
    gs_stMicrosSxd.pList.lNumberOfElementsDyn = 0;
    return 1;
}

/* Copies the four vectors of a microphone's parameters into its description. */
static __forceinline void copy_micro_param(tdstMicroDescription *pstMicro, const MicroParam *par)
{
    SND_fn_vMemCopySnd(&pstMicro->pos, &par->pos, sizeof(SndVector));
    SND_fn_vMemCopySnd(&pstMicro->vit, &par->vit, sizeof(SndVector));
    SND_fn_vMemCopySnd(&pstMicro->dir_nor, &par->dirnor, sizeof(SndVector));
    SND_fn_vMemCopySnd(&pstMicro->dir_tan, &par->dirtan, sizeof(SndVector));
}

/* create_sound_receiver: adds a microphone at the end of the list and returns its description.
   guess: SND_fn_lCreateMicroSxdMic of the sibling builds */
tdstMicroDescription *__cdecl create_sound_receiver(const MicroParam *par)
{
    tdstMicroDescription *pstMicro = SND_fn_pvMallocSnd(sizeof(tdstMicroDescription));
    pstMicro->hPrevBrotherDyn = 0;
    pstMicro->hFatherDyn = 0;
    pstMicro->hNextBrotherDyn = 0;
    pstMicro->hPrevBrotherDyn = gs_stMicrosSxd.pList.hLastElementDyn;
    pstMicro->hFatherDyn = &gs_stMicrosSxd.pList;
    if (!gs_stMicrosSxd.pList.hFirstElementDyn)
        gs_stMicrosSxd.pList.hFirstElementDyn = pstMicro;
    else
        gs_stMicrosSxd.pList.hLastElementDyn->hNextBrotherDyn = pstMicro;
    gs_stMicrosSxd.pList.hLastElementDyn = pstMicro;
    ++gs_stMicrosSxd.pList.lNumberOfElementsDyn;
    if (!par) {
        ++g_iNbMicrosSxd;
        pstMicro->bJustCreated = 1;
    } else {
        copy_micro_param(pstMicro, par);
        ++g_iNbMicrosSxd;
    }
    return pstMicro;
}

/* update_sound_receiver: sets the parameters of a microphone that is in the list.
   guess: SND_fn_vSetMicroParamSxdMic of the sibling builds */
void __cdecl update_sound_receiver(tdstMicroDescription *sxdId, const MicroParam *par)
{
    tdstMicroDescription *pstMicro;
    for (pstMicro = gs_stMicrosSxd.pList.hFirstElementDyn; pstMicro; pstMicro = pstMicro->hNextBrotherDyn)
        if (pstMicro == sxdId)
            break;
    if (pstMicro) {
        pstMicro->bJustCreated = 0;
        copy_micro_param(pstMicro, par);
    }
}

/* destroy_sound_receiver: takes a microphone out of its list and frees it.
   guess: SND_fn_vDestroyMicroSxdMic of the sibling builds */
void __cdecl destroy_sound_receiver(tdstMicroDescription *pstMicro)
{
    if (!pstMicro)
        return;
    if (pstMicro->hNextBrotherDyn)
        pstMicro->hNextBrotherDyn->hPrevBrotherDyn = pstMicro->hPrevBrotherDyn;
    if (pstMicro->hPrevBrotherDyn)
        pstMicro->hPrevBrotherDyn->hNextBrotherDyn = pstMicro->hNextBrotherDyn;
    if (pstMicro->hFatherDyn) {
        --pstMicro->hFatherDyn->lNumberOfElementsDyn;
        if (pstMicro->hFatherDyn->hFirstElementDyn == pstMicro)
            pstMicro->hFatherDyn->hFirstElementDyn = pstMicro->hNextBrotherDyn;
        if (pstMicro->hFatherDyn->hLastElementDyn == pstMicro)
            pstMicro->hFatherDyn->hLastElementDyn = pstMicro->hPrevBrotherDyn;
    }
    pstMicro->hNextBrotherDyn = 0;
    pstMicro->hPrevBrotherDyn = 0;
    pstMicro->hFatherDyn = 0;
    SND_fn_vFreeSnd(pstMicro);
    --g_iNbMicrosSxd;
}

/* A sound's parameters converted for a renderer (sndxdmic.c) */

/* Snd_ParConv_ConvertWithNoPosition: the volume and pan as the game gave them */
static __forceinline void Snd_ParConv_ConvertWithNoPosition(const SoundParam *par3D,
                                                            PrivateSoundParam *par)
{
    par->volume = par3D->rVol_dB;
    par->pitch = par3D->Freq;
    switch (par->format) {
    case 0:
        par->position.channels.pan = par3D->ucPan;
        break;
    case 1:
        par->position.channels.pan = par3D->ucPan;
        par->position.channels.dolby = 0;
        break;
    case 2:
        par->position.angle = 0;
        break;
    }
}

/* SND_fn_vSndParToPrivSndPar */
__declspec(noinline) void __stdcall SND_fn_vSndParToPrivSndPar(const SoundParam *par3D,
                                                               PrivateSoundParam *par,
                                                               tdePositionFormat format)
{
    par->format = format;
    if (par3D->iFlags & 1)
        Snd_ParConv_ConvertWithNoPosition(par3D, par);
    else if (!g_iNbMicrosSxd)
        Snd_ParConv_ConvertWithNoMicro(par3D, par);
    else
        Snd_ParConv_ConvertWithOneMicro(par3D, par);
}

/* SND_fn_vBestConvertionForSndParToPrivSndPar: a resource with several channels keeps a plain
   pan, centred unless the resource may be panned */
void __stdcall SND_fn_vBestConvertionForSndParToPrivSndPar(const SoundParam *par3D,
                                                           PrivateSoundParam *par,
                                                           tdePositionFormat format,
                                                           const tdstBlockResourceMem *res)
{
    tdePositionFormat chosen = format;
    if (res && res->eType == TYPE_SAMPLE && SND_fn_ulGetResourceNbChannel(res) > 1)
        chosen = 0;
    if (format == 2 && (par3D->iFlags & 1))
        chosen = 0;
    SND_fn_vSndParToPrivSndPar(par3D, par, chosen);
    if (res && SND_fn_ulGetResourceNbChannel(res) > 1 && !res->uRes.stSample.bBalance)
        par->position.channels.pan = 64;
}
