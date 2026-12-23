// derived_destructors.cpp -- destructors of two exception classes of the C++ library
//
// Each installs its vtable and goes on with the destructor of logic_error, which is out of line.
// The classes take their names from the vtables that the destructors install.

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
