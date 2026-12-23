/* dinput8_formats.h -- the types and constants of DirectInput's predefined device formats.
   They are public DirectInput 8 names; every value is the one the retail tables hold. */
#ifndef VERSUS_LIB_DIRECTX_DINPUT8_FORMATS_H
#define VERSUS_LIB_DIRECTX_DINPUT8_FORMATS_H

#include "../unicows/windows_dispatch_types.h"
#include "../../../campaign_import_GUID.h"

/* One control of a device and where its value goes in the state structure. */
typedef struct _DIOBJECTDATAFORMAT {
    const GUID *pguid;
    DWORD dwOfs;
    DWORD dwType;
    DWORD dwFlags;
} DIOBJECTDATAFORMAT, *LPDIOBJECTDATAFORMAT;

typedef struct _DIDATAFORMAT {
    DWORD dwSize;
    DWORD dwObjSize;
    DWORD dwFlags;
    DWORD dwDataSize;
    DWORD dwNumObjs;
    LPDIOBJECTDATAFORMAT rgodf;
} DIDATAFORMAT;

/* DIOBJECTDATAFORMAT.dwType */
#define DIDFT_AXIS          0x00000003
#define DIDFT_BUTTON        0x0000000C
#define DIDFT_POV           0x00000010
#define DIDFT_ANYINSTANCE   0x00FFFF00
#define DIDFT_OPTIONAL      0x80000000

/* DIOBJECTDATAFORMAT.dwFlags */
#define DIDOI_ASPECTPOSITION    0x00000100
#define DIDOI_ASPECTVELOCITY    0x00000200
#define DIDOI_ASPECTACCEL       0x00000300
#define DIDOI_ASPECTFORCE       0x00000400

/* DIDATAFORMAT.dwFlags */
#define DIDF_ABSAXIS    0x00000001
#define DIDF_RELAXIS    0x00000002

#ifdef __cplusplus
extern "C" {
#endif

extern const GUID GUID_XAxis;
extern const GUID GUID_YAxis;
extern const GUID GUID_ZAxis;
extern const GUID GUID_RxAxis;
extern const GUID GUID_RyAxis;
extern const GUID GUID_RzAxis;
extern const GUID GUID_Slider;
extern const GUID GUID_POV;

/* The mouse state with eight buttons. */
typedef struct _DIMOUSESTATE2 {
    LONG lX;
    LONG lY;
    LONG lZ;
    BYTE rgbButtons[8];
} DIMOUSESTATE2;

/* The extended joystick state. */
typedef struct DIJOYSTATE2 {
    LONG lX;
    LONG lY;
    LONG lZ;
    LONG lRx;
    LONG lRy;
    LONG lRz;
    LONG rglSlider[2];
    DWORD rgdwPOV[4];
    BYTE rgbButtons[128];
    LONG lVX;
    LONG lVY;
    LONG lVZ;
    LONG lVRx;
    LONG lVRy;
    LONG lVRz;
    LONG rglVSlider[2];
    LONG lAX;
    LONG lAY;
    LONG lAZ;
    LONG lARx;
    LONG lARy;
    LONG lARz;
    LONG rglASlider[2];
    LONG lFX;
    LONG lFY;
    LONG lFZ;
    LONG lFRx;
    LONG lFRy;
    LONG lFRz;
    LONG rglFSlider[2];
} DIJOYSTATE2;

extern const DIDATAFORMAT c_dfDIMouse2;
extern const DIDATAFORMAT c_dfDIJoystick2;

#ifdef __cplusplus
}
#endif

#endif
