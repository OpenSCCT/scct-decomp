/* versus_dinput8_mouse2_format.c -- the format of a mouse with eight buttons */
/* Library object: dilib5.obj of dinput8.lib. */

#include <stddef.h>
#include "versus_dinput8_formats.h"

#define MOUSE_OFFSET(field) offsetof(DIMOUSESTATE2, field)

/* The library keeps its object tables in the code section: retail holds this one between the jumps
   to imported functions, and the format that points to it in .rdata. */
#pragma data_seg(".text")

/* c_rgodfDIMouse2: three axes, two of them required, and eight buttons, two of them required */
static DIOBJECTDATAFORMAT c_rgodfDIMouse2[] = {
    { &GUID_XAxis, MOUSE_OFFSET(lX), DIDFT_AXIS | DIDFT_ANYINSTANCE, 0 },
    { &GUID_YAxis, MOUSE_OFFSET(lY), DIDFT_AXIS | DIDFT_ANYINSTANCE, 0 },
    { &GUID_ZAxis, MOUSE_OFFSET(lZ), DIDFT_AXIS | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[0]), DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[1]), DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[2]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[3]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[4]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[5]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[6]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
    { 0, MOUSE_OFFSET(rgbButtons[7]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 },
};

#pragma data_seg()

/* c_dfDIMouse2 */
const DIDATAFORMAT c_dfDIMouse2 = {
    sizeof(DIDATAFORMAT),
    sizeof(DIOBJECTDATAFORMAT),
    DIDF_RELAXIS,
    sizeof(DIMOUSESTATE2),
    sizeof(c_rgodfDIMouse2) / sizeof(c_rgodfDIMouse2[0]),
    c_rgodfDIMouse2
};
