// versus_counted_object_release.cpp -- dropping one reference to a counted object (Versus 0x14c050).

typedef unsigned int UINT;

// Class name invented: only its virtual destructor and its counter are known.
class FCountedObject
{
public:
    virtual ~FCountedObject();

    UINT RefCount; // 0x4

    void Release();
};

// FCountedObject::Release -- deletes the object with its last reference. Name invented.
void FCountedObject::Release()
{
    if (RefCount <= 1)
        delete this;
    else
        RefCount--;
}
