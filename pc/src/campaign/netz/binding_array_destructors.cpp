// binding_array_destructors.cpp -- how the objects made from the definition of BindingArray go away
#include "../lib/quazal/root_do.h"

namespace Quazal {

// VIEW: part of BindingRepData, to be joined with binding_array_definition.h
class BindingRepData : public DataSet {
public:
    ~BindingRepData();

    unsigned int m_names[0xff];      // +0x00: strings
};

// VIEW: part of BindingArrayData, to be joined with binding_array_definition.h
class BindingArrayData : public RootDO {
public:
    virtual ~BindingArrayData();

    BindingRepData m_repData;    // +0x44
};

// A class between BindingArrayData and BindingArray that adds no members. The name is invented.
class BindingArrayDO : public BindingArrayData {
public:
    virtual ~BindingArrayDO();
};

// BindingArrayData::~BindingArrayData -- gives the names and the base object back.
BindingArrayData::~BindingArrayData()
{
}

// BindingArrayDO::~BindingArrayDO -- gives the names and the base object back.
BindingArrayDO::~BindingArrayDO()
{
}

} // namespace Quazal
