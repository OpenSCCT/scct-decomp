// exec_hook_users.cpp -- an ordinary caller of the text device's destructor, as context
#include "../core/string_output_device.h"

// DestroyText
void DestroyText(FStringOutputDevice *Text)
{
    Text->~FStringOutputDevice();
}
