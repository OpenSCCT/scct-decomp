// input_commands.cpp -- UInput: the commands that keys are bound to, and the results of a recorded demo
#include <stdio.h>
#include <string.h>
#include "input.h"
#include "../actor/controllers.h"
#include "../actor/pawns.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/app_time.h"
#include "../core/file_manager.h"
#include "../engine/viewport.h"
#include "../math/core_math.h"
#include "../object/class.h"
#include "interactions.h"

// UInput::ExecInputCommands: executes the lines of a command. A line goes to the viewport when the key is pressed, or
// when it is released and the line begins with OnRelease, and otherwise to the input. The name is that of Versus.
void UInput::ExecInputCommands(const TCHAR *Cmd, FOutputDevice &Ar)
{
    TCHAR Line[256];
    while (ParseLine(&Cmd, Line, ARRAY_COUNT(Line), 0)) {
        const TCHAR *Str = Line;
        if (InputAction == IST_Press || (InputAction == IST_Release && ParseCommand(&Str, L"OnRelease"))) {
            Viewport->Exec(Str, Ar);
        } else {
            Exec(Str, Ar);
        }
    }
}

// UInput::Exec: executes a command that a key is bound to: it sets a button or an axis of the player, or names a key
// or its binding, or stands for the commands of an alias.
UBOOL UInput::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    static UBOOL bInAlias = 0;
    TCHAR Temp[256];

    if (Viewport->Console && Viewport->Console->bVisible) {
        return 0;
    }
    if (Viewport->Actor->bBlockInput) {
        return 1;
    }

    if (ParseCommand(&Cmd, L"BUTTON")) {
        BYTE *Button;
        if (Viewport->Actor && ParseToken(Cmd, Temp, ARRAY_COUNT(Temp), 0)) {
            Button = FindButtonName(Viewport->Actor, Temp);
            if (!Button && Viewport->Actor->Pawn) {
                Button = FindButtonName(Viewport->Actor->Pawn, Temp);
            }
            if (Button) {
                if (InputAction == IST_Press) {
                    *Button = 1;
                } else if (InputAction == IST_Release && *Button) {
                    *Button = 0;
                }
            }
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"PULSE")) {
        BYTE *Button;
        if (Viewport->Actor && ParseToken(Cmd, Temp, ARRAY_COUNT(Temp), 0)
            && ((Button = FindButtonName(Viewport->Actor, Temp)) != 0
                || (Viewport->Actor->Pawn && (Button = FindButtonName(Viewport->Actor->Pawn, Temp)) != 0))) {
            if (InputAction == IST_Press) {
                *Button = 1;
            }
        } else {
            Ar.Log(L"Bad Button command");
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"TOGGLE")) {
        BYTE *Button;
        if (Viewport->Actor && ParseToken(Cmd, Temp, ARRAY_COUNT(Temp), 0)
            && (Button = FindButtonName(Viewport->Actor, Temp)) != 0) {
            if (InputAction == IST_Press) {
                *Button ^= 0x80;
            }
        } else {
            Ar.Log(L"Bad Toggle command");
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"AXIS")) {
        FLOAT *Axis;
        FLOAT Moved = 0.0f;
        if (Viewport->Actor && ParseToken(Cmd, Temp, ARRAY_COUNT(Temp), 0)
            && (Axis = FindAxisName(Viewport->Actor, Temp)) != 0) {
            if (Viewport->Actor->bStopInput && !Viewport->Actor->bOverrideStopInput) {
                return 1;
            }
            FLOAT Speed = 1.0f;
            FLOAT DeadZone = 0.0f;
            FLOAT Value = InputDelta;
            Parse(Cmd, L"SPEED=", Speed);
            Parse(Cmd, L"DEADZONE=", DeadZone);
            if (DeadZone != 0.0f) {
                if (Abs(Value) > DeadZone) {
                    if (Value > 0.0f) {
                        Moved = (Value - DeadZone) / (1.0f - DeadZone);
                    } else {
                        Moved = -((-Value - DeadZone) / (1.0f - DeadZone));
                    }
                    Moved *= Speed;
                } else {
                    Moved = 0.0f;
                }
            } else if (InputAction == IST_Axis || InputAction == IST_Hold) {
                Moved = Value * Speed;
                if (InputAction == IST_Hold && Viewport->Actor->mouseWheelFactorEnabled) {
                    if (appStricmp(Temp, L"aFire") != 0 && appStricmp(Temp, L"aAltFire") != 0) {
                        Moved *= Viewport->Actor->mouseWheelSpeedFactor;
                    } else {
                        Moved *= 0.92f;
                    }
                }
            }
            *Axis = Moved;
        } else {
            Ar.Logf(L"%s Bad Axis command", Cmd);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"AxisMod") && InputAction == IST_Release && Viewport->Actor) {
        if (Viewport->Actor->bStopInput) {
            return 1;
        }
        if (Viewport->Actor->mouseWheelFactorEnabled && Viewport->Actor->mouseWheelFactorModifiable) {
            FLOAT SpeedInc = 0.0f;
            FLOAT &Factor = Viewport->Actor->mouseWheelSpeedFactor;
            Parse(Cmd, L"SpeedInc=", SpeedInc);
            Factor = Clamp(Factor + SpeedInc, 0.2001f, 1.0f);
        }
    } else if (ParseCommand(&Cmd, L"KEYNAME")) {
        INT Key = appAtoi(Cmd);
        Ar.Log(GetKeyName(Key));
        return 1;
    } else if (ParseCommand(&Cmd, L"KEYBINDING")) {
        INT Key;
        if (FindKeyName(Cmd, Key)) {
            Ar.Log(*Bindings[Key]);
        }
        return 1;
    } else if (!bInAlias && ParseToken(Cmd, Temp, ARRAY_COUNT(Temp), 0)) {
        FName Name(Temp, FNAME_Find);
        if (Name != NAME_None) {
            for (INT i = 0; i < ARRAY_COUNT(Aliases); i++) {
                if (Aliases[i].Alias == Name) {
                    bInAlias = 1;
                    ExecInputCommands(*Aliases[i].Command, Ar);
                    bInAlias = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// UInput::CloseRecording: ends a recording or its playing, and writes the times of the frames into two tables. The
// name is invented.
void UInput::CloseRecording()
{
    if (RecordWriter) {
        appRestoreTickSource();
        BYTE Key = RECORD_End;
        BYTE Action = 0;
        FLOAT Delta = 0.0f;
        *RecordWriter << Key << Action << Delta;
        delete RecordWriter;
        RecordWriter = 0;
    }
    if (RecordReader) {
        appRestoreTickSource();
        delete RecordReader;
        RecordReader = 0;
    }
    if (TotalFrameTime > 0.0) {
        ANSICHAR Text[512];
        UBOOL bExists = GFileManager->FileSize(L"TimeDemoResult.xls") > 0;
        FArchive *Ar = GFileManager->CreateFileWriter(L"TimeDemoResult.xls", FILEWRITE_NoError | FILEWRITE_EvenIfReadOnly);
        if (Ar) {
            if (!bExists) {
                sprintf(Text, "AVERAGE FPS\tMIN  FPS\tMAX  FPS\tTimeStamp\r\n\r\n");
                Ar->Serialize(Text, strlen(Text));
            }
            sprintf(Text, "%f\t", 1.0 / (TotalFrameTime / FrameCount));
            Ar->Serialize(Text, strlen(Text));
            sprintf(Text, "%f\t", 1.0 / LongestFrameTime);
            Ar->Serialize(Text, strlen(Text));
            sprintf(Text, "%f\t", 1.0 / ShortestFrameTime);
            Ar->Serialize(Text, strlen(Text));
            sprintf(Text, "%s\r\n", appToAnsi(appTimestamp()));
            Ar->Serialize(Text, strlen(Text));
            delete Ar;
        }
        if (bWriteFrameGraph) {
            FArchive *GraphAr = GFileManager->CreateFileWriter(L"TimeDemoGraph.xls", FILEWRITE_EvenIfReadOnly);
            if (GraphAr) {
                for (INT i = 0; i < FrameTimes.Num(); i++) {
                    sprintf(Text, "%f\r\n", 1.0 / FrameTimes(i));
                    GraphAr->Serialize(Text, strlen(Text));
                }
                delete GraphAr;
            }
        }
    }
}

// UInput::FindKeyName: the number of the key with a name. The name is that of Versus.
UBOOL UInput::FindKeyName(const TCHAR *KeyName, INT &Key)
{
    TCHAR Temp[256];
    appSprintf(Temp, L"IK_%s", KeyName);
    FName Name(Temp, FNAME_Find);
    if (Name != NAME_None) {
        return InputKeys->Names.FindItem(Name, Key);
    }
    return 0;
}
