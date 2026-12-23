// Work item 0150: Versus RVA 0x402b0-0x40540.
// Unreal Engine 2 builds with 4-byte structure packing (/Zp4).
#include "../build.h"
#include "../../unreal_types.h"
#include "name.h"
#include "../object/object.h"
#include "containers.h"

#pragma pack(push, 4)
typedef unsigned __int64 QWORD;

template<class T> inline T Clamp(T X, T Min, T Max)
{
	return X < Min ? Min : X < Max ? X : Max;
}

// RVA 0x40310
FString FString::Right(INT Count) const
{
	return FString(**this + Len() - Clamp(Count, 0, Len()));
}

struct FStateFrame
{
	char unk_0[0x1c];
	QWORD ProbeMask;
};

// RVA 0x40450
UBOOL UObject::IsProbing(FName ProbeName) const
{
	return ProbeName.GetIndex() < NAME_ProbeFirst
		|| ProbeName.GetIndex() >= NAME_ProbeEnd
		|| !StateFrame
		|| (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)
