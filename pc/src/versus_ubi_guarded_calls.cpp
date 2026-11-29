// versus_ubi_guarded_calls.cpp -- three small ubi.com library members that guard or check a
// call of another member

// None of the classes or members is identified; every name here is descriptive and
// invented, and the int types of the arguments and results are not established.
class UbiCheckedPart {
public:
    int unk_method( int unk_a, int unk_b, int unk_c, int unk_d );

    int unk_0;
};

class UbiCheckedPartOwner {
public:
    bool CallReturnsSecond( int unk_a, int unk_b, int unk_c, int unk_d );

    int unk_0;
    int unk_4;
    int unk_8;
    UbiCheckedPart unk_c;
};

// UbiCheckedPartOwner::CallReturnsSecond: calls a member of the object at +0xc with its four
// arguments and says whether the result equals the second.
bool UbiCheckedPartOwner::CallReturnsSecond( int unk_a, int unk_b, int unk_c, int unk_d )
{
    if ( this->unk_c.unk_method( unk_a, unk_b, unk_c, unk_d ) == unk_b ) {
        return true;
    }
    return false;
}

class UbiReadyTarget {
public:
    int unk_method( int unk_a );
};

class UbiReadyGuard {
public:
    int CallWhenReady( int unk_a );

    unsigned char unk_0[0x148];
    bool unk_148;
    unsigned char unk_149[0xb];
    UbiReadyTarget* unk_154;
};

// UbiReadyGuard::CallWhenReady: returns the code 0x8225ffff unless the flag at +0x148 is
// set, and otherwise the result of a member of the object at +0x154.
int UbiReadyGuard::CallWhenReady( int unk_a )
{
    if ( !unk_148 ) {
        return 0x8225ffff;
    }
    return unk_154->unk_method( unk_a );
}

class UbiDistinctTarget {
public:
    int unk_method( int unk_a, int unk_b );
};

class UbiDistinctGuard {
public:
    int CallWhenDistinct( int unk_a, int unk_b );

    unsigned char unk_0[0x24];
    UbiDistinctTarget* unk_24;
    unsigned char unk_28[0x18];
    UbiDistinctTarget* unk_40;
};

// UbiDistinctGuard::CallWhenDistinct: returns 5 when the pointers at +0x24 and +0x40 are
// equal, and otherwise the result of a member of the object at +0x40.
int UbiDistinctGuard::CallWhenDistinct( int unk_a, int unk_b )
{
    if ( unk_24 == unk_40 ) {
        return 5;
    }
    return unk_40->unk_method( unk_a, unk_b );
}
