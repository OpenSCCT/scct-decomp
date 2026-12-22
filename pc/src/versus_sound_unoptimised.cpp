// versus_sound_unoptimised.cpp -- two functions of the sound object compiled without optimisation
//
// USound::PostLoad (0xe5210), vtable slot 8 of USound, and the destructor of the iterator over all
// sounds (0xe51f0). Both keep a frame pointer and spill this.
typedef unsigned long DWORD;
typedef int INT;

class UObject;

template <class T> class TArray {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// Visits every live sound. Its destructor hands the class name, the number of objects and the last
// index to a log call that is empty in this build. The method name is invented.
class FSoundIterator {
public:
    ~FSoundIterator();
    void ReportVisits();

    TArray<UObject *> *Objects;
    INT                Index;
};

class UObject {
public:
    virtual ~UObject();
    virtual void PostLoad();
};

class USound : public UObject {
public:
    virtual void PostLoad();
};

// FSoundIterator::~FSoundIterator
FSoundIterator::~FSoundIterator()
{
    INT Unused;
    ReportVisits();
}

// USound::PostLoad
void USound::PostLoad()
{
    UObject::PostLoad();
}
