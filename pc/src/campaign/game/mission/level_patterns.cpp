// level_patterns.cpp -- AEchelonLevelInfo: what the debug screen says about the patterns
#include "../../engine/event_names.h"
#include "../../object/class.h"
#include "../ai/pattern.h"
#include "echelon_game_info.h"
#include "echelon_level_info.h"
#include "variable.h"

// VIEW: script events of AEVariable, to be joined with variable.h
class AEVariableEvents : public AEVariable {
public:
    FString eventGetLevelVariableValueStrings()
    {
        struct {
            FString ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetLevelVariableValueStrings), &Parms);
        return Parms.ReturnValue;
    }
    FString eventGetGameVariableValueStrings()
    {
        struct {
            FString ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetGameVariableValueStrings), &Parms);
        return Parms.ReturnValue;
    }
};

// AEchelonLevelInfo::GetPatternDebugInfo: the name and the variables of a pattern, of the level or of the game.
// The C++ block of the script class declares it.
void AEchelonLevelInfo::GetPatternDebugInfo(FString &strPatternDebugInfo, INT iPatternIndex)
{
    INT Count = Patterns.Num();
    if (Count == 0)
        return;
    INT Index = iPatternIndex % (Count + 3);
    if (Index == 0)
        return;
    if (Index > Count) {
        if (Index == Count + 1) {
            AEVariableEvents *LevelVariables = (AEVariableEvents *)VarObject;
            if (LevelVariables) {
                strPatternDebugInfo += LevelVariables->GetName();
                strPatternDebugInfo += L"LINE_BREAK";
                strPatternDebugInfo += LevelVariables->eventGetLevelVariableValueStrings();
                strPatternDebugInfo += L"LINE_BREAK";
            }
        } else {
            AEVariableEvents *GameVariables = (AEVariableEvents *)((AEchelonGameInfo *)Game)->VarObject;
            if (GameVariables) {
                strPatternDebugInfo += GameVariables->GetName();
                strPatternDebugInfo += L"LINE_BREAK";
                strPatternDebugInfo += GameVariables->eventGetGameVariableValueStrings();
                strPatternDebugInfo += L"LINE_BREAK";
            }
        }
    } else {
        AEPattern *Shown = (AEPattern *)Patterns(Index - 1).ScriptedPattern;
        if (Shown) {
            strPatternDebugInfo += Shown->GetName();
            strPatternDebugInfo += L"LINE_BREAK";
            strPatternDebugInfo += Shown->eventGetVariableValueStrings();
            strPatternDebugInfo += L"LINE_BREAK";
        }
    }
}
