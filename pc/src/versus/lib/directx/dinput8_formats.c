/* dinput8_formats.c -- the format of a mouse with eight buttons */

/* Library object: dilib5.obj of dinput8.lib. */

#include <stddef.h>
#include "dinput8_formats.h"
/* Library object: dilib4.obj of dinput8.lib. */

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

#define JOYSTICK_OFFSET(field) offsetof(DIJOYSTATE2, field)

/* Every control of a joystick is optional. */
#define AXIS(guid, field, aspect) \
    { &guid, JOYSTICK_OFFSET(field), DIDFT_AXIS | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, aspect }
#define POV(index) \
    { &GUID_POV, JOYSTICK_OFFSET(rgdwPOV[index]), DIDFT_POV | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, \
      0 }
#define BUTTON(index) \
    { 0, JOYSTICK_OFFSET(rgbButtons[index]), DIDFT_BUTTON | DIDFT_ANYINSTANCE | DIDFT_OPTIONAL, 0 }

/* The library keeps its object tables in the code section: retail holds this one between the jumps
   to imported functions, and the format that points to it in .rdata. */
#pragma data_seg(".text")

/* c_rgodfDIJoy2: position, hats and buttons, then velocity, acceleration and force */
static DIOBJECTDATAFORMAT c_rgodfDIJoy2[] = {
    AXIS(GUID_XAxis, lX, DIDOI_ASPECTPOSITION),
    AXIS(GUID_YAxis, lY, DIDOI_ASPECTPOSITION),
    AXIS(GUID_ZAxis, lZ, DIDOI_ASPECTPOSITION),
    AXIS(GUID_RxAxis, lRx, DIDOI_ASPECTPOSITION),
    AXIS(GUID_RyAxis, lRy, DIDOI_ASPECTPOSITION),
    AXIS(GUID_RzAxis, lRz, DIDOI_ASPECTPOSITION),
    AXIS(GUID_Slider, rglSlider[0], DIDOI_ASPECTPOSITION),
    AXIS(GUID_Slider, rglSlider[1], DIDOI_ASPECTPOSITION),
    POV(0),
    POV(1),
    POV(2),
    POV(3),
    BUTTON(0), BUTTON(1), BUTTON(2), BUTTON(3),
    BUTTON(4), BUTTON(5), BUTTON(6), BUTTON(7),
    BUTTON(8), BUTTON(9), BUTTON(10), BUTTON(11),
    BUTTON(12), BUTTON(13), BUTTON(14), BUTTON(15),
    BUTTON(16), BUTTON(17), BUTTON(18), BUTTON(19),
    BUTTON(20), BUTTON(21), BUTTON(22), BUTTON(23),
    BUTTON(24), BUTTON(25), BUTTON(26), BUTTON(27),
    BUTTON(28), BUTTON(29), BUTTON(30), BUTTON(31),
    BUTTON(32), BUTTON(33), BUTTON(34), BUTTON(35),
    BUTTON(36), BUTTON(37), BUTTON(38), BUTTON(39),
    BUTTON(40), BUTTON(41), BUTTON(42), BUTTON(43),
    BUTTON(44), BUTTON(45), BUTTON(46), BUTTON(47),
    BUTTON(48), BUTTON(49), BUTTON(50), BUTTON(51),
    BUTTON(52), BUTTON(53), BUTTON(54), BUTTON(55),
    BUTTON(56), BUTTON(57), BUTTON(58), BUTTON(59),
    BUTTON(60), BUTTON(61), BUTTON(62), BUTTON(63),
    BUTTON(64), BUTTON(65), BUTTON(66), BUTTON(67),
    BUTTON(68), BUTTON(69), BUTTON(70), BUTTON(71),
    BUTTON(72), BUTTON(73), BUTTON(74), BUTTON(75),
    BUTTON(76), BUTTON(77), BUTTON(78), BUTTON(79),
    BUTTON(80), BUTTON(81), BUTTON(82), BUTTON(83),
    BUTTON(84), BUTTON(85), BUTTON(86), BUTTON(87),
    BUTTON(88), BUTTON(89), BUTTON(90), BUTTON(91),
    BUTTON(92), BUTTON(93), BUTTON(94), BUTTON(95),
    BUTTON(96), BUTTON(97), BUTTON(98), BUTTON(99),
    BUTTON(100), BUTTON(101), BUTTON(102), BUTTON(103),
    BUTTON(104), BUTTON(105), BUTTON(106), BUTTON(107),
    BUTTON(108), BUTTON(109), BUTTON(110), BUTTON(111),
    BUTTON(112), BUTTON(113), BUTTON(114), BUTTON(115),
    BUTTON(116), BUTTON(117), BUTTON(118), BUTTON(119),
    BUTTON(120), BUTTON(121), BUTTON(122), BUTTON(123),
    BUTTON(124), BUTTON(125), BUTTON(126), BUTTON(127),
    AXIS(GUID_XAxis, lVX, DIDOI_ASPECTVELOCITY),
    AXIS(GUID_YAxis, lVY, DIDOI_ASPECTVELOCITY),
    AXIS(GUID_ZAxis, lVZ, DIDOI_ASPECTVELOCITY),
    AXIS(GUID_RxAxis, lVRx, DIDOI_ASPECTVELOCITY),
    AXIS(GUID_RyAxis, lVRy, DIDOI_ASPECTVELOCITY),
    AXIS(GUID_RzAxis, lVRz, DIDOI_ASPECTVELOCITY),
    /* Retail gives the last three groups the offsets of the position sliders. */
    AXIS(GUID_Slider, rglSlider[0], DIDOI_ASPECTVELOCITY),
    AXIS(GUID_Slider, rglSlider[1], DIDOI_ASPECTVELOCITY),
    AXIS(GUID_XAxis, lAX, DIDOI_ASPECTACCEL),
    AXIS(GUID_YAxis, lAY, DIDOI_ASPECTACCEL),
    AXIS(GUID_ZAxis, lAZ, DIDOI_ASPECTACCEL),
    AXIS(GUID_RxAxis, lARx, DIDOI_ASPECTACCEL),
    AXIS(GUID_RyAxis, lARy, DIDOI_ASPECTACCEL),
    AXIS(GUID_RzAxis, lARz, DIDOI_ASPECTACCEL),
    AXIS(GUID_Slider, rglSlider[0], DIDOI_ASPECTACCEL),
    AXIS(GUID_Slider, rglSlider[1], DIDOI_ASPECTACCEL),
    AXIS(GUID_XAxis, lFX, DIDOI_ASPECTFORCE),
    AXIS(GUID_YAxis, lFY, DIDOI_ASPECTFORCE),
    AXIS(GUID_ZAxis, lFZ, DIDOI_ASPECTFORCE),
    AXIS(GUID_RxAxis, lFRx, DIDOI_ASPECTFORCE),
    AXIS(GUID_RyAxis, lFRy, DIDOI_ASPECTFORCE),
    AXIS(GUID_RzAxis, lFRz, DIDOI_ASPECTFORCE),
    AXIS(GUID_Slider, rglSlider[0], DIDOI_ASPECTFORCE),
    AXIS(GUID_Slider, rglSlider[1], DIDOI_ASPECTFORCE),
};

#pragma data_seg()

/* c_dfDIJoystick2 */
const DIDATAFORMAT c_dfDIJoystick2 = {
    sizeof(DIDATAFORMAT),
    sizeof(DIOBJECTDATAFORMAT),
    DIDF_ABSAXIS,
    sizeof(DIJOYSTATE2),
    sizeof(c_rgodfDIJoy2) / sizeof(c_rgodfDIJoy2[0]),
    c_rgodfDIJoy2
};
