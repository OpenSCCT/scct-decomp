// hud_binocular_objectives_users.cpp -- link context of
// game/hud/hud_objectives.cpp: callers outside the link-time code generation, which
// hold the class test and the destructors that unwinding runs to the ordinary convention
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_kind_of.h"

UBOOL UseIsKindOfClass(UObject *Object, UClass *Class) { return Object->IsKindOfClass(Class); }
void DestroyString(FString *String) { String->FString::~FString(); }
void DestroySceneNode(FActorSceneNode *Node) { Node->FActorSceneNode::~FActorSceneNode(); }
