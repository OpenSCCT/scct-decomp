// actor_tick_forward.cpp -- what an actor does by default where another decides
#include "actor_tick_layout.h"

// AActor::TickSimulated: without a rule of its own, a client ticks like the server.
void AActor::TickSimulated(FLOAT DeltaTime)
{
    TickAuthoritative(DeltaTime);
}
