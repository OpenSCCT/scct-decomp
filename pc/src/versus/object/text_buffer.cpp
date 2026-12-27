// text_buffer.cpp -- constructors and destructors of text buffers and factories

#include "class_core.h"
#include "../core/memory_operators.h"
#include "object_flags.h"
#include "object_destroy.h"

// Core.Factory: makes objects from files or text. Member names are invented.
class UFactory : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
virtual ~UFactory();

    void ConditionalDestroy()
    {
        if (Index != -1 && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags &= ~RF_DebugDestroy;
            ObjectFlags |= RF_Destroyed;
            Destroy();
        }
    }

    UClass *SupportedClass;
    UClass *ContextClass;
    FString Description;
    FString InContextCommand;
    FString OutOfContextCommand;
    TArray<FString> Formats;
};

// UFactory::~UFactory
UFactory::~UFactory()
{
    ConditionalDestroy();
}

// The placement constructors of two classes that are not identified.

typedef unsigned int size_t;

enum EInternal { EC_Internal };

inline void* operator new(size_t Size, EInternal* Mem) { return (void*)Mem; }
inline void operator delete(void* Object, EInternal* Mem) {}

// Constructor (class unidentified).
class UnnamedClass_1ebc0
{
public:
    __declspec(noinline) UnnamedClass_1ebc0();
    char unk_0[0x200];
};

// Constructor (class unidentified); takes a string argument.
struct Base_Stand
{
    Base_Stand(const TCHAR* Name);
    ~Base_Stand();
    int Value;
};
class UnnamedClass_1e930
{
public:
    __declspec(noinline) UnnamedClass_1e930(const TCHAR* Name);
    virtual ~UnnamedClass_1e930();
    char unk_4[0x30];
    Base_Stand Field;
};

// Scaffolding for the link, not part of the units.
struct Member_Stand
{
    Member_Stand();
    ~Member_Stand();
    int Value;
};

UnnamedClass_1ebc0::UnnamedClass_1ebc0()
{
    Member_Stand A, B, C;
}
UnnamedClass_1e930::UnnamedClass_1e930(const TCHAR* Name)
    : Field(Name)
{
    Member_Stand A, B, C;
}

void InternalConstructor_1ebc0(void* X)
{
    new((EInternal*)X) UnnamedClass_1ebc0;
}

void InternalConstructor_1e930(void* X)
{
    new((EInternal*)X) UnnamedClass_1e930(L"");
}

void Escape(void*);
void Driver_3e3a0(void* X) { InternalConstructor_1ebc0(X); }
void Driver_3e3e0(void* X) { InternalConstructor_1e930(X); }
void Driver_3e3e0_Other(void* X, const TCHAR* Name) { new((EInternal*)X) UnnamedClass_1e930(Name); }
