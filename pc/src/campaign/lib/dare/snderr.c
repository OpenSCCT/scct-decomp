/* snderr.c -- functions at file offsets 0x73c740 to 0x73c7f0. */

#include "snderr.h"

/* Initializes sound error occurrence flags */

#define SND_ERROR_OCCURRENCE_COUNT 44

/* Placeholder for the one-byte cdecl function called by the named export. */
void __cdecl Unk_1103c8a0(unsigned long value);

/* SND_fn_vInitErrorSnd */
void __stdcall SND_fn_vInitErrorSnd(unsigned long value)
{
    int index;

    for (index = 0; index < SND_ERROR_OCCURRENCE_COUNT; ++index)
        SND_g_astErrorOccurArray[index].bDontDisplayAnyMore = 1;

    Unk_1103c8a0(value);
}

/* Reports errors and warnings (snderr.c) */

/* SND_fn_vDisplayError */
void __stdcall SND_fn_vDisplayError(e_uwSndErrNumber eErrNum, const char *message)
{
    sound_report_error(sound_error_label(eErrNum), message);
}

/* SND_fn_vDisplayErrorEx: reports only while the error's entry in the occurrence array is set */
void __stdcall SND_fn_vDisplayErrorEx(e_uwSndErrNumber eErrNum, const char *message,
                                      unsigned long level)
{
    if (SND_g_astErrorOccurArray[eErrNum].bDontDisplayAnyMore) {
        sound_report_error(sound_error_label(eErrNum), message);
        SND_g_astErrorOccurArray[eErrNum].bDontDisplayAnyMore = 1;
    }
}

/* SND_fn_vDesInitErrorSnd */
void __stdcall SND_fn_vDesInitErrorSnd(void)
{
    sound_end_error_display();
}

/* The message that names an error number (snderr.c) */

/* sound_error_label */
const char *__cdecl sound_error_label(int number)
{
    int index = 0;
    unsigned short current = SOUND_ERRORS[0].number;
    while (current != number && current != 0xffff) {
        ++index;
        current = SOUND_ERRORS[index].number;
    }
    return SOUND_ERRORS[index].number == 0xffff ? "Unknown error" : SOUND_ERRORS[index].label;
}
