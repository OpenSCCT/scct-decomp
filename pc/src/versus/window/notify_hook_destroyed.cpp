// notify_hook_destroyed.cpp -- a hook forgets the window it follows

class FNotifyHook_7360 {
public:
    virtual void NotifyDestroy(void *Source);

    void *Followed;
};

// guess: slot 0, called when a window closes
void FNotifyHook_7360::NotifyDestroy(void *Source)
{
    if (Source == Followed)
        Followed = 0;
}
