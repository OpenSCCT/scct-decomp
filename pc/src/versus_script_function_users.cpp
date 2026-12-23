// versus_script_function_users.cpp -- an ordinary caller of the script function lookup
//
// Compiled without /GL, so that the link keeps the ordinary convention the lookup has in retail.
// Not a unit.
#include "versus_core_names.h"

class UFunction;
class UObject {
public:
    UFunction *FindFunctionChecked(FName InName, int Global);
};
void Escape(void *Pointer);
void Driver_script_function_users(UObject *Object)
{
    Escape(Object->FindFunctionChecked(FName(NAME_ByteProperty), 0));
    Escape(Object->FindFunctionChecked(FName(NAME_IntProperty), 1));
}
