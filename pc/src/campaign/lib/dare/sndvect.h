/* sndvect.h -- fixed-point vectors of the sound library (sndvect.c) */
#ifndef CAMPAIGN_LIB_DARE_SNDVECT_H
#define CAMPAIGN_LIB_DARE_SNDVECT_H

#include "sndreal.h"

typedef struct _SndVector {
    SndReal x;
    SndReal y;
    SndReal z;
} SndVector;

SndReal __stdcall SND_fn_rNormeVectorSnd(const SndVector *v);
SndReal __stdcall SND_fn_rPseudoNormeVectorSnd(const SndVector *v);
SndReal __stdcall SND_fn_rScalaireVectorSnd(const SndVector *v1, const SndVector *v2);
SndReal __stdcall SND_fn_rPseudoScalaireNormeVectorSnd(const SndVector *v1, const SndVector *v2);
void __stdcall SND_fn_vProduitVectorSnd(const SndVector *v1, const SndVector *v2, SndVector *v);

#endif
