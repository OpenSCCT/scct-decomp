// big_number.h -- the big-number arithmetic of the ubi.com online library
//
// The names are invented.

#ifndef CAMPAIGN_UBI_BIG_NUMBER_H
#define CAMPAIGN_UBI_BIG_NUMBER_H

enum {
    DIGIT_BITS = 32,
    HALF_DIGIT_BITS = 16,
    MAX_DIGITS = 33                 // the digits of a modulus and one more
};

#define MAX_DIGIT 0xffffffff
#define MAX_HALF_DIGIT 0xffff
#define LOW_HALF( x ) ( ( x ) & MAX_HALF_DIGIT )
#define HIGH_HALF( x ) ( ( ( x ) >> HALF_DIGIT_BITS ) & MAX_HALF_DIGIT )
#define TO_HIGH_HALF( x ) ( (unsigned long)( x ) << HALF_DIGIT_BITS )

// UbiBigNumber: arithmetic on numbers kept as 32-bit digits, the lowest first. It has no state.
class UbiBigNumber {
public:
    void FromBytes( unsigned long* Output, unsigned int Digits, const unsigned char* Input,
        unsigned int Size );
    void ToBytes( unsigned char* Output, unsigned int Size, const unsigned long* Input,
        unsigned int Digits );
    void Copy( unsigned long* Output, const unsigned long* Input, unsigned int Digits );
    void SetZero( unsigned long* Output, unsigned int Digits );
    void SetPowerOfTwo( unsigned long* Output, unsigned int Bit, unsigned int Digits );
    unsigned long Add( unsigned long* Output, const unsigned long* A, const unsigned long* B,
        unsigned int Digits );
    unsigned long Subtract( unsigned long* Output, const unsigned long* A,
        const unsigned long* B, unsigned int Digits );
    void Multiply( unsigned long* Output, const unsigned long* A, const unsigned long* B,
        unsigned int Digits );
    unsigned long ShiftLeft( unsigned long* Output, const unsigned long* Input,
        unsigned int Bits, unsigned int Digits );
    unsigned long ShiftRight( unsigned long* Output, const unsigned long* Input,
        unsigned int Bits, unsigned int Digits );
    void Divide( unsigned long* Quotient, unsigned long* Remainder, const unsigned long* Input,
        unsigned int InputDigits, const unsigned long* Divisor, unsigned int DivisorDigits );
    void Modulo( unsigned long* Output, const unsigned long* Input, unsigned int InputDigits,
        const unsigned long* Modulus, unsigned int Digits );
    void MultiplyModulo( unsigned long* Output, const unsigned long* A, const unsigned long* B,
        const unsigned long* Modulus, unsigned int Digits );
    void PowerModulo( unsigned long* Output, const unsigned long* Base,
        const unsigned long* Exponent, unsigned int ExponentDigits,
        const unsigned long* Modulus, unsigned int Digits );
    void InverseModulo( unsigned long* Output, const unsigned long* Input,
        const unsigned long* Modulus, unsigned int Digits );
    void GreatestCommonDivisor( unsigned long* Output, const unsigned long* A,
        const unsigned long* B, unsigned int Digits );
    int Compare( const unsigned long* A, const unsigned long* B, unsigned int Digits );
    int IsZero( const unsigned long* Input, unsigned int Digits );
    unsigned int CountBits( const unsigned long* Input, unsigned int Digits );
    unsigned int CountDigits( const unsigned long* Input, unsigned int Digits );

    // SetDigit: gives a number a value of one digit.
    void SetDigit( unsigned long* Output, unsigned long Digit, unsigned int Digits )
    {
        SetZero( Output, Digits );
        Output[0] = Digit;
    }

    int IsEqual( const unsigned long* A, const unsigned long* B, unsigned int Digits )
    {
        return Compare( A, B, Digits ) == 0;
    }

    int IsEven( const unsigned long* Input, unsigned int Digits )
    {
        return Digits == 0 || !( Input[0] & 1 );
    }

private:
    unsigned long AddMultiple( unsigned long* Output, const unsigned long* A,
        unsigned long Factor, const unsigned long* B, unsigned int Digits );
    unsigned long SubtractMultiple( unsigned long* Output, const unsigned long* A,
        unsigned long Factor, const unsigned long* B, unsigned int Digits );
    unsigned int CountDigitBits( unsigned long Digit );
    void MultiplyDigits( unsigned long Product[2], unsigned long A, unsigned long B );
    void DivideDigits( unsigned long* Quotient, const unsigned long Input[2],
        unsigned long Divisor );
};

#endif
