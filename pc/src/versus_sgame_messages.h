// versus_sgame_messages.h -- SGameMessages as the Versus executable builds it
#ifndef VERSUS_SGAME_MESSAGES_H
#define VERSUS_SGAME_MESSAGES_H

#include "versus_build.h"
#include "versus_engine_classes.h"

// SGameMessages: 0x548 bytes. Its destructor destroys 47 strings, the first at
// 0x314 and the last at 0x53c; what each one holds is not recovered.
class ASGameMessages : public ALocalMessage {
public:
    virtual ~ASGameMessages();

    FString unk_314;
    FString unk_320;
    FString unk_32c;
    FString unk_338;
    FString unk_344;
    FString unk_350;
    FString unk_35c;
    FString unk_368;
    FString unk_374;
    FString unk_380;
    FString unk_38c;
    FString unk_398;
    FString unk_3a4;
    FString unk_3b0;
    FString unk_3bc;
    FString unk_3c8;
    FString unk_3d4;
    FString unk_3e0;
    FString unk_3ec;
    FString unk_3f8;
    FString unk_404;
    FString unk_410;
    FString unk_41c;
    FString unk_428;
    FString unk_434;
    FString unk_440;
    FString unk_44c;
    FString unk_458;
    FString unk_464;
    FString unk_470;
    FString unk_47c;
    FString unk_488;
    FString unk_494;
    FString unk_4a0;
    FString unk_4ac;
    FString unk_4b8;
    FString unk_4c4;
    FString unk_4d0;
    FString unk_4dc;
    FString unk_4e8;
    FString unk_4f4;
    FString unk_500;
    FString unk_50c;
    FString unk_518;
    FString unk_524;
    FString unk_530;
    FString unk_53c;
};

#endif
