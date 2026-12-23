// versus_render_globals.h -- counters and lists that the renderer keeps
#ifndef VERSUS_RENDER_GLOBALS_H
#define VERSUS_RENDER_GLOBALS_H

#include "unreal_types.h"

struct FBspNode;
class FVertexPool;

extern INT GFirstStaticMeshPass;
extern INT GNumStaticMeshPasses;
extern INT GVisibilityTag;
extern INT GCollisionCheckTag;
extern INT GDrawCounter;
extern INT GActiveParticleMemory;
extern INT GPeakParticleMemory;
extern const INT FrustumFaces[6][4];
extern FVertexPool *GFirstVertexPool;
extern UBOOL GModelLineCheckHit;
extern FBspNode *GFastLineCheckNodes;
extern FLOAT GAverageFrameTime;

struct FPlane;
class UFinalBlend;
extern FLOAT WallMargin;
extern FLOAT GActorStatMinimum;
extern INT GLightSpread[128][4];
extern FLOAT GLightFalloff[4096];
extern UFinalBlend *BlendMaterial;
extern FPlane PositiveAxisPlanes[3];
extern FPlane NegativeAxisPlanes[3];

#endif
