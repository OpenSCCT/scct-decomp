// versus_archive_pointer_bytes.cpp -- slot 3 of the archive base class
typedef int INT;
typedef unsigned long DWORD;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Num);
    virtual void Virtual2();
    virtual void Virtual3(void *&Data, DWORD Max);
};

// guess: archives the four bytes a pointer names. The maximum is not used.
void FArchive::Virtual3(void *&Data, DWORD Max)
{
    Serialize(Data, 4);
}
