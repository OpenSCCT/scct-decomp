// versus_state_serialize.cpp -- a script state's fields, stored after its structure's

typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned __int64 QWORD;
typedef int INT;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Length);

    friend FArchive &operator<<(FArchive &Ar, QWORD &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, DWORD &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, WORD &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
};

class UStruct {
public:
    virtual void Serialize(FArchive &Ar);

    INT unk_4[25];
};

class UState : public UStruct {
public:
    virtual void Serialize(FArchive &Ar);

    QWORD ProbeMask;
    QWORD IgnoreMask;
    DWORD StateFlags;
    WORD LabelTableOffset;
};

// UState::Serialize
void UState::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);
    Ar << ProbeMask << IgnoreMask << LabelTableOffset << StateFlags;
}
