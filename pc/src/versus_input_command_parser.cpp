// versus_input_command_parser.cpp -- UInput: compiling the text of a key binding into commands
#include "versus_input_commands.h"

// FAxisButtonsCommand's constructor
#pragma auto_inline(off)
FAxisButtonsCommand::FAxisButtonsCommand(UBOOL bInHorizontal, FLOAT InSpeed, FLOAT InDeadZone,
    FLOAT InSpeedBase, FLOAT InLimit)
    : Speed(InSpeed), DeadZone(InDeadZone), SpeedBase(InSpeedBase), Limit(InLimit)
{
    bHorizontal = bInHorizontal;
}
#pragma auto_inline(on)

// FindFieldByName: in the object's state, else in its class. Name invented from its role.
__forceinline UObject *FindFieldByName(UObject *Object, FName Name)
{
    FStateFrame *Frame = static_cast<FStateFrame *>(Object->StateFrame);
    if (Frame && Frame->StateNode) {
        UObject *Found = FindFieldInHash(Frame->StateNode, &Frame->StateNode->FieldHash, Name);
        if (Found)
            return Found;
    }
    UState *Class = reinterpret_cast<UState *>(Object->GetClass());
    return FindFieldInHash(Class, &Class->FieldHash, Name);
}

// UInput::ParseFunctionName: reads the name of one of the player's script functions, or nothing.
UBOOL UInput::ParseFunctionName(const TCHAR *&Text, FName &Name)
{
    const TCHAR *Start = Text;
    if (Viewport->Actor) {
        AActor *Actor = Viewport->Actor;
        TCHAR Token[64];
        if (ParseToken(Text, Token, 64, 1)) {
            ExtractNumberMarker_11960(Token);
            FName Found(Token, FNAME_Add);
            Name = Found;
            if (Found != NAME_None && CastFunction(FindFieldByName(Actor, Found)))
                return 1;
        }
    }
    Text = Start;
    return 0;
}

// UInput::CompileCommand: turns each line of a binding into a command.
void UInput::CompileCommand(const TCHAR *Text, FInputCommandArray *Commands, UBOOL bBinding)
{
    TCHAR Line[256];
    FName Name;
    INT Index;
    while (ParseLine(&Text, Line, 256, 0)) {
        const TCHAR *Str = Line;
        while (*Str == ' ')
            Str++;
        while (Line[appStrlen(Line) - 1] == ' ')
            Line[appStrlen(Line) - 1] = 0;

        TCHAR Token[64];
        if (ParseCommand(&Str, L"BUTTON")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItemExpanded(::new FButtonCommand(Offset, 0));
            }
        } else if (ParseCommand(&Str, L"INVBUTTON")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItemExpanded(::new FButtonCommand(Offset, 1));
            }
        } else if (ParseCommand(&Str, L"PULSE")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItemExpanded(::new FPulseCommand(Offset));
            }
        } else if (ParseCommand(&Str, L"TOGGLE")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItemExpanded(::new FToggleCommand(Offset, 0));
            }
        } else if (ParseCommand(&Str, L"INVTOGGLE")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItem(new FToggleCommand(Offset, 1));
            }
        } else if (ParseCommand(&Str, L"AXIS")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindAxisOffset(PropertyName);
                if (Offset) {
                    FLOAT Speed = 1.0f;
                    FLOAT SpeedBase = 0.0f;
                    FLOAT DeadZone = 0.0f;
                    INT Invert = 1;
                    Parse(Str, L"SPEED=", Speed);
                    Parse(Str, L"SPEEDBASE=", SpeedBase);
                    Parse(Str, L"INVERT=", Invert);
                    Parse(Str, L"DEADZONE=", DeadZone);
                    Commands->AddItem(
                        new FAxisCommand(Offset, Speed, SpeedBase, DeadZone, Invert));
                }
            }
        } else if (ParseCommand(&Str, L"HAXISBUTTONS")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                FLOAT Limit = 0.0f;
                FLOAT SpeedBase = 1.0f;
                FLOAT DeadZone = 0.0f;
                FLOAT Speed = 0.0f;
                Parse(Str, L"LIMIT=", Limit);
                Parse(Str, L"SPEEDBASE=", SpeedBase);
                Parse(Str, L"DEADZONE=", DeadZone);
                Parse(Str, L"SPEED=", Speed);
                Commands->AddItem(
                    new FAxisButtonsCommand(1, Speed, DeadZone, SpeedBase, Limit));
            }
        } else if (ParseCommand(&Str, L"VAXISBUTTONS")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                FLOAT Limit = 0.0f;
                FLOAT SpeedBase = 1.0f;
                FLOAT DeadZone = 0.0f;
                FLOAT Speed = 0.0f;
                Parse(Str, L"LIMIT=", Limit);
                Parse(Str, L"SPEEDBASE=", SpeedBase);
                Parse(Str, L"DEADZONE=", DeadZone);
                Parse(Str, L"SPEED=", Speed);
                Commands->AddItem(
                    new FAxisButtonsCommand(0, Speed, DeadZone, SpeedBase, Limit));
            }
        } else if (ParseCommand(&Str, L"COUNT")) {
            if (Viewport->Actor && ParseToken(Str, Token, 64, 0)) {
                ExtractNumberMarker_11960(Token);
                FName PropertyName(Token, FNAME_Add);
                INT Offset = FindButtonOffset(PropertyName);
                if (Offset)
                    Commands->AddItem(new FCountCommand(Offset));
            }
        } else if (ParseCommand(&Str, L"OnRelease")) {
            Commands->AddItem(new FReleaseCommand(Str));
        } else if (bBinding && ParseCommand(&Str, L"Alias")) {
            TCHAR AliasName[128];
            appStrcpy(AliasName, Str);
            ExtractNumberMarker_11960(AliasName);
            while (AliasName[appStrlen(AliasName) - 1] == ' ')
                AliasName[appStrlen(AliasName) - 1] = 0;
            FName FoundAlias(AliasName, FNAME_Add);
            FindAliasIndex(FoundAlias, &Index);
            Commands->AddItem(new FAliasCommand(Index));
        } else if (ParseCommand(&Str, L"Function")) {
            ParseFunctionName(Str, Name);
            Commands->AddItem(new FFunctionCommand(Name, Str));
        } else if (ParseCommand(&Str, L"Console")) {
            Commands->AddItem(new FConsoleCommand(Str));
        } else if (bBinding && FindAlias(Str, &Index)) {
            Commands->AddItem(new FAliasCommand(Index));
        } else if (ParseFunctionName(Str, Name)) {
            Commands->AddItem(new FFunctionCommand(Name, Str));
        } else {
            Commands->AddItem(new FConsoleCommand(*Name));
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
void Driver_CompileCommand(UInput *Input, const TCHAR *Text, UBOOL bBinding)
{
    Escape(&GMalloc);
    Escape(&FName::Names);
    Escape(&GButtonOffsets);
    Escape(&GAxisOffsets);
    Input->CompileCommand(Text, &Input->CompiledBindings[bBinding], bBinding);
    Input->CompileCommand(Text + 1, &Input->CompiledAliases[bBinding], 0);
}
