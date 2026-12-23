// versus_core_feedback_context.h -- FFeedbackContext, the device that can also ask and show progress
#ifndef VERSUS_CORE_FEEDBACK_CONTEXT_H
#define VERSUS_CORE_FEEDBACK_CONTEXT_H

#include "versus_core_output_device.h"

// In the order of the table that the progress window fills in.
class FFeedbackContext : public FOutputDevice {
public:
    virtual UBOOL __cdecl YesNof(const TCHAR *Format, ...);
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL bStatusWindow);
    virtual void EndSlowTask();
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);
};

extern FFeedbackContext *GWarn;     // warnings, questions and progress

#endif // VERSUS_CORE_FEEDBACK_CONTEXT_H
