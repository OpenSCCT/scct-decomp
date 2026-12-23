// operator_new_users.cpp -- an ordinary caller of the engine's operator new, as link context
void *AllocateNode(unsigned int Size)
{
    return ::operator new(Size);
}
