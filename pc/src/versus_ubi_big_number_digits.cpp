// versus_ubi_big_number_digits.cpp -- the product of two digits of a big number

#include "versus_ubi_big_number.h"

// UbiBigNumber::MultiplyDigits
void UbiBigNumber::MultiplyDigits( unsigned long Product[2], unsigned long A, unsigned long B )
{
    unsigned long Middle;
    unsigned long Middle2;
    unsigned long Carried;
    unsigned short HighA = (unsigned short)HIGH_HALF( A );
    unsigned short LowA = (unsigned short)LOW_HALF( A );
    unsigned short HighB = (unsigned short)HIGH_HALF( B );
    unsigned short LowB = (unsigned short)LOW_HALF( B );

    Product[0] = (unsigned long)LowA * LowB;
    Middle = (unsigned long)LowA * HighB;
    Middle2 = (unsigned long)HighA * LowB;
    Product[1] = (unsigned long)HighA * HighB;
    if ( ( Middle += Middle2 ) < Middle2 ) {
        Product[1] += TO_HIGH_HALF( 1 );
    }
    Carried = TO_HIGH_HALF( Middle );
    Product[0] += Carried;
    if ( Product[0] < Carried ) {
        Product[1]++;
    }
    Product[1] += HIGH_HALF( Middle );
}
