// versus_input_command_users.cpp -- an ordinary caller of the release function of input commands
//
// Compiled without link-time code generation. Retail's operator delete has many such callers, so
// it takes its argument on the stack where the clean-up of the binding parser calls it.

// FAKEMATCH: the original is the global operator delete at 0x150880. versus_input_bindings.h
// declares the pair that input commands use as members of the class.
class FInputCommand {
public:
    static void operator delete(void *Ptr);
};

// Scaffolding for the link, not part of any unit.
void ReleaseInputCommand(void *Command)
{
    FInputCommand::operator delete(Command);
}
