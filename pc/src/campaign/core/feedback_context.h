// feedback_context.h -- FFeedbackContext, the output device that can also ask the user
#ifndef CAMPAIGN_CORE_FEEDBACK_CONTEXT_H
#define CAMPAIGN_CORE_FEEDBACK_CONTEXT_H

#include "output_device.h"

class FFeedbackContext : public FOutputDevice {
public:
    virtual UBOOL __cdecl YesNof(const TCHAR *Format, ...);                                     // 1, unproved
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL bStatusWindow);                         // 2, unproved
    virtual void EndSlowTask();                                                                 // 3, unproved
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);  // 4, unproved
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    // 9: adds a line to the editor's list of faults in the map. The name and the first two parameters are open.
    virtual void AddMapWarning(INT Kind, UObject *Object, const TCHAR *Text);
};

extern FFeedbackContext *GWarn;     // 0x11230558: warnings, questions and progress

#endif // CAMPAIGN_CORE_FEEDBACK_CONTEXT_H
