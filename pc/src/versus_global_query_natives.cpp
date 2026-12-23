// versus_global_query_natives.cpp -- script native that returns a value of a global object

#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"

// The global object the native queries and the member function it calls. Not identified.
class Object_c924e8 {
public:
    DWORD Query_e6150();
};

extern Object_c924e8 *GObject_c924e8;

// The class that owns the native. Not identified.
class UObject_155bc0 : public UObject {
public:
    void exec_155bc0(FFrame &Stack, RESULT_DECL);
};

// UObject_155bc0::exec_155bc0: stores the result of the query, or zero while the global is null
void UObject_155bc0::exec_155bc0(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (GObject_c924e8)
        *(DWORD *)Result = GObject_c924e8->Query_e6150();
    else
        *(DWORD *)Result = 0;
}
