// versus_derived_destructors.cpp -- vtable install followed by the base destructor
//
// guess: each function is the destructor of a class derived from one whose destructor is out of
// line; only the shape says so. Class names are placeholders, named by the function's address.

#include "versus_ubi_allocation.h"
#include "versus_memory_operators.h"

class UnkBaseType_10ba4220
{
public:
    virtual ~UnkBaseType_10ba4220();
};

class UnkType_10a545f0 : public UnkBaseType_10ba4220
{
public:
    virtual ~UnkType_10a545f0();
};

// UnkType_10a545f0::~UnkType_10a545f0
UnkType_10a545f0::~UnkType_10a545f0()
{
}

class UnkBaseType_10a7e670
{
public:
    virtual ~UnkBaseType_10a7e670();
};

class UnkType_10a7d930 : public UnkBaseType_10a7e670
{
public:
    virtual ~UnkType_10a7d930();
};

// UnkType_10a7d930::~UnkType_10a7d930
UnkType_10a7d930::~UnkType_10a7d930()
{
}

class UnkType_10a7d970 : public UnkBaseType_10a7e670
{
public:
    virtual ~UnkType_10a7d970();
};

// UnkType_10a7d970::~UnkType_10a7d970
UnkType_10a7d970::~UnkType_10a7d970()
{
}

class UnkType_10a7d9b0 : public UnkBaseType_10a7e670
{
public:
    virtual ~UnkType_10a7d9b0();
};

// UnkType_10a7d9b0::~UnkType_10a7d9b0
UnkType_10a7d9b0::~UnkType_10a7d9b0()
{
}

class UnkBaseType_10b5cbb0 : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~UnkBaseType_10b5cbb0();
};

class UnkType_10b3c780 : public UnkBaseType_10b5cbb0
{
public:
    virtual ~UnkType_10b3c780();
};

// UnkType_10b3c780::~UnkType_10b3c780
UnkType_10b3c780::~UnkType_10b3c780()
{
}

class UnkBaseType_10b5a560 : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~UnkBaseType_10b5a560();
};

class UnkType_10b5a280 : public UnkBaseType_10b5a560
{
public:
    virtual ~UnkType_10b5a280();
};

// UnkType_10b5a280::~UnkType_10b5a280
UnkType_10b5a280::~UnkType_10b5a280()
{
}

class UnkBaseType_10b9eea0
{
public:
    virtual ~UnkBaseType_10b9eea0();
};

class UnkType_10b9ef50 : public UnkBaseType_10b9eea0
{
public:
    virtual ~UnkType_10b9ef50();
};

// UnkType_10b9ef50::~UnkType_10b9ef50
UnkType_10b9ef50::~UnkType_10b9ef50()
{
}

class UnkType_10b9fe20 : public UnkBaseType_10b9eea0
{
public:
    virtual ~UnkType_10b9fe20();
};

// UnkType_10b9fe20::~UnkType_10b9fe20
UnkType_10b9fe20::~UnkType_10b9fe20()
{
}

class UnkType_10bb5d40 : public UnkBaseType_10ba4220
{
public:
    virtual ~UnkType_10bb5d40();
};

// UnkType_10bb5d40::~UnkType_10bb5d40
UnkType_10bb5d40::~UnkType_10bb5d40()
{
}

class UnkBaseType_10bba930 : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~UnkBaseType_10bba930();
};

class UnkType_10bbada0 : public UnkBaseType_10bba930
{
public:
    virtual ~UnkType_10bbada0();
};

// UnkType_10bbada0::~UnkType_10bbada0
UnkType_10bbada0::~UnkType_10bbada0()
{
}

class UnkBaseType_10bbe380 : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~UnkBaseType_10bbe380();
};

class UnkType_10bbae40 : public UnkBaseType_10bbe380
{
public:
    virtual ~UnkType_10bbae40();
};

// UnkType_10bbae40::~UnkType_10bbae40
UnkType_10bbae40::~UnkType_10bbae40()
{
}
