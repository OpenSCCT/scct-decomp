// ai_controller_timer_text.cpp -- the time that a character, its pattern and its pawn take, as text
#include "../pawn/echelon_pawn.h"
#include "ai_controller_action_views.h"
#include "pattern.h"

// AEAIController::GetTimerText (0x2ae940, slot 177) -- writes the measured times of this frame, one in each line. The
// name is invented.
void AEAIControllerView::GetTimerText(FString &Text)
{
    Text = L"";
    if (EPawn)
        Text += FString::Printf(L"%s\n", EPawn->GetName());
    if (Pattern)
        Text += FString::Printf(L" PatternTime = %f\n", Pattern->Pattern_PerfTimer);
    Text += FString::Printf(L" ControllerTime = %f\n", Controller_PerfTimer);
    if (EPawn)
        Text += FString::Printf(L" PawnTime = %f\n", EPawn->EPawn_PerfTimer);
}
