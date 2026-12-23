// operator_delete_users.cpp -- an ordinary caller of operator delete, as context
//
// Never a unit. Most of retail's objects call the copy of operator delete with its argument on the
// stack, and so does the clean-up of a failed constructor.

// Scaffolding for the link, not part of the units.
void ReleaseBlock(void *Block)
{
    ::operator delete(Block);
}
