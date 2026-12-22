// versus_import_imm32.cpp -- calls into IMM32.dll that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

struct HWND__;
struct HIMC__;

extern "C" {
HIMC__ * __stdcall ImmCreateContext();
int __stdcall ImmDestroyContext( HIMC__ *Context );
HIMC__ * __stdcall ImmGetContext( HWND__ *Window );
int __stdcall ImmReleaseContext( HWND__ *Window, HIMC__ *Context );
HIMC__ * __stdcall ImmAssociateContext( HWND__ *Window, HIMC__ *Context );
long __stdcall ImmGetCompositionStringW( HIMC__ *Context, unsigned long Index, void *Buffer, unsigned long Size );
}

// Driver_InputMethod: scaffolding for the link.
void Driver_InputMethod( HWND__ *Window, void *Buffer )
{
    HIMC__ *Context = ImmAssociateContext( Window, ImmCreateContext() );

    ImmDestroyContext( Context );
    Context = ImmGetContext( Window );
    ImmGetCompositionStringW( Context, 1, Buffer, 2 );
    ImmReleaseContext( Window, Context );
}
