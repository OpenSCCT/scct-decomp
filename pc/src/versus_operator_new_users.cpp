// versus_operator_new_users.cpp -- an ordinary caller of the engine's operator new, as link context
//
// The ubi.com library, which was built without link-time code generation, allocates through the
// engine's operator new (0x42e0), for instance at 0x23ab00. Compiled without /GL, this caller holds
// it to the ordinary convention in the same way.
void *AllocateNode(unsigned int Size)
{
    return ::operator new(Size);
}
