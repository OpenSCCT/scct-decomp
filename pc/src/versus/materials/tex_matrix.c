/* tex_matrix.c -- UTexMatrix::GetMatrix, a texture modifier whose matrix is a plain member */

struct UTexMatrix;
/* FAKEMATCH: the original passes the time as a stack argument; this one-member struct only steers
   that stack slot. */
struct TimeArgument { float seconds; };

/* UTexMatrix::GetMatrix */
void *__fastcall UTexMatrix_GetMatrix(struct UTexMatrix *self, struct TimeArgument time)
{
    return (unsigned char *)self + 0x58;
}
