// versus_ubi_tagged_forward.cpp -- members that pass their arguments on with a constant

// The classes and members are not identified; every name here is descriptive and invented,
// and the int types of the arguments are not established.
class UbiTaggedTarget {
public:
    void unk_method( int unk_a, int unk_b, int unk_c, int unk_d, int Tag );
};

class UbiTaggedSource {
public:
    void ForwardWithOne( int unk_a, int unk_b, int unk_c, int unk_d );
    void ForwardWithTwo( int unk_a, int unk_b, int unk_c, int unk_d );

    int unk_0;
    int unk_4;
    UbiTaggedTarget* Target;
};

// UbiTaggedSource::ForwardWithOne: calls the member of the object at +8 with a fifth
// argument of 1.
void UbiTaggedSource::ForwardWithOne( int unk_a, int unk_b, int unk_c, int unk_d )
{
    Target->unk_method( unk_a, unk_b, unk_c, unk_d, 1 );
}

// UbiTaggedSource::ForwardWithTwo: calls the member of the object at +8 with a fifth
// argument of 2.
void UbiTaggedSource::ForwardWithTwo( int unk_a, int unk_b, int unk_c, int unk_d )
{
    Target->unk_method( unk_a, unk_b, unk_c, unk_d, 2 );
}
