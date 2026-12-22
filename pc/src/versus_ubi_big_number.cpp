// versus_ubi_big_number.cpp -- the big-number arithmetic of the ubi.com online library

#include "versus_ubi_big_number.h"

// UbiBigNumber::FromBytes: reads a number written highest byte first.
void UbiBigNumber::FromBytes( unsigned long* Output, unsigned int Digits,
    const unsigned char* Input, unsigned int Size )
{
    unsigned long Digit;
    unsigned int i;
    unsigned int Shift;
    int Position;

    for ( i = 0, Position = Size - 1; i < Digits && Position >= 0; i++ ) {
        Digit = 0;
        for ( Shift = 0; Position >= 0 && Shift < DIGIT_BITS; Position--, Shift += 8 ) {
            Digit |= (unsigned long)Input[Position] << Shift;
        }
        Output[i] = Digit;
    }
    for ( ; i < Digits; i++ ) {
        Output[i] = 0;
    }
}

// UbiBigNumber::ToBytes: writes a number highest byte first.
void UbiBigNumber::ToBytes( unsigned char* Output, unsigned int Size,
    const unsigned long* Input, unsigned int Digits )
{
    unsigned long Digit;
    unsigned int i;
    unsigned int Shift;
    int Position;

    for ( i = 0, Position = Size - 1; i < Digits && Position >= 0; i++ ) {
        Digit = Input[i];
        for ( Shift = 0; Position >= 0 && Shift < DIGIT_BITS; Position--, Shift += 8 ) {
            Output[Position] = (unsigned char)( Digit >> Shift );
        }
    }
    for ( ; Position >= 0; Position-- ) {
        Output[Position] = 0;
    }
}

// UbiBigNumber::Copy
void UbiBigNumber::Copy( unsigned long* Output, const unsigned long* Input, unsigned int Digits )
{
    for ( unsigned int i = 0; i < Digits; i++ ) {
        Output[i] = Input[i];
    }
}

// UbiBigNumber::SetZero
void UbiBigNumber::SetZero( unsigned long* Output, unsigned int Digits )
{
    for ( unsigned int i = 0; i < Digits; i++ ) {
        Output[i] = 0;
    }
}

// UbiBigNumber::SetPowerOfTwo
void UbiBigNumber::SetPowerOfTwo( unsigned long* Output, unsigned int Bit, unsigned int Digits )
{
    SetZero( Output, Digits );
    if ( Bit >= Digits * DIGIT_BITS ) {
        return;
    }
    Output[Bit / DIGIT_BITS] = (unsigned long)1 << ( Bit % DIGIT_BITS );
}

// UbiBigNumber::Add: returns the carry.
unsigned long UbiBigNumber::Add( unsigned long* Output, const unsigned long* A,
    const unsigned long* B, unsigned int Digits )
{
    unsigned long Sum;
    unsigned long Carry = 0;

    for ( unsigned int i = 0; i < Digits; i++ ) {
        if ( ( Sum = A[i] + Carry ) < Carry ) {
            Sum = B[i];
        } else if ( ( Sum += B[i] ) < B[i] ) {
            Carry = 1;
        } else {
            Carry = 0;
        }
        Output[i] = Sum;
    }
    return Carry;
}

// UbiBigNumber::Subtract: returns the borrow.
unsigned long UbiBigNumber::Subtract( unsigned long* Output, const unsigned long* A,
    const unsigned long* B, unsigned int Digits )
{
    unsigned long Difference;
    unsigned long Borrow = 0;

    for ( unsigned int i = 0; i < Digits; i++ ) {
        if ( ( Difference = A[i] - Borrow ) > MAX_DIGIT - Borrow ) {
            Difference = MAX_DIGIT - B[i];
        } else if ( ( Difference -= B[i] ) > MAX_DIGIT - B[i] ) {
            Borrow = 1;
        } else {
            Borrow = 0;
        }
        Output[i] = Difference;
    }
    return Borrow;
}

// UbiBigNumber::Multiply: the product has twice as many digits.
void UbiBigNumber::Multiply( unsigned long* Output, const unsigned long* A,
    const unsigned long* B, unsigned int Digits )
{
    unsigned long Product[2 * MAX_DIGITS];
    unsigned int DigitsA;
    unsigned int DigitsB;

    SetZero( Product, 2 * Digits );
    DigitsA = CountDigits( A, Digits );
    DigitsB = CountDigits( B, Digits );
    for ( unsigned int i = 0; i < DigitsA; i++ ) {
        Product[i + DigitsB] += AddMultiple( &Product[i], &Product[i], A[i], B, DigitsB );
    }
    Copy( Output, Product, 2 * Digits );
}

// UbiBigNumber::ShiftLeft: returns the bits shifted out.
unsigned long UbiBigNumber::ShiftLeft( unsigned long* Output, const unsigned long* Input,
    unsigned int Bits, unsigned int Digits )
{
    unsigned long Digit;
    unsigned long Carry;
    unsigned int CarryShift;

    if ( Bits >= DIGIT_BITS ) {
        return 0;
    }
    CarryShift = DIGIT_BITS - Bits;
    Carry = 0;
    for ( unsigned int i = 0; i < Digits; i++ ) {
        Digit = Input[i];
        Output[i] = ( Digit << Bits ) | Carry;
        Carry = Bits ? ( Digit >> CarryShift ) : 0;
    }
    return Carry;
}

// UbiBigNumber::ShiftRight: returns the bits shifted out.
unsigned long UbiBigNumber::ShiftRight( unsigned long* Output, const unsigned long* Input,
    unsigned int Bits, unsigned int Digits )
{
    unsigned long Digit;
    unsigned long Carry;
    unsigned int CarryShift;

    if ( Bits >= DIGIT_BITS ) {
        return 0;
    }
    CarryShift = DIGIT_BITS - Bits;
    Carry = 0;
    for ( int i = Digits - 1; i >= 0; i-- ) {
        Digit = Input[i];
        Output[i] = ( Digit >> Bits ) | Carry;
        Carry = Bits ? ( Digit << CarryShift ) : 0;
    }
    return Carry;
}

// UbiBigNumber::Divide
void UbiBigNumber::Divide( unsigned long* Quotient, unsigned long* Remainder,
    const unsigned long* Input, unsigned int InputDigits, const unsigned long* Divisor,
    unsigned int DivisorDigits )
{
    unsigned long Digit;
    unsigned long Work[2 * MAX_DIGITS + 1];
    unsigned long Scaled[MAX_DIGITS];
    unsigned long Top;
    int i;
    unsigned int Digits;
    unsigned int Shift;

    Digits = CountDigits( Divisor, DivisorDigits );
    if ( Digits == 0 ) {
        return;
    }
    Shift = DIGIT_BITS - CountDigitBits( Divisor[Digits - 1] );
    SetZero( Work, Digits );
    Work[InputDigits] = ShiftLeft( Work, Input, Shift, InputDigits );
    ShiftLeft( Scaled, Divisor, Shift, Digits );
    Top = Scaled[Digits - 1];
    SetZero( Quotient, InputDigits );
    for ( i = InputDigits - Digits; i >= 0; i-- ) {
        if ( Top == MAX_DIGIT ) {
            Digit = Work[i + Digits];
        } else {
            DivideDigits( &Digit, &Work[i + Digits - 1], Top + 1 );
        }
        Work[i + Digits] -= SubtractMultiple( &Work[i], &Work[i], Digit, Scaled, Digits );
        while ( Work[i + Digits] || Compare( &Work[i], Scaled, Digits ) >= 0 ) {
            Digit++;
            Work[i + Digits] -= Subtract( &Work[i], &Work[i], Scaled, Digits );
        }
        Quotient[i] = Digit;
    }
    SetZero( Remainder, DivisorDigits );
    ShiftRight( Remainder, Work, Shift, Digits );
}

// UbiBigNumber::Modulo
void UbiBigNumber::Modulo( unsigned long* Output, const unsigned long* Input,
    unsigned int InputDigits, const unsigned long* Modulus, unsigned int Digits )
{
    unsigned long Quotient[2 * MAX_DIGITS];

    Divide( Quotient, Output, Input, InputDigits, Modulus, Digits );
}

// UbiBigNumber::MultiplyModulo
void UbiBigNumber::MultiplyModulo( unsigned long* Output, const unsigned long* A,
    const unsigned long* B, const unsigned long* Modulus, unsigned int Digits )
{
    unsigned long Product[2 * MAX_DIGITS];

    Multiply( Product, A, B, Digits );
    Modulo( Output, Product, 2 * Digits, Modulus, Digits );
}

// UbiBigNumber::PowerModulo: takes the exponent two bits at a time.
void UbiBigNumber::PowerModulo( unsigned long* Output, const unsigned long* Base,
    const unsigned long* Exponent, unsigned int ExponentDigits, const unsigned long* Modulus,
    unsigned int Digits )
{
    unsigned long Powers[3][MAX_DIGITS];
    unsigned long Digit;
    unsigned long Result[MAX_DIGITS];
    int i;
    unsigned int Bits;
    unsigned int j;
    unsigned int Pair;

    Copy( Powers[0], Base, Digits );
    MultiplyModulo( Powers[1], Powers[0], Base, Modulus, Digits );
    MultiplyModulo( Powers[2], Powers[1], Base, Modulus, Digits );
    SetDigit( Result, 1, Digits );
    ExponentDigits = CountDigits( Exponent, ExponentDigits );
    for ( i = ExponentDigits - 1; i >= 0; i-- ) {
        Digit = Exponent[i];
        Bits = DIGIT_BITS;
        if ( i == (int)( ExponentDigits - 1 ) ) {
            while ( !( Digit >> ( DIGIT_BITS - 2 ) ) ) {
                Digit <<= 2;
                Bits -= 2;
            }
        }
        for ( j = 0; j < Bits; j += 2, Digit <<= 2 ) {
            MultiplyModulo( Result, Result, Result, Modulus, Digits );
            MultiplyModulo( Result, Result, Result, Modulus, Digits );
            if ( ( Pair = Digit >> ( DIGIT_BITS - 2 ) ) != 0 ) {
                MultiplyModulo( Result, Result, Powers[Pair - 1], Modulus, Digits );
            }
        }
    }
    Copy( Output, Result, Digits );
}

// UbiBigNumber::InverseModulo
void UbiBigNumber::InverseModulo( unsigned long* Output, const unsigned long* Input,
    const unsigned long* Modulus, unsigned int Digits )
{
    unsigned long Quotient[MAX_DIGITS];
    unsigned long Factor1[MAX_DIGITS];
    unsigned long Factor3[MAX_DIGITS];
    unsigned long Next1[MAX_DIGITS];
    unsigned long Next3[MAX_DIGITS];
    unsigned long Value1[MAX_DIGITS];
    unsigned long Value3[MAX_DIGITS];
    unsigned long Product[2 * MAX_DIGITS];
    int Sign;

    SetDigit( Factor1, 1, Digits );
    SetZero( Value1, Digits );
    Copy( Factor3, Input, Digits );
    Copy( Value3, Modulus, Digits );
    Sign = 1;
    while ( !IsZero( Value3, Digits ) ) {
        Divide( Quotient, Next3, Factor3, Digits, Value3, Digits );
        Multiply( Product, Quotient, Value1, Digits );
        Add( Next1, Factor1, Product, Digits );
        Copy( Factor1, Value1, Digits );
        Copy( Value1, Next1, Digits );
        Copy( Factor3, Value3, Digits );
        Copy( Value3, Next3, Digits );
        Sign = -Sign;
    }
    if ( Sign < 0 ) {
        Subtract( Output, Modulus, Factor1, Digits );
    } else {
        Copy( Output, Factor1, Digits );
    }
}

// UbiBigNumber::GreatestCommonDivisor
void UbiBigNumber::GreatestCommonDivisor( unsigned long* Output, const unsigned long* A,
    const unsigned long* B, unsigned int Digits )
{
    unsigned long Next[MAX_DIGITS];
    unsigned long Larger[MAX_DIGITS];
    unsigned long Smaller[MAX_DIGITS];

    Copy( Larger, A, Digits );
    Copy( Smaller, B, Digits );
    while ( !IsZero( Smaller, Digits ) ) {
        Modulo( Next, Larger, Digits, Smaller, Digits );
        Copy( Larger, Smaller, Digits );
        Copy( Smaller, Next, Digits );
    }
    Copy( Output, Larger, Digits );
}

// UbiBigNumber::Compare: returns 1, 0 or -1.
int UbiBigNumber::Compare( const unsigned long* A, const unsigned long* B, unsigned int Digits )
{
    for ( int i = Digits - 1; i >= 0; i-- ) {
        if ( A[i] > B[i] ) {
            return 1;
        }
        if ( A[i] < B[i] ) {
            return -1;
        }
    }
    return 0;
}

// UbiBigNumber::IsZero
int UbiBigNumber::IsZero( const unsigned long* Input, unsigned int Digits )
{
    for ( unsigned int i = 0; i < Digits; i++ ) {
        if ( Input[i] ) {
            return 0;
        }
    }
    return 1;
}

// UbiBigNumber::CountDigits: the digits up to the highest that is not zero.
unsigned int UbiBigNumber::CountDigits( const unsigned long* Input, unsigned int Digits )
{
    int i;

    for ( i = Digits - 1; i >= 0; i-- ) {
        if ( Input[i] ) {
            break;
        }
    }
    return i + 1;
}

// UbiBigNumber::AddMultiple: Output = A + Factor * B. Returns the carry.
unsigned long UbiBigNumber::AddMultiple( unsigned long* Output, const unsigned long* A,
    unsigned long Factor, const unsigned long* B, unsigned int Digits )
{
    unsigned long Carry;
    unsigned long Product[2];

    if ( Factor == 0 ) {
        return 0;
    }
    Carry = 0;
    for ( unsigned int i = 0; i < Digits; i++ ) {
        MultiplyDigits( Product, Factor, B[i] );
        if ( ( Output[i] = A[i] + Carry ) < Carry ) {
            Carry = 1;
        } else {
            Carry = 0;
        }
        if ( ( Output[i] += Product[0] ) < Product[0] ) {
            Carry++;
        }
        Carry += Product[1];
    }
    return Carry;
}

// UbiBigNumber::SubtractMultiple: Output = A - Factor * B. Returns the borrow.
unsigned long UbiBigNumber::SubtractMultiple( unsigned long* Output, const unsigned long* A,
    unsigned long Factor, const unsigned long* B, unsigned int Digits )
{
    unsigned long Borrow;
    unsigned long Product[2];

    if ( Factor == 0 ) {
        return 0;
    }
    Borrow = 0;
    for ( unsigned int i = 0; i < Digits; i++ ) {
        MultiplyDigits( Product, Factor, B[i] );
        if ( ( Output[i] = A[i] - Borrow ) > MAX_DIGIT - Borrow ) {
            Borrow = 1;
        } else {
            Borrow = 0;
        }
        if ( ( Output[i] -= Product[0] ) > MAX_DIGIT - Product[0] ) {
            Borrow++;
        }
        Borrow += Product[1];
    }
    return Borrow;
}

// UbiBigNumber::CountDigitBits: the bits up to the highest that is set.
unsigned int UbiBigNumber::CountDigitBits( unsigned long Digit )
{
    unsigned int i;

    for ( i = 0; i < DIGIT_BITS; i++, Digit >>= 1 ) {
        if ( Digit == 0 ) {
            break;
        }
    }
    return i;
}

// UbiBigNumber::MultiplyDigits
void UbiBigNumber::MultiplyDigits( unsigned long Product[2], unsigned long A, unsigned long B )
{
    unsigned long Middle;
    unsigned long Middle2;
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
    if ( ( Product[0] += TO_HIGH_HALF( Middle ) ) < TO_HIGH_HALF( Middle ) ) {
        Product[1]++;
    }
    Product[1] += HIGH_HALF( Middle );
}

// UbiBigNumber::DivideDigits: divides two digits by one, half a digit at a time.
void UbiBigNumber::DivideDigits( unsigned long* Quotient, const unsigned long Input[2],
    unsigned long Divisor )
{
    unsigned long Rest[2];
    unsigned long LowPart;
    unsigned long HighPart;
    unsigned short QuotientHigh;
    unsigned short QuotientLow;
    unsigned short DivisorHigh = (unsigned short)HIGH_HALF( Divisor );
    unsigned short DivisorLow = (unsigned short)LOW_HALF( Divisor );

    Rest[0] = Input[0];
    Rest[1] = Input[1];

    if ( DivisorHigh == MAX_HALF_DIGIT ) {
        QuotientHigh = (unsigned short)HIGH_HALF( Rest[1] );
    } else {
        QuotientHigh = (unsigned short)( Rest[1] / ( DivisorHigh + 1 ) );
    }
    LowPart = (unsigned long)QuotientHigh * DivisorLow;
    HighPart = (unsigned long)QuotientHigh * DivisorHigh;
    if ( ( Rest[0] -= TO_HIGH_HALF( LowPart ) ) > MAX_DIGIT - TO_HIGH_HALF( LowPart ) ) {
        Rest[1]--;
    }
    Rest[1] -= HIGH_HALF( LowPart );
    Rest[1] -= HighPart;
    while ( Rest[1] > DivisorHigh
        || ( Rest[1] == DivisorHigh && Rest[0] >= TO_HIGH_HALF( DivisorLow ) ) ) {
        if ( ( Rest[0] -= TO_HIGH_HALF( DivisorLow ) ) > MAX_DIGIT - TO_HIGH_HALF( DivisorLow ) ) {
            Rest[1]--;
        }
        Rest[1] -= DivisorHigh;
        QuotientHigh++;
    }

    if ( DivisorHigh == MAX_HALF_DIGIT ) {
        QuotientLow = (unsigned short)LOW_HALF( Rest[1] );
    } else {
        QuotientLow = (unsigned short)(
            ( TO_HIGH_HALF( Rest[1] ) + HIGH_HALF( Rest[0] ) ) / ( DivisorHigh + 1 ) );
    }
    LowPart = (unsigned long)QuotientLow * DivisorLow;
    HighPart = (unsigned long)QuotientLow * DivisorHigh;
    if ( ( Rest[0] -= LowPart ) > MAX_DIGIT - LowPart ) {
        Rest[1]--;
    }
    if ( ( Rest[0] -= TO_HIGH_HALF( HighPart ) ) > MAX_DIGIT - TO_HIGH_HALF( HighPart ) ) {
        Rest[1]--;
    }
    Rest[1] -= HIGH_HALF( HighPart );
    while ( Rest[1] > 0 || ( Rest[1] == 0 && Rest[0] >= Divisor ) ) {
        if ( ( Rest[0] -= Divisor ) > MAX_DIGIT - Divisor ) {
            Rest[1]--;
        }
        QuotientLow++;
    }
    *Quotient = TO_HIGH_HALF( QuotientHigh ) + QuotientLow;
}
