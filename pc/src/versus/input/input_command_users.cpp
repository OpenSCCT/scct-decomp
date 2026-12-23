// input_command_users.cpp -- an ordinary caller of the engine's operator delete
void operator delete(void *Ptr);

// Scaffolding for the link, not part of any unit.
void ReleaseInputCommand(void *Command)
{
    ::operator delete(Command);
}
