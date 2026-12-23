// versus_level_exec_layout.h -- classes the level's console commands use
//
// Member names and offsets of the script classes are those the retail packages record; the other
// offsets come from the commands' own code at 0xf6450.
#ifndef VERSUS_LEVEL_EXEC_LAYOUT_H
#define VERSUS_LEVEL_EXEC_LAYOUT_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

enum { INDEX_NONE = -1 };

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

template<class T> class TArray {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
    __forceinline void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// The dynamic string; its members are recorded units of their own.
class FString {
public:
    TCHAR *Data;
    INT    ArrayNum;
    INT    ArrayMax;

    FString(const TCHAR *Text);
    FString(const FString &Other);
    ~FString();
};

enum EName { NAME_None = 0 };

struct FName {
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
};
extern const FVector &GMath_Zero;   // the zero vector

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush() {}
    void Log(const TCHAR *Text);
};
extern FOutputDevice *GNull;

// An output device that keeps what it is given as a string.
class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *Text);
    void Serialize(const TCHAR *Text, INT Event);
};

class FArchive {
public:
    virtual ~FArchive();
};

class FFileManager {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD WriteFlags,
                                       FOutputDevice *Error, INT MaxFileSize);
};
extern FFileManager *GFileManager;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &OnOff);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
UBOOL appSaveStringToFile(const FString &String, const TCHAR *Filename,
                          FFileManager *FileManager);

class UClass;

// Core.Object: 0x28 bytes
class UObject {
public:
    virtual void QueryInterface();

    INT      Index;
    BYTE     unk_8[0x24 - 0x8];
    UClass  *Class;

    inline UBOOL IsA(UClass *SomeBase) const;
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *Name,
                                     UBOOL ExactClass);
    static TArray<UObject *> GObjObjects;
};
#define ANY_PACKAGE ((UObject *)-1)

class UField : public UObject {
public:
    UField *SuperField;
    UField *Next;
};

// One replicated field of a class.
struct FRepRecord {
    UField *Property;
};

class UClass : public UField {
public:
    BYTE               unk_30[0xa0 - 0x30];
    TArray<FRepRecord> ClassReps;

    UClass *GetSuperClass() const { return (UClass *)SuperField; }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// UObject::IsA: whether the object's class is SomeBase or derives from it. No base fits all.
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase)
        return 1;
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

// The object as a T, or 0 when it is not one.
template<class T> T *Cast(UObject *Src)
{
    if (Src && Src->IsA(T::StaticClass()))
        return (T *)Src;
    return 0;
}

// Walks the live objects of one class.
template<class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

template<class T> TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

template<class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
           && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

#define DECLARE_STATIC_CLASS                                     \
    static UClass PrivateStaticClass;                            \
    static UClass *StaticClass() { return &PrivateStaticClass; }

#define DECLARE_PROPERTY_CLASS(Name)   \
    class Name : public UField {       \
    public:                            \
        DECLARE_STATIC_CLASS           \
    };

DECLARE_PROPERTY_CLASS(UFunction)
DECLARE_PROPERTY_CLASS(UProperty)
DECLARE_PROPERTY_CLASS(UBoolProperty)
DECLARE_PROPERTY_CLASS(UByteProperty)
DECLARE_PROPERTY_CLASS(UIntProperty)
DECLARE_PROPERTY_CLASS(UFloatProperty)
DECLARE_PROPERTY_CLASS(UObjectProperty)
DECLARE_PROPERTY_CLASS(UClassProperty)
DECLARE_PROPERTY_CLASS(UNameProperty)
DECLARE_PROPERTY_CLASS(UStrProperty)
DECLARE_PROPERTY_CLASS(UFixedArrayProperty)
DECLARE_PROPERTY_CLASS(UArrayProperty)
DECLARE_PROPERTY_CLASS(UMapProperty)
DECLARE_PROPERTY_CLASS(UStructProperty)
DECLARE_PROPERTY_CLASS(UDelegateProperty)

class UMeshAnimation : public UObject {
public:
    DECLARE_STATIC_CLASS
};

// One polygon of a brush.
struct FPoly {
    BYTE  unk_0[0xe0];
    _WORD NumVertices;
    BYTE  unk_e2[0xe4 - 0xe2];
};

class UPolys : public UObject {
public:
    TArray<FPoly> Element;

    DECLARE_STATIC_CLASS
};

class APawn;
class AController;

// Engine.Actor
class AActor : public UObject {
public:
    BYTE             unk_28[0x80 - 0x28];
    FVector          Location;
    BYTE             unk_8c[0xe0 - 0x8c];
    FRotator         Rotation;
    BYTE             unk_ec[0x108 - 0xec];
    AActor          *Base;
    BYTE             unk_10c[0x1dc - 0x10c];
    TArray<AActor *> Touching;
    BYTE             unk_1e8[0x204 - 0x1e8];
    TArray<AActor *> Attached;
    BYTE             unk_210[0x2f4 - 0x210];
    BITFIELD         unk_2f4 : 6;
    BITFIELD         bSelected : 1;

    DECLARE_STATIC_CLASS
};

class APlayerStart : public AActor {
public:
    DECLARE_STATIC_CLASS
};

class APawn : public AActor {
public:
    BYTE         unk_2f8[0x38c - 0x2f8];
    AController *Controller;

    DECLARE_STATIC_CLASS
};

class AController : public AActor {
public:
    BYTE   unk_2f8[0x2fc - 0x2f8];
    APawn *Pawn;

    DECLARE_STATIC_CLASS
};

// What the level's geometric partition draws itself with; versus_geometric_canvas.h has the slots.
class FGeometricCanvas {
public:
    virtual void VirtualSlot0() = 0;
};

// The canvas whose virtual table is at VA 0x10c03f04. Name invented.
class FLevelGeometricCanvas : public FGeometricCanvas {
public:
    virtual void VirtualSlot0();
};

class FGeometricIndex {
public:
    void Draw(FGeometricCanvas *Canvas, INT bTree, INT bElements);

    BYTE unk_0[0x4];
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

class UNetDriver : public UObject, public FExec {
};

struct FURL {
    FString Protocol;
    FString Host;
    INT     Port;
    FString Map;
};

class ULevel : public UObject {
public:
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bAttachedMove);
    // Whether the actor is of the class at VA 0x10c92420, and the same for an actor that may be
    // missing. Both names are invented.
    UBOOL IsControllerActor(AActor *Actor);
    UBOOL IsController(AActor *Actor)
    {
        if (!Actor)
            return 0;
        return IsControllerActor(Actor);
    }

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;
    BYTE             unk_f0[0xf4 - 0xf0];
    FURL             URL;
    BYTE             unk_11c[0x39e8 - 0x11c];
    FGeometricIndex  GeometricIndex;
    BYTE             unk_39ec[0x4ae4 - 0x39ec];
    UBOOL            bShowLineChecks;           // the last three names are invented
    UBOOL            bShowExtentLineChecks;
    UBOOL            bShowPointChecks;
};

#endif // VERSUS_LEVEL_EXEC_LAYOUT_H
