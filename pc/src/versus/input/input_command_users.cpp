// input_command_users.cpp -- an ordinary caller of the release function of input commands

// FAKEMATCH: the original is the global operator delete at 0x150880. input/input_bindings.h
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
