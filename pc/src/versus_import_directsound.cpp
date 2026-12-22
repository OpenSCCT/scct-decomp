// versus_import_directsound.cpp -- calls into DSOUND.dll that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).
// DSOUND.dll exports these functions by ordinal; the names are those of its public interface.

struct GUID;
struct IDirectSound8;
struct IDirectSoundCapture8;
struct IUnknown;
typedef int ( __stdcall *EnumerateDevice )( GUID *, const unsigned short *, const unsigned short *, void * );

extern "C" {
long __stdcall DirectSoundCreate8( const GUID *Device, IDirectSound8 **Sound, IUnknown *Outer );
long __stdcall DirectSoundCaptureCreate8( const GUID *Device, IDirectSoundCapture8 **Capture, IUnknown *Outer );
long __stdcall DirectSoundCaptureEnumerateW( EnumerateDevice Callback, void *Context );
}

// Driver_Sound: scaffolding for the link.
long Driver_Sound( IDirectSound8 **Sound, IDirectSoundCapture8 **Capture, EnumerateDevice Callback )
{
    return DirectSoundCreate8( 0, Sound, 0 ) | DirectSoundCaptureEnumerateW( Callback, 0 )
        | DirectSoundCaptureCreate8( 0, Capture, 0 );
}
