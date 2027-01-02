// session_inputs.cpp -- what the stations of the co-op session exchange for each player
#include "../core/compiled_out_check.h"
#include "session_object_views.h"

namespace Quazal {

DOHandle GetLocalStation();                             // 0x47e0d0

// VIEW: the object that carries the keys of a player, to be joined with player_input_definition.h
class PlayerInputClass {
public:
    static unsigned int s_id;
};

// VIEW: the object that carries the events of the steps, to be joined with sync_event_definition.h
class SyncEventClass {
public:
    static unsigned int s_id;
};

} // namespace Quazal

// AddPlayerInput (0x623e0): makes the objects that carry the keys and the events of the next
// player. It gives 0 when both players have them. The name is invented.
CoopPlayerInput *AddPlayerInput()
{
    CoopPlayerInput *Result = 0;
    if (GCoopInputs.Num() < 2) {
        unsigned int InputId = Quazal::PlayerInputClass::s_id;
        CoopPlayerInput *Input = (CoopPlayerInput *)GCoopSteps->MakeObject(
            InputId, GCoopSteps->GetStation(GCoopInputs.Num()), 20000);
        if (Input) {
            Quazal::DOHandle Master = Input->Master;
            if (Master.GetInstance() == Quazal::GetLocalStation().GetInstance())
                Input->Number = GetNetZEngine()->PlayerNumber;
            else
                Input->Number = (GetNetZEngine()->PlayerNumber == 1) + 1;
            check(Input);
            GCoopInputs.AddItem(Input);
            unsigned int EventId = Quazal::SyncEventClass::s_id;
            CoopPlayerStream *Stream = (CoopPlayerStream *)GCoopSteps->MakeObject(
                EventId, GCoopSteps->GetStation(GCoopStreams.Num()), 20000);
            if (Stream)
                GCoopStreams.AddItem(Stream);
        }
        Result = Input;
    }
    return Result;
}
