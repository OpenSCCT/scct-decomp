/* jerror.c -- IJG JPEG library, release 6b, as D3DX carries it: the standard error handling, without
 * any output to a console. */
#include "jpeglib.h"

int __cdecl sprintf(char *buffer, const char *format, ...);
__declspec(noreturn) void __cdecl exit(int status);

void jpeg_destroy(j_common_ptr cinfo);

#define EXIT_FAILURE 1
#define JMSG_LENGTH_MAX 200


extern const char *const jpeg_std_message_table[];

/* error_exit: tells about a fatal error and ends the program. */
void error_exit(j_common_ptr cinfo)
{
    (*cinfo->err->output_message)(cinfo);

    jpeg_destroy(cinfo);

    exit(EXIT_FAILURE);
}

/* output_message: formats the message of the last error; this build shows it to nobody. */
void output_message(j_common_ptr cinfo)
{
    char buffer[JMSG_LENGTH_MAX];

    (*cinfo->err->format_message)(cinfo, buffer);
}

/* emit_message: decides whether a warning or a trace message is shown. */
void emit_message(j_common_ptr cinfo, int msg_level)
{
    struct jpeg_error_mgr *err = cinfo->err;

    if (msg_level < 0) {
        /* Only the first warning about corrupt data is shown, unless the trace level is high. */
        if (err->num_warnings == 0 || err->trace_level >= 3)
            (*err->output_message)(cinfo);
        err->num_warnings++;
    } else {
        if (err->trace_level >= msg_level)
            (*err->output_message)(cinfo);
    }
}

/* format_message: writes the text of the last error or message. */
void format_message(j_common_ptr cinfo, char *buffer)
{
    struct jpeg_error_mgr *err = cinfo->err;
    int msg_code = err->msg_code;
    const char *msgtext = NULL;
    const char *msgptr;
    char ch;
    boolean isstring;

    if (msg_code > 0 && msg_code <= err->last_jpeg_message) {
        msgtext = err->jpeg_message_table[msg_code];
    } else if (err->addon_message_table != NULL &&
               msg_code >= err->first_addon_message &&
               msg_code <= err->last_addon_message) {
        msgtext = err->addon_message_table[msg_code - err->first_addon_message];
    }

    if (msgtext == NULL) {
        err->msg_parm.i[0] = msg_code;
        msgtext = err->jpeg_message_table[0];
    }

    /* The first percent sign tells whether the parameter is a string. */
    isstring = FALSE;
    msgptr = msgtext;
    while ((ch = *msgptr++) != '\0') {
        if (ch == '%') {
            if (*msgptr == 's')
                isstring = TRUE;
            break;
        }
    }

    if (isstring)
        sprintf(buffer, msgtext, err->msg_parm.s);
    else
        sprintf(buffer, msgtext,
            err->msg_parm.i[0], err->msg_parm.i[1],
            err->msg_parm.i[2], err->msg_parm.i[3],
            err->msg_parm.i[4], err->msg_parm.i[5],
            err->msg_parm.i[6], err->msg_parm.i[7]);
}

/* reset_error_mgr: forgets the errors of the last image. */
void reset_error_mgr(j_common_ptr cinfo)
{
    cinfo->err->num_warnings = 0;
    cinfo->err->msg_code = 0;
}

/* jpeg_std_error: fills in the standard error handling. */
struct jpeg_error_mgr *jpeg_std_error(struct jpeg_error_mgr *err)
{
    err->error_exit = error_exit;
    err->emit_message = emit_message;
    err->output_message = output_message;
    err->format_message = format_message;
    err->reset_error_mgr = reset_error_mgr;

    err->trace_level = 0;
    err->num_warnings = 0;
    err->msg_code = 0;

    err->jpeg_message_table = jpeg_std_message_table;
    err->last_jpeg_message = (int) JMSG_LASTMSGCODE - 1;

    err->addon_message_table = NULL;
    err->first_addon_message = 0;
    err->last_addon_message = 0;

    return err;
}
