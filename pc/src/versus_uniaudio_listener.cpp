// versus_uniaudio_listener.cpp -- blending between two sets of EAX listener properties
#include "versus_uniaudio_listener.h"

#define ENVIRONMENT_UNDEFINED 26

extern "C" double __cdecl exp(double X);
extern "C" double __cdecl log(double X);
#pragma intrinsic(exp, log)

// FSoundDevice::InterpolateListener: Ratio runs from 0, the start, to 1, the finish. Times and
// frequencies are blended on a logarithmic scale. The parentheses pick the product that the
// compiler works out first: where the original had them is read from the order in the binary.
bool FSoundDevice::InterpolateListener(const FListenerProperties &Start,
                                       const FListenerProperties &Finish, FLOAT Ratio,
                                       FListenerProperties &Result)
{
    if (Ratio >= 1.f) {
        Result = Finish;
        return true;
    }
    if (Ratio <= 0.f) {
        Result = Start;
        return true;
    }

    FLOAT StartRatio = 1.f - Ratio;
    Result.Environment = ENVIRONMENT_UNDEFINED;

    if (Start.EnvironmentSize == Finish.EnvironmentSize)
        Result.EnvironmentSize = Start.EnvironmentSize;
    else
        Result.EnvironmentSize = (FLOAT)exp(log(Start.EnvironmentSize) * StartRatio
                                            + (log(Finish.EnvironmentSize) * Ratio));

    if (Start.EnvironmentDiffusion == Finish.EnvironmentDiffusion)
        Result.EnvironmentDiffusion = Start.EnvironmentDiffusion;
    else
        Result.EnvironmentDiffusion = Start.EnvironmentDiffusion * StartRatio
            + (Finish.EnvironmentDiffusion * Ratio);

    if (Start.Room == Finish.Room)
        Result.Room = Start.Room;
    else
        Result.Room = (INT)(Start.Room * StartRatio + Finish.Room * Ratio);

    if (Start.RoomHF == Finish.RoomHF)
        Result.RoomHF = Start.RoomHF;
    else
        Result.RoomHF = (INT)(Start.RoomHF * StartRatio + Finish.RoomHF * Ratio);

    if (Start.RoomLF == Finish.RoomLF)
        Result.RoomLF = Start.RoomLF;
    else
        Result.RoomLF = (INT)(Start.RoomLF * StartRatio + Finish.RoomLF * Ratio);

    if (Start.DecayTime == Finish.DecayTime)
        Result.DecayTime = Start.DecayTime;
    else
        Result.DecayTime = (FLOAT)exp((log(Start.DecayTime) * StartRatio)
                                      + log(Finish.DecayTime) * Ratio);

    if (Start.DecayHFRatio == Finish.DecayHFRatio)
        Result.DecayHFRatio = Start.DecayHFRatio;
    else
        Result.DecayHFRatio = (FLOAT)exp((log(Start.DecayHFRatio) * StartRatio)
                                         + log(Finish.DecayHFRatio) * Ratio);

    if (Start.DecayLFRatio == Finish.DecayLFRatio)
        Result.DecayLFRatio = Start.DecayLFRatio;
    else
        Result.DecayLFRatio = (FLOAT)exp((log(Start.DecayLFRatio) * StartRatio)
                                         + log(Finish.DecayLFRatio) * Ratio);

    if (Start.Reflections == Finish.Reflections)
        Result.Reflections = Start.Reflections;
    else
        Result.Reflections = (INT)(Start.Reflections * StartRatio + Finish.Reflections * Ratio);

    if (Start.ReflectionsDelay == Finish.ReflectionsDelay)
        Result.ReflectionsDelay = Start.ReflectionsDelay;
    else
        Result.ReflectionsDelay = (FLOAT)exp(log(Start.ReflectionsDelay + 0.0001) * StartRatio
                                             + (log(Finish.ReflectionsDelay + 0.0001) * Ratio));

    Result.ReflectionsPan = Finish.ReflectionsPan;

    if (Start.Reverb == Finish.Reverb)
        Result.Reverb = Start.Reverb;
    else
        Result.Reverb = (INT)(Start.Reverb * StartRatio + Finish.Reverb * Ratio);

    if (Start.ReverbDelay == Finish.ReverbDelay)
        Result.ReverbDelay = Start.ReverbDelay;
    else
        Result.ReverbDelay = (FLOAT)exp(log(Start.ReverbDelay + 0.0001) * StartRatio
                                        + (log(Finish.ReverbDelay + 0.0001) * Ratio));

    Result.ReverbPan = Finish.ReverbPan;

    if (Start.EchoTime == Finish.EchoTime)
        Result.EchoTime = Start.EchoTime;
    else
        Result.EchoTime = (FLOAT)exp((log(Start.EchoTime) * StartRatio)
                                     + log(Finish.EchoTime) * Ratio);

    if (Start.EchoDepth == Finish.EchoDepth)
        Result.EchoDepth = Start.EchoDepth;
    else
        Result.EchoDepth = (Start.EchoDepth * StartRatio) + Finish.EchoDepth * Ratio;

    if (Start.ModulationTime == Finish.ModulationTime)
        Result.ModulationTime = Start.ModulationTime;
    else
        Result.ModulationTime = (FLOAT)exp(log(Start.ModulationTime) * StartRatio
                                           + (log(Finish.ModulationTime) * Ratio));

    if (Start.ModulationDepth == Finish.ModulationDepth)
        Result.ModulationDepth = Start.ModulationDepth;
    else
        Result.ModulationDepth = Start.ModulationDepth * StartRatio
            + (Finish.ModulationDepth * Ratio);

    if (Start.AirAbsorptionHF == Finish.AirAbsorptionHF)
        Result.AirAbsorptionHF = Start.AirAbsorptionHF;
    else
        Result.AirAbsorptionHF = (Start.AirAbsorptionHF * StartRatio)
            + Finish.AirAbsorptionHF * Ratio;

    if (Start.HFReference == Finish.HFReference)
        Result.HFReference = Start.HFReference;
    else
        Result.HFReference = (FLOAT)exp(log(Start.HFReference) * StartRatio
                                        + (log(Finish.HFReference) * Ratio));

    if (Start.LFReference == Finish.LFReference)
        Result.LFReference = Start.LFReference;
    else
        Result.LFReference = (FLOAT)exp(log(Start.LFReference) * StartRatio
                                        + (log(Finish.LFReference) * Ratio));

    if (Start.RoomRolloffFactor == Finish.RoomRolloffFactor)
        Result.RoomRolloffFactor = Start.RoomRolloffFactor;
    else
        Result.RoomRolloffFactor = Start.RoomRolloffFactor * StartRatio
            + (Finish.RoomRolloffFactor * Ratio);

    Result.Flags = Start.Flags & Finish.Flags;

    // The two delays have an upper limit.
    if (Result.ReflectionsDelay > 0.3f)
        Result.ReflectionsDelay = 0.3f;
    if (Result.ReverbDelay > 0.1f)
        Result.ReverbDelay = 0.1f;
    return true;
}

// Scaffolding for the link, not part of the unit.
bool Driver_Interpolate(FSoundDevice *Device, const FListenerProperties &A,
                        const FListenerProperties &B, FLOAT Ratio, FListenerProperties &C)
{
    return Device->InterpolateListener(A, B, Ratio, C)
        && Device->InterpolateListener(B, A, Ratio + 1.f, C);
}
