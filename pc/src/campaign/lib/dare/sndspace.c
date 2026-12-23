/* sndspace.c -- functions at file offsets 0x74b350 to 0x756760. */

#include "sndspace.h"
#include "snderr.h"
#include "sndvolume.h"
#include "../../../sound_memory.h"

/* Dolby Surround matrix coefficients by angle (sndspace.c) */

/* SND_fn_fGetDolbyLtCoef: the left-total coefficient at an angle below 720 degrees */
float __stdcall SND_fn_fGetDolbyLtCoef(long lAngle)
{
    if (lAngle < 360)
        return g_fDolbyLtCoef[lAngle];
    return -g_fDolbyLtCoef[lAngle - 360];
}

/* SND_fn_fGetDolbyRtCoef: the right-total coefficient at an angle below 720 degrees */
float __stdcall SND_fn_fGetDolbyRtCoef(long lAngle)
{
    if (lAngle < 360)
        return g_fDolbyRtCoef[lAngle];
    return -g_fDolbyRtCoef[lAngle - 360];
}

/* Distance to volume with the default roll-off (sndspace.c) */

/* SND_fn_rDistanceToVolume */
SndReal __stdcall SND_fn_rDistanceToVolume(SndReal _rDist)
{
    RollOffParam rolloff;
    rolloff.rDistSatur = gs_rDefaultDistSatur;
    rolloff.rDistBackGround = gs_rDefaultDistBackGround;
    rolloff.rDistTransitLinear = gs_rDefaultDistTransitLinear;
    rolloff.rDistInaudible = gs_rDefaultDistInaudible;
    return SND_fn_rDistanceToVolumeEx(_rDist, &rolloff);
}

/* The attenuation curve over distance (sndspace.c) */

/* fn_rDist2Vol: the volume in decibels at rDist, for a sound at full volume up to rDistSatur */
SndReal __cdecl fn_rDist2Vol(SndReal rDist, SndReal rDistSatur)
{
    SndReal rDistRatio;
    int i, j;
    if (rDistSatur <= 0) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidStaticParamForResource, "\nDistSatur must be greater than 0.\n)", 3);
        return SND_VOLUME_MIN_DB;
    }
    rDistRatio = SND_fn_rDivRealRealSnd(rDist, rDistSatur);
    if (rDistRatio <= g_rLimitTab[3]) {
        i = 0;
        while (rDistRatio > g_rLimitTab[i])
            ++i;
        j = (SND_fn_rMulRealRealSnd(g_rCoefA[i], rDistRatio) + g_rCoefB[i]) >> 16;
        return LocalisedVolume_table[i][j];
    }
    j = (SND_fn_rMulRealRealSnd(g_rCoefA[3], rDistRatio) + g_rCoefB[3]) >> 16;
    if (j <= 127)
        return LocalisedVolume_table[3][j];
    return SND_fn_rMulRealRealSnd(g_rCoefLinA, rDistRatio) + g_rCoefLinB;
}

/* Distance to volume with a caller's roll-off (sndspace.c) */

/* The volume in decibels at rDist under a roll-off whose defaults are already filled in. */
static __forceinline SndReal evaluate_rolloff(SndReal rDist, RollOffParam *pstRollOff)
{
    if (pstRollOff->rDistBackGround != ROLLOFF_NONE && rDist > pstRollOff->rDistBackGround)
        rDist = pstRollOff->rDistBackGround;
    if (rDist < pstRollOff->rDistSatur)
        return 0;
    if (pstRollOff->rDistTransitLinear != ROLLOFF_NONE && pstRollOff->rDistInaudible != ROLLOFF_NONE
        && rDist >= pstRollOff->rDistTransitLinear) {
        SndReal rStartVol, rPos;
        if (rDist < pstRollOff->rDistInaudible) {
            rStartVol = fn_rDist2Vol(pstRollOff->rDistTransitLinear, pstRollOff->rDistSatur);
            rStartVol = SND_fn_lConvertDb2LinearVolume(rStartVol, 8);
            rStartVol = SND_fn_rDivRealRealSnd(rStartVol, 128);
            rPos = SND_fn_rDivRealRealSnd(rDist - pstRollOff->rDistTransitLinear,
                                          pstRollOff->rDistInaudible - pstRollOff->rDistTransitLinear);
            rPos = 65536 - rPos;
            rPos = SND_fn_rMulRealRealSnd(rPos, rStartVol);
            return fn_rGetVolFadeAttenuation(rPos, SND_E_FADE_LINEAR);
        }
        return SND_VOLUME_MIN_DB;
    }
    return fn_rDist2Vol(rDist, pstRollOff->rDistSatur);
}

/* SND_fn_rDistanceToVolumeEx */
SndReal __stdcall SND_fn_rDistanceToVolumeEx(SndReal _rDist, const RollOffParam *_pstRollOff)
{
    RollOffParam stRollOff;
    if (!_pstRollOff) {
        RollOffParam rolloff;
        rolloff.rDistSatur = gs_rDefaultDistSatur;
        rolloff.rDistBackGround = gs_rDefaultDistBackGround;
        rolloff.rDistTransitLinear = gs_rDefaultDistTransitLinear;
        rolloff.rDistInaudible = gs_rDefaultDistInaudible;
        return SND_fn_rDistanceToVolumeEx(_rDist, &rolloff);
    }
    SND_fn_vMemCopySnd(&stRollOff, _pstRollOff, sizeof(stRollOff));
    if (stRollOff.rDistSatur == ROLLOFF_DEFAULT)
        stRollOff.rDistSatur = gs_rDefaultDistSatur;
    if (stRollOff.rDistBackGround == ROLLOFF_DEFAULT)
        stRollOff.rDistBackGround = gs_rDefaultDistBackGround;
    if (stRollOff.rDistTransitLinear == ROLLOFF_DEFAULT)
        stRollOff.rDistTransitLinear = gs_rDefaultDistTransitLinear;
    if (stRollOff.rDistInaudible == ROLLOFF_DEFAULT)
        stRollOff.rDistInaudible = gs_rDefaultDistInaudible;
    return evaluate_rolloff(_rDist, &stRollOff);
}

/* The Doppler pitch ratio between a source and a microphone (sndspace.c) */

/* SND_fn_rDopplerPitch: Ps and Vs are the source's position and speed, Pm and Vm the microphone's */
SndReal __stdcall SND_fn_rDopplerPitch(const SndVector *Ps, const SndVector *Vs, const SndVector *Pm,
                                       const SndVector *Vm)
{
    SndVector MS;
    SndReal rDistanceMS, rC, rVs_Projected, rVm_Projected;
    if (!gs_lSoundSpeed)
        return 65536;
    MS.x = (Ps->x - Pm->x) >> 8;
    MS.y = (Ps->y - Pm->y) >> 8;
    MS.z = (Ps->z - Pm->z) >> 8;
    rDistanceMS = SND_fn_rPseudoNormeVectorSnd(&MS);
    if (!rDistanceMS)
        return 65536;
    if (rDistanceMS > 64 * 65536)
        return 65536;
    rC = gs_lSoundSpeed * rDistanceMS;
    rVs_Projected = SND_fn_rScalaireVectorSnd(Vs, &MS);
    rVm_Projected = SND_fn_rScalaireVectorSnd(Vm, &MS);
    if (rVs_Projected >= rC || rVm_Projected >= rC)
        return 65536;
    return SND_fn_rDivRealRealSnd(rC - rVs_Projected, rC - rVm_Projected);
}

/* The Doppler factor (sndspace.c) */

/* SND_fn_vSetDopplerFactor: sets the speed of sound to 300 divided by the factor */
void __stdcall SND_fn_vSetDopplerFactor(SndReal rFactor)
{
    if (rFactor)
        gs_lSoundSpeed = SND_fn_rDivRealRealSnd(300 * 65536, rFactor) >> 16;
    else
        gs_lSoundSpeed = 0;
}

/* SND_fn_rGetDopplerFactor */
SndReal __stdcall SND_fn_rGetDopplerFactor(void)
{
    if (gs_lSoundSpeed)
        return SND_fn_rDivRealRealSnd(300 * 65536, (unsigned long)gs_lSoundSpeed << 16);
    return 0;
}

/* Panning from positions (sndspace.c) and the approximate vector length (sndvect.c) */

/* The pan of a source for a microphone, along one of the microphone's axes: 64 is the centre
   and 0 and 128 are the ends. */
static __forceinline unsigned char position_pan(const SndVector *src, const SndVector *mic,
                                                const SndVector *axis, int reverse)
{
    SndVector diro;
    SndReal n, s;
    int divisor, pp;

    diro.x = src->x - mic->x;
    diro.y = src->y - mic->y;
    diro.z = src->z - mic->z;
    n = SND_fn_rPseudoNormeVectorSnd(&diro);
    s = SND_fn_rPseudoScalaireNormeVectorSnd(&diro, axis);
    divisor = (2 * n) / 256;

    if (!divisor) {
        pp = 64;
    } else if (s <= -n) {
        pp = reverse ? 128 : 0;
    } else if (s >= n) {
        pp = reverse ? 0 : 128;
    } else {
        int displacement = ((s / 256) * 128) / divisor;
        pp = reverse ? 64 - displacement : 64 + displacement;
        if (pp < 0)
            pp = 0;
        if (pp > 128)
            pp = 128;
    }
    return (unsigned char)pp;
}

/* SND_fn_ucPositionToPan: the left-right pan, along the microphone's tangent */
unsigned char __stdcall SND_fn_ucPositionToPan(const SndVector *src, const SndVector *mic,
                                               const SndVector *mic_nor, const SndVector *mic_tan)
{
    return position_pan(src, mic, mic_tan, 0);
}

/* SND_fn_ucPositionToDolby: the front-back pan, along the microphone's normal */
unsigned char __stdcall SND_fn_ucPositionToDolby(const SndVector *src, const SndVector *mic,
                                                 const SndVector *mic_nor)
{
    return position_pan(src, mic, mic_nor, 1);
}

/* calcul_pseudo_d: the length of a two-axis vector, taken as the larger magnitude plus half
   the smaller */
static __inline SndReal calcul_pseudo_d(SndReal a, SndReal b)
{
    a = SND_fn_rAbsRealSnd(a);
    b = SND_fn_rAbsRealSnd(b);
    if (a < b)
        return b + (a >> 1);
    return a + (b >> 1);
}

/* SND_fn_rPseudoNormeVectorSnd */
__declspec(noinline) SndReal __stdcall SND_fn_rPseudoNormeVectorSnd(const SndVector *v)
{
    SndReal x = SND_fn_rAbsRealSnd(v->x);
    SndReal y = SND_fn_rAbsRealSnd(v->y);
    SndReal z = SND_fn_rAbsRealSnd(v->z);
    return calcul_pseudo_d(calcul_pseudo_d(x, y), z);
}

/* Volume and pan to left and right volumes (sndspace.c) */

/* SND_fn_vVolPanToVolLR */
void __stdcall SND_fn_vVolPanToVolLR(SndReal rVol_dB, unsigned char ucPan, SndReal *prVolL_dB,
                                     SndReal *prVolR_dB)
{
    const SndReal minimum = SND_VOLUME_MIN_DB;
    if (prVolL_dB && prVolR_dB) {
        *prVolR_dB = rVol_dB + gs_arPanToRVol_dB[ucPan];
        *prVolL_dB = rVol_dB + gs_arPanToRVol_dB[128 - ucPan];
        if (*prVolR_dB < minimum)
            *prVolR_dB = minimum;
        if (*prVolL_dB < minimum)
            *prVolL_dB = minimum;
    }
}

/* The squared vector length (sndvect.c) and the Dolby angle (sndspace.c) */

/* SND_fn_rNormeVectorSnd: the squared length, with eight fractional bits dropped per axis */
SndReal __stdcall SND_fn_rNormeVectorSnd(const SndVector *v)
{
    SndReal z = v->z >> 8;
    SndReal y = v->y >> 8;
    SndReal x = v->x >> 8;
    return x * x + y * y + z * z;
}

/* SND_fn_lSoundAngleToDolbyAngle: keeps the phase closest to the previous angle across the
   360-degree boundary, in a cycle of two turns */
long __stdcall SND_fn_lSoundAngleToDolbyAngle(long lPrevious, long lCurrent)
{
    long reference = lPrevious % 360;
    long distance = lCurrent - reference;
    if (distance < 0)
        distance = -distance;
    if (distance > 180) {
        distance = 360 - distance;
        if (lCurrent > reference)
            distance = -distance;
    } else if (lCurrent < reference) {
        distance = -distance;
    }
    distance += lPrevious;
    if (distance >= 720)
        distance -= 720;
    else if (distance < 0)
        distance += 720;
    return distance;
}
