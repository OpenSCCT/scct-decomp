// versus_game_engine_destructor.cpp -- the destructor of the game engine
#include "versus_member_array_types.h"

// The second base of an engine: the console command handler, without a destructor.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
};

// Engine.Engine; its destructor is at RVA 0x1835a0.
class UEngine : public UObject, public FExec {
public:
    virtual ~UEngine();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE unk_2c[0x13c - 0x2c];
};

// The address the engine last travelled to; its destructor is at RVA 0xa7d70.
class FURL {
public:
    ~FURL();

    BYTE unk_0[0x44];
};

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
