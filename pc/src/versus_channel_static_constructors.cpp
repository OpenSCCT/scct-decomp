// versus_channel_static_constructors.cpp -- registering the network channel classes by type
//
// The channel type numbers are the array indices; the names of the enumerators are descriptive.
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef int INT;

enum EChannelType {
    CHTYPE_Control = 1,
    CHTYPE_Actor = 2
};

template <class T> class TArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }

private:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UClass;

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;
};

class UClass : public UObject {
public:
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }

    BYTE unk_28[0xac - 0x28];
    TArray<BYTE> Defaults;
};

class UChannel : public UObject {
public:
    BYTE unk_28[0x54 - 0x28];
    _WORD ChType;
};

class UActorChannel : public UChannel {
public:
    void StaticConstructor();
    static UClass PrivateStaticClass;
};

class UControlChannel : public UChannel {
public:
    void StaticConstructor();
    static UClass PrivateStaticClass;
};

extern UClass *ChannelClasses[];    // by channel type

template <class T> T *GetDefault()
{
    return (T *)T::PrivateStaticClass.GetDefaultObject();
}

// UActorChannel::StaticConstructor
void UActorChannel::StaticConstructor()
{
    ChannelClasses[CHTYPE_Actor] = Class;
    GetDefault<UActorChannel>()->ChType = CHTYPE_Actor;
}

// UControlChannel::StaticConstructor
void UControlChannel::StaticConstructor()
{
    ChannelClasses[CHTYPE_Control] = Class;
    GetDefault<UControlChannel>()->ChType = CHTYPE_Control;
}
