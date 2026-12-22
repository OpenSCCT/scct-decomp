// versus_canvas_button_picture_link.cpp -- UCanvas::GetButtonPicture linked in as context
#include "versus_canvas_natives.h"

// FAKEMATCH: the original is UCanvas::GetButtonPicture, 0x1037b0, a unit of
// versus_canvas_button_picture.cpp. This copy has the same bytes, but it stores through pointers
// that are themselves read through references. The linker then assumes that the call can write any
// memory. DrawJustifiedLine 0xff7b0 shows that retail's linker assumed the same.
UBOOL UCanvas::GetButtonPicture(TCHAR Code, INT &U, INT &V)
{
    INT *PlaceU = &U, *PlaceV = &V;
    INT *&OutU = PlaceU, *&OutV = PlaceV;
    switch (Code) {
    case '2': *OutU = 0; *OutV = 0; return 1;
    case '4': *OutU = 0; *OutV = 32; return 1;
    case '8': *OutU = 32; *OutV = 32; return 1;
    case '6': *OutU = 32; *OutV = 0; return 1;
    case '1': *OutU = 64; *OutV = 32; return 1;
    case '3': *OutU = 96; *OutV = 32; return 1;
    case 'P': *OutU = 64; *OutV = 64; return 1;
    case 'M': *OutU = 96; *OutV = 64; return 1;
    case 'K': *OutU = 64; *OutV = 96; return 1;
    case 'L': *OutU = 96; *OutV = 96; return 1;
    case '7': *OutU = 96; *OutV = 0; return 1;
    case '9': *OutU = 64; *OutV = 0; return 1;
    case '5': *OutU = 128; *OutV = 64; return 1;
    case '0': *OutU = 192; *OutV = 64; return 1;
    case 'Q': *OutU = 192; *OutV = 32; return 1;
    case 'S': *OutU = 192; *OutV = 0; return 1;
    case 'U': *OutU = 128; *OutV = 32; return 1;
    case 'D': *OutU = 128; *OutV = 0; return 1;
    case 'R': *OutU = 0; *OutV = 64; return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ButtonPicture(UCanvas *Canvas, const TCHAR *Text, INT *Places)
{
    Canvas->GetButtonPicture(Text[0], Places[0], Places[1]);
    Canvas[1].GetButtonPicture(Text[1], Places[2], Places[3]);
}
