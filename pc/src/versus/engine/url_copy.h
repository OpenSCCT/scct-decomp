// url_copy.h -- the copy constructor of FURL for the functions whose link knows its body
#ifndef VERSUS_ENGINE_URL_COPY_H
#define VERSUS_ENGINE_URL_COPY_H

#include "url.h"

inline FURL::FURL(const FURL &Other)
    : Protocol(Other.Protocol), Host(Other.Host), Port(Other.Port), Map(Other.Map), Op(Other.Op),
      Portal(Other.Portal), Valid(Other.Valid)
{
}

#endif // VERSUS_ENGINE_URL_COPY_H
