// versus_exec_hook_users.cpp -- an ordinary caller of the text device's destructor, as context
//
// Compiled without /GL. Retail calls this destructor from ordinary code too, which holds it to
// the member convention. Never a unit of its own.
class FStringOutputDevice {
public:
    ~FStringOutputDevice();
};

void DestroyText(FStringOutputDevice *Text)
{
    Text->~FStringOutputDevice();
}
