// versus_travel_users.cpp -- an ordinary caller of the script function lookup in versus_travel.h
//
// Compiled without /GL, so that the link keeps the ordinary convention the lookup has in retail.
// It declares the lookup itself: the header's own version could be inlined here. Not a unit.
class FName {
public:
    int Index;

    FName(int InIndex) : Index(InIndex) {}
};

class UFunction;

class UTravelNotify {
public:
    UFunction *FindFunctionChecked(FName InName, unsigned long bGlobal);
};

void Escape(void *Pointer);

void Driver_travel_users(UTravelNotify *Notify)
{
    Escape(Notify->FindFunctionChecked(FName(1), 0));
    Escape(Notify->FindFunctionChecked(FName(2), 1));
}
