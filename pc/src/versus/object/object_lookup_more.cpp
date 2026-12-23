// Work item 0123: Versus RVA 0x1fcf0, a Core UnObj.cpp helper.
// It forwards to the FName overload of UObject::StaticFindObject at 0x17720
// (see item 0099) with the class at 0x10cc9ed8 (UObject::PrivateStaticClass,
// as labelled in item 0106). Whole-program optimisation passes ExactClass in
// EAX. Name of the helper is neutral: no symbol survives for it.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "object.h"


class UClass;

// RVA 0x1fcf0
__declspec(noinline) UObject* UObject::FindAnyObject( UObject* InOuter, FName Group1, FName Group2, FName Name, UBOOL ExactClass )
{
	return StaticFindObject( StaticClass(), InOuter, Group1, Group2, Name, ExactClass );
}

// Scaffolding for the link, not part of the unit.
UObject* Driver_1fcf0( UObject* O, FName A, FName B, FName N, UBOOL E )
{
	return UObject::FindAnyObject( O, A, B, N, E );
}
