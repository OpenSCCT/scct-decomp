// versus_import_direct3d8.cpp -- a call into d3d8.dll that goes through the linker's jump
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

struct IDirect3D8;

extern "C" IDirect3D8 * __stdcall Direct3DCreate8( unsigned int SDKVersion );

// Driver_Direct3D: scaffolding for the link.
IDirect3D8 *Driver_Direct3D( unsigned int SDKVersion )
{
    return Direct3DCreate8( SDKVersion );
}
