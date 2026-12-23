// versus_window_error_device.h -- the output device that keeps the text of a critical error (Versus)
#ifndef VERSUS_WINDOW_ERROR_DEVICE_H
#define VERSUS_WINDOW_ERROR_DEVICE_H

// The class is not named in the program.

class FOutputDeviceWindowsError {
public:
    virtual void VirtualSlot0();
    virtual void Serialize(const TCHAR *Text, INT Event);
    virtual void HandleError();

    INT ErrorPos;
    INT ErrorType;
};

#endif
