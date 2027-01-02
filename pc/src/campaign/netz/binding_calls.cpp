// binding_calls.cpp -- tells the other station what the keys do
#include "session_object_views.h"

// SendBinding (0x5e3b0): tells the other station what a key does. The name is invented.
void SendBinding(INT Key, const FString *Command)
{
    GBindings->Names[Key] = **Command;
}

// SendBindingsEnd (0x5e420): sends the bindings. The name is invented.
INT SendBindingsEnd()
{
    return SendObject(GBindings);
}
