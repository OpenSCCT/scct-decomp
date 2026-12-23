/* snderr_stubs.c -- the message helpers, empty in this build. */

#include "snderr.h"

/* Empty Steam sound error output helpers */

void __cdecl sound_report_error(const char *label, const char *message)
{
}

void __cdecl sound_end_error_display(void)
{
}

/* Unk_1103c8a0: the initializer's one-argument reporting callback is empty. */
void __cdecl Unk_1103c8a0(unsigned long value)
{
}

/* Exported sound assertion stubs */

/* The first three values are forwarded unchanged by the in-image caller. */
void __stdcall _snd_assert_message(unsigned long arg1, unsigned long arg2,
                                   unsigned long arg3, const char *message)
{
}

/* The export has three stack arguments; their types and names remain unknown. */
void __stdcall _snd_assert(unsigned long arg1, unsigned long arg2, unsigned long arg3)
{
}
