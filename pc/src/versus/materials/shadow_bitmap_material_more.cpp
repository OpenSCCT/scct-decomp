/* Work item 0197: Versus RVA 0xe4750-0xe4b13. */
#include "../build.h"
#include "../../unreal_types.h"


/* 0xe4750: returns B when A < B, else A when A < C, else C. Neutral name. */
DOUBLE PickBound_e4750(DOUBLE A, DOUBLE B, DOUBLE C)
{
	if (A < B)
		return B;
	if (A < C)
		return A;
	return C;
}
