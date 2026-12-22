// versus_import_directdraw.cpp -- calls into DDRAW.dll that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

struct GUID;
struct IDirectDraw;
struct IUnknown;

extern "C" {
long __stdcall DirectDrawCreate( GUID *Device, IDirectDraw **Draw, IUnknown *Outer );
long __stdcall DirectDrawCreateEx( GUID *Device, void **Draw, const GUID &Interface, IUnknown *Outer );
}

// Driver_Draw: scaffolding for the link.
long Driver_Draw( IDirectDraw **Draw, void **DrawEx, const GUID &Interface )
{
    return DirectDrawCreate( 0, Draw, 0 ) | DirectDrawCreateEx( 0, DrawEx, Interface, 0 );
}
