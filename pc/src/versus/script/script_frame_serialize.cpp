// script_frame_serialize.cpp -- a script frame as an output device
#include "../object/objects.h"
#include "frame.h"

// FFrame::Serialize: takes the name of the running function and logs nothing. The text it is
// given stays unused.
void FFrame::Serialize(const TCHAR *Text, EName Event)
{
    TCHAR NodeName[1024];
    wcscpy(NodeName, Node->GetFullName());
}
