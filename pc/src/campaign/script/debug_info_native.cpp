// debug_info_native.cpp -- script native: the record of a source line, for a debugger
#include "script_frame.h"
#include "../core/app_strings.h"
#include "../core/fstring_inline.h"

// A script debugger that listens to the records. Only this function reaches it; the names are invented.
class FScriptDebugger {
public:
    virtual void DebugInfo(UObject *Object, FFrame &Stack, FString Text, INT Line, INT Position) = 0;
};
extern FScriptDebugger *GDebugger;      // 0x112327d0

enum { DEBUG_INFO_VERSION = 100 };      // stands in front of each record; the name is invented

// UObject::execDebugInfo: hands the record on. Without the version number the token is not a record. The name is
// invented.
void UObject::execDebugInfo(FFrame &Stack, RESULT_DECL)
{
    INT Version = Stack.ReadInt();
    if (Version != DEBUG_INFO_VERSION) {
        Stack.Code -= sizeof(INT) + 1;
        return;
    }
    INT Line = Stack.ReadInt();
    INT Position = Stack.ReadInt();
    FString Text(appFromAnsi((ANSICHAR *)Stack.Code));
    while (*Stack.Code)
        Stack.Code++;
    Stack.Code++;
    if (GDebugger)
        GDebugger->DebugInfo(this, Stack, Text, Line, Position);
}
