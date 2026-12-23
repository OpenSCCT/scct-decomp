// game_engine_destructor.cpp -- the destructor of the game engine
#include "../core/member_array_types.h"
#include "../core/exec.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "url.h"

// Engine.Engine; its destructor is.
class UEngine : public UObject, public FExec {
public:
    virtual ~UEngine();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE unk_2c[0x13c - 0x2c];
};

// The address the engine last travelled to; its destructor is.

class UGameEngine : public UEngine {
public:
    virtual ~UGameEngine();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    FURL LastURL;                       // +0x13c
};

UGameEngine::~UGameEngine()
{
    ConditionalDestroy();
}
