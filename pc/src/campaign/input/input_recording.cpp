// input_recording.cpp -- UInput: recordings of the input, which a time demo plays again
#include "input.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../core/app_time.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"
#include "../engine/engine.h"
#include "../mesh/skeletal_mesh.h"

// GetRecordedTicks: stands in for the clock while a recording is made or played. The name is invented.
DWORD GetRecordedTicks()
{
    return GRecordedTicks;
}

// UInput::PlayRecordedStart: executes the recorded keys that come before the first frame. The name is invented.
UBOOL UInput::PlayRecordedStart(UBOOL bStarted)
{
    if (!bStarted) {
        ReadCoopInput();
    }
    if (RecordReader && !bStarted) {
        BYTE Key;
        BYTE Action;
        FLOAT Delta;
        *RecordReader << Key << Action << Delta;
        while (Key != RECORD_FrameStart) {
            if (Key == RECORD_End) {
                delete RecordReader;
                RecordReader = 0;
                appRequestExit(0);
                return 1;
            }
            bPlayingRecorded = 1;
            if (Action == IST_Axis) {
                DirectAxis(Key, Delta, 0.0f);
            } else {
                Engine->InputEvent(Viewport, Key, Action, Delta);
            }
            bPlayingRecorded = 0;
            *RecordReader << Key << Action << Delta;
        }
        return 1;
    }
    return 0;
}

// UInput::PlayRecordedStep: records the start of a frame, or executes the recorded keys of one. The name is
// invented.
UBOOL UInput::PlayRecordedStep()
{
    if (RecordWriter) {
        BYTE Key = RECORD_FrameStart;
        BYTE Action = 0;
        FLOAT Delta = 0.0f;
        *RecordWriter << Key << Action << Delta;
    }
    if (RecordReader) {
        BYTE Key;
        BYTE Action;
        FLOAT Delta;
        *RecordReader << Key << Action << Delta;
        while (Key != RECORD_FrameEnd) {
            if (Key == RECORD_End) {
                delete RecordReader;
                RecordReader = 0;
                appRequestExit(0);
                break;
            }
            bPlayingRecorded = 1;
            Engine->InputEvent(Viewport, Key, Action, Delta);
            bPlayingRecorded = 0;
            *RecordReader << Key << Action << Delta;
        }
    }
    return 1;
}

// UInput::SerializeRecorded: writes a number into the recording or replaces it by the recorded one. The name is
// invented.
void UInput::SerializeRecorded(FLOAT *Value)
{
    if (RecordWriter) {
        *RecordWriter << *Value;
    } else if (RecordReader) {
        *RecordReader << *Value;
    }
}

// UInput::RecordKey: writes a key into the recording. Escape and Joy12 end the program while a recording is made or
// played.
UBOOL UInput::RecordKey(INT Key, INT Action, FLOAT Delta)
{
    if (RecordWriter) {
        BYTE KeyByte = Key;
        BYTE ActionByte = Action;
        *RecordWriter << KeyByte << ActionByte << Delta;
        if ((Key == IK_Joy12 || Key == IK_Escape) && Action == IST_Press) {
            appRequestExit(0);
        }
        return 0;
    }
    if (RecordReader) {
        if ((Key == IK_Joy12 || Key == IK_Escape) && Action == IST_Press) {
            appRequestExit(0);
        }
        if (!bPlayingRecorded) {
            return 1;
        }
    }
    return 0;
}

// UInput::RecordAxis: writes an axis into the recording.
UBOOL UInput::RecordAxis(BYTE Key, FLOAT Value, FLOAT Delta)
{
    if (RecordWriter) {
        BYTE KeyByte = Key;
        BYTE Action = IST_Axis;
        *RecordWriter << KeyByte << Action << Value;
        return 0;
    }
    if (RecordReader && !bPlayingRecorded) {
        return 1;
    }
    return 0;
}

// UInput::OpenRecording: keeps the engine, and starts to record or to play what the command line names. The name is
// invented.
void UInput::OpenRecording(UEngine *InEngine)
{
    Engine = InEngine;
    FString Filename;
    if (Parse(appCmdLine(), L"RECORDTIMEDEMO=", Filename)) {
        InEngine->bShowFrameRate = 1;
        RecordWriter = GFileManager->CreateFileWriter(*Filename);
        if (RecordWriter) {
            DWORD Ticks = GetTickCount();
            *RecordWriter << Ticks;
            appSetTickSource(GetRecordedTicks);
        }
    }
    if (Parse(appCmdLine(), L"PLAYTIMEDEMO=", Filename)) {
        InEngine->bShowFrameRate = 1;
        RecordReader = GFileManager->CreateFileReader(*Filename);
        if (RecordReader) {
            *RecordReader << GRecordedTicks;
            appSetTickSource(GetRecordedTicks);
        }
    }
    if (RecordReader && ParseParam(appCmdLine(), L"DUMPGRAPH")) {
        bWriteFrameGraph = 1;
        FrameTimes.Empty(20000);
    }
}

// UInput::EndFrame: records the end of a frame, or counts the time of a played one. The name is invented.
void UInput::EndFrame(INT Unused)
{
    if (RecordWriter) {
        BYTE Key = RECORD_FrameEnd;
        BYTE Action = 0;
        FLOAT Delta = 0.0f;
        *RecordWriter << Key << Action << Delta;
        GRecordedTicks = GetTickCount();
        *RecordWriter << GRecordedTicks;
    }
    if (RecordReader) {
        *RecordReader << GRecordedTicks;
    }

    static DOUBLE LastSeconds = appPreciseSeconds();
    DOUBLE Seconds = appPreciseSeconds();
    if (IsMeasuring() && GFrameTime > 30) {
        LastFrameTimes[LastFrameIndex] = Seconds - LastSeconds;
        if (LastFrameIndex == 9) {
            DOUBLE Time = LastFrameTimes[0];
            for (INT i = 1; i < 10; i++) {
                Time += LastFrameTimes[i];
            }
            Time *= 0.1;
            ShortestFrameTime = Min(Time, ShortestFrameTime);
            LongestFrameTime = Max(Time, LongestFrameTime);
            TotalFrameTime += Time;
            FrameCount++;
            LastFrameIndex = 0;
            if (bWriteFrameGraph) {
                FrameTimes.AddItem(Time);
            }
        } else {
            LastFrameIndex++;
        }
    }
    LastSeconds = Seconds;
}
