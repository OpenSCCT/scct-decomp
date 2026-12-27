// outside_callers.cpp --

#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_kind_of.h"

UBOOL UseIsKindOfClass(UObject *Object, UClass *Class) { return Object->IsKindOfClass(Class); }
void DestroyString(FString *String) { String->FString::~FString(); }
void DestroySceneNode(FActorSceneNode *Node) { Node->FActorSceneNode::~FActorSceneNode(); }
