// versus_canvas_button_picture.cpp -- UCanvas: which picture a button code stands for
#include "versus_canvas_natives.h"

// UCanvas::GetButtonPicture (name invented): the place of a controller button's picture in the
// button texture. Text names the button by the character after a backslash.
UBOOL UCanvas::GetButtonPicture(TCHAR Code, INT &U, INT &V)
{
    switch (Code) {
    case '2': U = 0; V = 0; return 1;
    case '4': U = 0; V = 32; return 1;
    case '8': U = 32; V = 32; return 1;
    case '6': U = 32; V = 0; return 1;
    case '1': U = 64; V = 32; return 1;
    case '3': U = 96; V = 32; return 1;
    case 'P': U = 64; V = 64; return 1;
    case 'M': U = 96; V = 64; return 1;
    case 'K': U = 64; V = 96; return 1;
    case 'L': U = 96; V = 96; return 1;
    case '7': U = 96; V = 0; return 1;
    case '9': U = 64; V = 0; return 1;
    case '5': U = 128; V = 64; return 1;
    case '0': U = 192; V = 64; return 1;
    case 'Q': U = 192; V = 32; return 1;
    case 'S': U = 192; V = 0; return 1;
    case 'U': U = 128; V = 32; return 1;
    case 'D': U = 128; V = 0; return 1;
    case 'R': U = 0; V = 64; return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ButtonPicture(UCanvas *Canvas, const TCHAR *Text, INT *Places)
{
    Canvas->GetButtonPicture(Text[0], Places[0], Places[1]);
    Canvas[1].GetButtonPicture(Text[1], Places[2], Places[3]);
}
