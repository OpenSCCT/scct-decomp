/* vector_copies.c -- the copy loops of std::vector for plain records of 4, 8 and 32 bytes, as C
   stand-ins. The number at the end of a name is the size of the record or the place in the program. */
#include "../../record_copy.h"

struct Record4 { unsigned int data[1]; };
struct Record8 { unsigned int data[2]; };
struct Record32 { unsigned int data[8]; };

ASSIGN_RANGE(r2b7f70, Record32)
ASSIGN_RANGE(r29f640, Record8)
ASSIGN_RANGE(r2afdc0, Record4)

CONSTRUCT_COPIES(Record8, Record8)
CONSTRUCT_RANGE(Record8, Record8)
CONSTRUCT_COPIES(Record4, Record4)
CONSTRUCT_RANGE(Record4, Record4)
CONSTRUCT_COPIES(Record32, Record32)
CONSTRUCT_RANGE(Record32, Record32)
