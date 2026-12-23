// child.cpp -- the elements of a Magma area and their timelines
#include "heap.h"
#include "contents.h"

#pragma optimize("", off)

// MgmChild::FindKey
INT MgmChild::FindKey(FLOAT Seconds, INT MillisecondsPerFrame) const
{
    INT Result = -1;
    FLOAT KeyTime;
    for (unsigned int Index = 0; Index < Keys.size(); ++Index) {
        KeyTime = Keys[Index]->GetFrame() * MillisecondsPerFrame / 1000.f;
        if (KeyTime > Seconds) {
            Result = Index - 1;
            break;
        }
        Result = Index;
    }
    return Result;
}

#pragma optimize("", on)

// MgmChild::EvaluateTime
void MgmChild::EvaluateTime(FLOAT Seconds, INT MillisecondsPerFrame, bool bUpdate)
{
    if (Keys.size()) {
        const INT PreviousKey = CurrentKey;
        CurrentKey = FindKey(Seconds, MillisecondsPerFrame);
        if (CurrentKey != -1) {
            if (CurrentKey != Keys.size() - 1 && Keys[CurrentKey + 1]->Interpolation) {
                MgmKeyInterpolation Blend;
                FLOAT FromTime = Keys[CurrentKey]->GetFrame() * MillisecondsPerFrame / 1000.f;
                FLOAT ToTime = Keys[CurrentKey + 1]->GetFrame() * MillisecondsPerFrame / 1000.f;
                Blend.From = Keys[CurrentKey]->Value;
                Blend.To = Keys[CurrentKey + 1]->Value;
                Blend.Elapsed = (Seconds - FromTime);
                Blend.Duration = (ToTime - FromTime);
                Blend.Mode = Keys[CurrentKey + 1]->Interpolation;
                Blend.unk_0c = 1;
                Content->Keyframe->Interpolate(Blend);
            } else {
                Content->Keyframe->CopyFrom(*Keys[CurrentKey]->Value);
            }
            const INT EventKey = CurrentKey;
            if (PreviousKey != EventKey && bUpdate) {
                for (unsigned int i = 0; i < Keys[EventKey]->Actions.size(); ++i)
                    Keys[EventKey]->Actions[i]->Execute();
            }
        }
    }
}

// MgmChild::SetTime
void MgmChild::SetTime(FLOAT Seconds, INT MillisecondsPerFrame, bool bUpdate)
{
    EvaluateTime(Seconds, MillisecondsPerFrame, bUpdate);
    Content->SetTime(Seconds);
}

// MgmChild::Tick
void MgmChild::Tick(FLOAT Seconds, FLOAT DeltaSeconds, INT MillisecondsPerFrame, bool bUpdate)
{
    EvaluateTime(Seconds, MillisecondsPerFrame, bUpdate);
    Content->Tick(Seconds, DeltaSeconds);
}

// MgmChild::ReduceKeys
void MgmChild::ReduceKeys()
{
    if (Keys.size() == 1 && Keys[0]->Actions.size() == 0 && Keys[0]->Frame == 0) {
        Content->Keyframe->CopyFrom(*Keys[0]->Value);
        MgmTimedKey *Key = Keys[0];
        Keys.clear();
        delete Key;
        CurrentKey = -2;
    }
}

// MgmChild::~MgmChild
MgmChild::~MgmChild()
{
    delete Content;
    MgmTimedKeyVector::iterator It;
    for (It = Keys.begin(); It != Keys.end(); ++It)
        delete *It;
    Keys.clear();
}

// MgmChild::MgmChild
MgmChild::MgmChild(MgmContent *InContent)
    : Visible(true), Suspended(false), CurrentKey(0), Content(InContent), MaskMode(0)
{
}

// MgmChild::AddKey
void MgmChild::AddKey(MgmTimedKey *Key)
{
    if (Keys.size() == 0) {
        Keys.push_back(Key);
        return;
    }
    MgmTimedKeyVector::iterator It = Keys.begin();
    while (It != Keys.end() && (*It)->Frame <= Key->Frame)
        ++It;
    Keys.insert(It, 1, Key);
}
