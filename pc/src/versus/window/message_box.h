// message_box.h -- the message box function, which the program picks for the Windows it runs on
#ifndef VERSUS_WINDOW_MESSAGE_BOX_H
#define VERSUS_WINDOW_MESSAGE_BOX_H

struct HWND__;

extern int (__stdcall *pMessageBox)(struct HWND__ *Owner, const unsigned short *Text,
    const unsigned short *Caption, unsigned int Type);

#endif
