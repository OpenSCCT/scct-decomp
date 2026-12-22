// versus_app_acos.cpp -- appAcos
extern "C" double __cdecl acos(double Value);
#pragma intrinsic(acos)

// appAcos
float appAcos(float Value)
{
    return ((float)acos(Value));
}
