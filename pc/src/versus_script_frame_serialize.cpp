// versus_script_frame_serialize.cpp -- a script frame as an output device
#include "versus_core_objects.h"

// The state of one executing script function.
struct FFrame : public FOutputDevice {
    UStruct *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;            // the function's parameters and local variables

    virtual void Serialize(const TCHAR *Text, EName Event);
};

// FFrame::Serialize: takes the name of the running function and logs nothing. The text it is
// given stays unused.
void FFrame::Serialize(const TCHAR *Text, EName Event)
{
    TCHAR NodeName[1024];
    wcscpy(NodeName, Node->GetFullName());
}
