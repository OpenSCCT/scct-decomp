// mesh_fade_views.h -- a method of USkeletalMeshInstance that the shared header does not declare
#ifndef CAMPAIGN_GAME_AI_MESH_FADE_VIEWS_H
#define CAMPAIGN_GAME_AI_MESH_FADE_VIEWS_H

#include "../../mesh/skeletal_mesh.h"

// VIEW: part of USkeletalMeshInstance, to be joined with mesh/skeletal_mesh.h
class USkeletalMeshInstanceFades : public USkeletalMeshInstance {
public:
    // 0xc9a00: how fast the turned head fades in and out. AActor::SetIKFade passes its numbers on to it.
    void SetIKFade(FLOAT FadeIn, FLOAT FadeOut);
};

#endif // CAMPAIGN_GAME_AI_MESH_FADE_VIEWS_H
