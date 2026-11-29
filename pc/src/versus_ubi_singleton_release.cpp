// versus_ubi_singleton_release.cpp -- release of the ubi.com library's shared instances

// A shared instance: a polymorphic object reached through one global pointer. The copies
// in the image name different instances, none identified; the class and function names
// are descriptive and invented.
class UbiSharedInstance {
public:
    virtual ~UbiSharedInstance();
    virtual void unk_vf1();
    virtual void unk_vf2( int Value );

    int unk_4;
    int unk_8;
};

extern UbiSharedInstance* GUbiSharedInstance;

// UbiDestroySharedInstance: deletes the shared instance if there is one.
void UbiDestroySharedInstance()
{
    if ( GUbiSharedInstance != 0 ) {
        delete GUbiSharedInstance;
        GUbiSharedInstance = 0;
    }
}

// UbiReleaseSharedInstance: hands its argument to the instance's third virtual function
// and deletes the instance once the value at +8 is zero.
// guess: the value at +8 counts the users of the instance.
void __stdcall UbiReleaseSharedInstance( int Value )
{
    if ( GUbiSharedInstance != 0 ) {
        GUbiSharedInstance->unk_vf2( Value );
        if ( GUbiSharedInstance->unk_8 == 0 ) {
            delete GUbiSharedInstance;
            GUbiSharedInstance = 0;
        }
    }
}
