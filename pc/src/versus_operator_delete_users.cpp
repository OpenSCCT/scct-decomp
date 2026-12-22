// versus_operator_delete_users.cpp -- an ordinary caller of operator delete, as context
//
// Compiled without /GL. Retail calls the global operator delete (0x150880) from ordinary objects
// too, so the exception clean-up of the /GL functions passes the memory on the stack.
void FreeStorage(void *Storage)
{
    operator delete(Storage);
}
