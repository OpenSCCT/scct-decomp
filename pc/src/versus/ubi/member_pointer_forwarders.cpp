// member_pointer_forwarders.cpp -- a virtual function of the sound subsystem that no header
// declares yet
//
// Every class and member name here is an invented placeholder. The function stands in the table
// of UUNIAudioSubsystem and calls what sets the bit rate of the voice chat.

class UnkTarget_10b08ff0
{
public:
    void UnkTarget();
};

class UnkType_10b084c0
{
public:
    unsigned char unk_0[0x150];
    UnkTarget_10b08ff0* unk_150;

    void Unk_10b084c0();
};

// UnkType_10b084c0::Unk_10b084c0: calls the method at VA 0x10b08ff0 on the object at +0x150.
void UnkType_10b084c0::Unk_10b084c0()
{
    unk_150->UnkTarget();
}
