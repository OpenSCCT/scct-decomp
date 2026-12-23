// actor_turning_link.cpp -- callees of AActor::physicsRotation, linked in as context
//
// AActor::fixedTurn has the body of the recorded unit in
// actor/actor_physics_find_slope_rotation.cpp and AActor::eventEndedRotation that of
// actor/actor_events_check_owner_updated.cpp.
#include "actor_turning.h"

template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// AActor::fixedTurn (0x12b210)
__declspec(noinline) INT AActor::fixedTurn(INT current, INT desired, INT deltaRate)
{
    INT result = current & 65535;
    if (deltaRate == 0)
        return result;
    current = result;
    desired = desired & 65535;

    if (bFixedRotationDir)
    {
        if (bRotateToDesired)
        {
            if (deltaRate > 0)
            {
                if (current > desired)
                    desired += 65536;
                result += Min(deltaRate, desired - current);
            }
            else
            {
                if (current < desired)
                    current += 65536;
                result += Max(deltaRate, desired - current);
            }
        }
        else
            result += deltaRate;
    }
    else if (bRotateToDesired)
    {
        if (current > desired)
        {
            if (current - desired < 32768)
                result -= Min(current - desired, Abs(deltaRate));
            else
                result += Min(desired + 65536 - current, Abs(deltaRate));
        }
        else
        {
            if (desired - current < 32768)
                result += Min(desired - current, Abs(deltaRate));
            else
                result -= Min(current + 65536 - desired, Abs(deltaRate));
        }
    }
    return (result & 65535);
}

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((unsigned __int64)1 << (ProbeName.Index - NAME_ProbeFirst)));
}

// AActor::eventEndedRotation (0x12f660)
__declspec(noinline) void AActor::eventEndedRotation()
{
    if (IsProbing(NAME_EndedRotation))
        ProcessEvent(FindFunctionChecked(NAME_EndedRotation), 0);
}
