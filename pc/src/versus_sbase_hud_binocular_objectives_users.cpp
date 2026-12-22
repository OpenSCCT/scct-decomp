// versus_sbase_hud_binocular_objectives_users.cpp -- link context of
// versus_sbase_hud_binocular_objectives.cpp: callers outside the link-time code generation, which
// hold the class test and the destructors that unwinding runs to the ordinary convention
#include "versus_sbase_hud_kind_of.h"

UBOOL UseIsKindOfClass(UObject *Object, UClass *Class) { return Object->IsKindOfClass(Class); }
void DestroyString(FString *String) { String->FString::~FString(); }
void DestroySceneNode(FActorSceneNode *Node) { Node->FActorSceneNode::~FActorSceneNode(); }
