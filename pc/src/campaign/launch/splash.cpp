// splash.cpp -- the picture that the launcher shows while the game loads

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int ExitCode);

struct HWND__;

enum { WM_DESTROY = 2 };

// The dialog procedure of the splash picture: it only ends the picture's message loop. The name is invented;
// the function next to it hands this one to CreateDialogParam.
int __stdcall SplashDialogProc(HWND__ *Window, unsigned int Message, unsigned int WParam, long LParam)
{
    if (Message == WM_DESTROY) {
        PostQuitMessage(0);
    }
    return 0;
}
