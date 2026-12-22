// versus_d3d_texture_upload_users.cpp -- ordinary callers of the allocation functions

// Scaffolding for the link, not part of the unit.
void *UseOperatorNew(unsigned int Size)
{
    return operator new(Size);
}
