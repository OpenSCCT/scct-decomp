// versus_hud_objective_marks_users.cpp -- link context of versus_hud_objective_marks.cpp: a caller
// outside the link-time code generation
#include "versus_hud_objective_marks_layout.h"

// Calls from code compiled without /GL hold the function to the ordinary convention.
UBOOL UseIsKindOfClass(UObject *Object, UClass *Class) { return Object->IsKindOfClass(Class); }
UBOOL (UObject::*GIsKindOfClass)(UClass *) const = &UObject::IsKindOfClass;
