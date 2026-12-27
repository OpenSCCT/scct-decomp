// travel_users.cpp -- an ordinary caller of the script function lookup in engine/travel.h
//
// Compiled without /GL, so that the link keeps the ordinary convention the lookup has in retail.
// It declares the lookup itself: the header's own version could be inlined here. Not a unit.
#include "../core/name.h"


class UFunction;

class ULANErrorHandler {
public:
    UFunction *FindFunctionChecked(FName InName, unsigned long bGlobal);
};

void Escape(void *Pointer);

void Driver_travel_users(ULANErrorHandler *Notify)
{
    Escape(Notify->FindFunctionChecked(FName(NAME_ByteProperty), 0));
    Escape(Notify->FindFunctionChecked(FName(NAME_IntProperty), 1));
}
