// derived_destructors.cpp -- vtable install followed by the base destructor
//
// Each function is the destructor of a class derived from one whose destructor is out of line. The
// classes take their names from the vtables that the destructors install. CLadderRequestData is a
// guess: the part of CLadderRequest whose destructor calls Clear.

#include "../ubi/allocation.h"
#include "../core/memory_operators.h"

class MgmContent
{
public:
    virtual ~MgmContent();
};

class FMagmaImageItem : public MgmContent
{
public:
    virtual ~FMagmaImageItem();
};

// FMagmaImageItem::~FMagmaImageItem
FMagmaImageItem::~FMagmaImageItem()
{
}

class clSimpleMessage : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~clSimpleMessage();
};

class clCDKeyMessage : public clSimpleMessage
{
public:
    virtual ~clCDKeyMessage();
};

// clCDKeyMessage::~clCDKeyMessage
clCDKeyMessage::~clCDKeyMessage()
{
}

class CLadderRequestData : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~CLadderRequestData();
};

class CLadderRequest : public CLadderRequestData
{
public:
    virtual ~CLadderRequest();
};

// CLadderRequest::~CLadderRequest
CLadderRequest::~CLadderRequest()
{
}

class logic_error
{
public:
    virtual ~logic_error();
};

class length_error : public logic_error
{
public:
    virtual ~length_error();
};

// length_error::~length_error
length_error::~length_error()
{
}

class out_of_range : public logic_error
{
public:
    virtual ~out_of_range();
};

// out_of_range::~out_of_range
out_of_range::~out_of_range()
{
}

class MgmText : public MgmContent
{
public:
    virtual ~MgmText();
};

// MgmText::~MgmText
MgmText::~MgmText()
{
}

class clSRPGSConnect : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~clSRPGSConnect();
};

class clSRPGSClient : public clSRPGSConnect
{
public:
    virtual ~clSRPGSClient();
};

// clSRPGSClient::~clSRPGSClient
clSRPGSClient::~clSRPGSClient()
{
}

class SRProtocol : public ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~SRProtocol();
};

class clSRPClient : public SRProtocol
{
public:
    virtual ~clSRPClient();
};

// clSRPClient::~clSRPClient
clSRPClient::~clSRPClient()
{
}
