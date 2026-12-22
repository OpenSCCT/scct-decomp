// versus_import_directinput8.cpp -- a call into DINPUT8.dll that goes through the linker's jump
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

struct GUID;
struct HINSTANCE__;
struct IUnknown;

extern "C" long __stdcall DirectInput8Create( HINSTANCE__ *Instance, unsigned long Version, const GUID &Interface,
    void **Input, IUnknown *Outer );

// Driver_Input: scaffolding for the link.
long Driver_Input( HINSTANCE__ *Instance, const GUID &Interface, void **Input )
{
    return DirectInput8Create( Instance, 1, Interface, Input, 0 );
}
