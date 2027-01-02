// texture_transforms.cpp -- how the texture of a shader material moves, turns and steps through its frames
#include <math.h>
#include "texture_transforms.h"

// UTexTransformOscillator::GetFlipParams: an oscillating texture has no frames
void UTexTransformOscillator::GetFlipParams(FTexFlipParams &Params)
{
    Params.FramesU = 0.0f;
    Params.FramesV = 0.0f;
    Params.CurrFrameU = 0.0f;
    Params.CurrFrameV = 0.0f;
    Params.FlipSpeedU = 0.0f;
    Params.FlipSpeedV = 0.0f;
    Params.lastUpdateTime = m_lastUpdateTime;
}

// UTexTransformBasic::Update: turns, scales and moves the texture; with frames the movement goes in whole frames
void UTexTransformBasic::Update(DOUBLE Time)
{
    FLOAT Angle = Time * RollSpeed + Roll;
    FLOAT Sine = sin(Angle);
    FLOAT Cosine = cos(Angle);
    m_transform.M[0][0] = Cosine * ScalingU * (1.0f / 2048.0f);
    m_transform.M[0][1] = Sine * ScalingU * (1.0f / 2048.0f);
    FLOAT Move = Time * PanSpeedU;
    m_transform.M[0][3] = fmod((DOUBLE)Move, 1.0) + PanU;
    m_transform.M[1][0] = -Sine * ScalingV * (1.0f / 2048.0f);
    m_transform.M[1][1] = Cosine * ScalingV * (1.0f / 2048.0f);
    Move = Time * PanSpeedV;
    m_transform.M[1][3] = fmod((DOUBLE)Move, 1.0) + PanV;
    FLOAT *Row = m_transform.M[0];
    if (FramesU != 0.0f)
        Row[3] = floor(FramesU * Row[3]) / FramesU;
    Row = m_transform.M[1];
    if (FramesV != 0.0f)
        Row[3] = floor(FramesV * Row[3]) / FramesV;
    m_lastUpdateTime = Time;
}

// UTexTransformBasic::GetFlipParams: how many frames the texture has, the frame it shows and how fast it steps
void UTexTransformBasic::GetFlipParams(FTexFlipParams &Params)
{
    Params.FramesU = FramesU;
    Params.FramesV = FramesV;
    Params.CurrFrameU = FramesU != 0.0f ? m_transform.M[0][3] : 0.0f;
    Params.CurrFrameV = FramesV != 0.0f ? m_transform.M[1][3] : 0.0f;
    Params.FlipSpeedU = PanSpeedU;
    Params.FlipSpeedV = PanSpeedV;
    Params.lastUpdateTime = m_lastUpdateTime;
}

// UTexTransformOscillator::Update: the scale and the position of the texture swing around their values
void UTexTransformOscillator::Update(DOUBLE Time)
{
    FLOAT Turns = Time * 6.283185f;
    FLOAT Phase = PanPhaseShift * 6.283185f;
    m_transform.M[0][0] = ((FLOAT)sin(Turns * ScalingFreqU) * ScalingAmplU + ScalingU) * (1.0f / 2048.0f);
    m_transform.M[0][3] = (FLOAT)sin(Turns * PanFreqU + Phase) * PanAmplU + PanU;
    m_transform.M[1][1] = ((FLOAT)sin(Turns * ScalingFreqV) * ScalingAmplV + ScalingV) * (1.0f / 2048.0f);
    m_transform.M[1][3] = (FLOAT)sin(Turns * PanFreqV + Phase) * PanAmplV + PanV;
    m_lastUpdateTime = Time;
}
