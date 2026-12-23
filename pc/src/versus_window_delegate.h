// versus_window_delegate.h -- a call back to a method of a window
#ifndef VERSUS_WINDOW_DELEGATE_H
#define VERSUS_WINDOW_DELEGATE_H

// The object whose methods a delegate can call.
class FCommandTarget {
public:
    virtual void Unused();
};

typedef void (FCommandTarget::*TDelegate)();

class FDelegate {
public:
    FCommandTarget *TargetObject;
    TDelegate TargetInvoke;

    FDelegate(FCommandTarget *InTargetObject = 0, TDelegate InTargetInvoke = 0)
        : TargetObject(InTargetObject), TargetInvoke(InTargetInvoke) {}
    virtual void operator()() { if (TargetObject) (TargetObject->*TargetInvoke)(); }
};

#endif
