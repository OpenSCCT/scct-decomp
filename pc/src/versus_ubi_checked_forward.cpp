// versus_ubi_checked_forward.cpp -- null-checked call of a ubi.com library object's member

// The copies in the image name different classes and members, none identified; every name
// here is descriptive and invented.
class UbiForwardTarget {
public:
    int unk_method( int unk_a, int unk_b, int unk_c );
};

// UbiCheckedForward: passes three arguments on to a member of the object, or returns zero
// when there is no object.
int __stdcall UbiCheckedForward( UbiForwardTarget* Target, int unk_a, int unk_b, int unk_c )
{
    if ( Target != 0 ) {
        return Target->unk_method( unk_a, unk_b, unk_c );
    }
    return 0;
}
